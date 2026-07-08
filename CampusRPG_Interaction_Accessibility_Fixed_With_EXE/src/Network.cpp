#include "campus/Network.hpp"

#include <algorithm>
#include <array>
#include <atomic>
#include <cerrno>
#include <cstring>
#include <fstream>
#include <iostream>
#include <mutex>
#include <sstream>
#include <string>
#include <vector>

#ifdef _WIN32
#define NOMINMAX
#include <winsock2.h>
#include <ws2tcpip.h>
using SocketHandle = SOCKET;
constexpr SocketHandle kInvalidSocket = INVALID_SOCKET;
#else
#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
using SocketHandle = int;
constexpr SocketHandle kInvalidSocket = -1;
#endif

namespace campus {
namespace {
class SocketRuntime {
public:
    SocketRuntime() {
#ifdef _WIN32
        WSADATA data{};
        ok_ = WSAStartup(MAKEWORD(2, 2), &data) == 0;
#else
        ok_ = true;
#endif
    }
    ~SocketRuntime() {
#ifdef _WIN32
        if (ok_) WSACleanup();
#endif
    }
    bool ok() const noexcept { return ok_; }
private:
    bool ok_{false};
};

void closeSocket(SocketHandle socket) {
    if (socket == kInvalidSocket) return;
#ifdef _WIN32
    closesocket(socket);
#else
    close(socket);
#endif
}

void setTimeout(SocketHandle socket, int milliseconds) {
#ifdef _WIN32
    DWORD timeout = static_cast<DWORD>(milliseconds);
    setsockopt(socket, SOL_SOCKET, SO_RCVTIMEO, reinterpret_cast<const char*>(&timeout), sizeof(timeout));
    setsockopt(socket, SOL_SOCKET, SO_SNDTIMEO, reinterpret_cast<const char*>(&timeout), sizeof(timeout));
#else
    timeval timeout{};
    timeout.tv_sec = milliseconds / 1000;
    timeout.tv_usec = (milliseconds % 1000) * 1000;
    setsockopt(socket, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
    setsockopt(socket, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));
#endif
}

bool sendAll(SocketHandle socket, const std::string& data) {
    std::size_t sent = 0;
    while (sent < data.size()) {
#ifdef _WIN32
        const int n = send(socket, data.data() + sent, static_cast<int>(data.size() - sent), 0);
#else
        const ssize_t n = send(socket, data.data() + sent, data.size() - sent, 0);
#endif
        if (n <= 0) return false;
        sent += static_cast<std::size_t>(n);
    }
    return true;
}

bool recvLine(SocketHandle socket, std::string& line, std::size_t maxBytes = 8192) {
    line.clear();
    char ch = 0;
    while (line.size() < maxBytes) {
#ifdef _WIN32
        const int n = recv(socket, &ch, 1, 0);
#else
        const ssize_t n = recv(socket, &ch, 1, 0);
#endif
        if (n <= 0) return !line.empty();
        if (ch == '\n') return true;
        if (ch != '\r') line.push_back(ch);
    }
    return false;
}

std::vector<std::string> split(const std::string& text, char delimiter) {
    std::vector<std::string> parts;
    std::stringstream ss(text);
    std::string part;
    while (std::getline(ss, part, delimiter)) parts.push_back(part);
    return parts;
}

std::string sanitizeName(std::string name) {
    for (char& ch : name) {
        if (ch == '|' || ch == '\n' || ch == '\r' || ch == ',') ch = '_';
    }
    if (name.empty()) name = "Player";
    if (name.size() > 24) name.resize(24);
    return name;
}

bool connectToHost(const std::string& host, std::uint16_t port, SocketHandle& out, std::string& error) {
    out = kInvalidSocket;
    addrinfo hints{};
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    addrinfo* result = nullptr;
    const std::string portText = std::to_string(port);
    const int rc = getaddrinfo(host.c_str(), portText.c_str(), &hints, &result);
    if (rc != 0 || !result) {
        error = "Could not resolve host";
        return false;
    }
    for (addrinfo* p = result; p; p = p->ai_next) {
        SocketHandle socket = ::socket(p->ai_family, p->ai_socktype, p->ai_protocol);
        if (socket == kInvalidSocket) continue;
        setTimeout(socket, 1800);
        if (::connect(socket, p->ai_addr, static_cast<int>(p->ai_addrlen)) == 0) {
            out = socket;
            freeaddrinfo(result);
            return true;
        }
        closeSocket(socket);
    }
    freeaddrinfo(result);
    error = "Connection failed. Start CampusRPGServer first.";
    return false;
}

bool parseScore(const std::string& line, ScoreEntry& entry) {
    const auto parts = split(line, '|');
    if (parts.size() != 4) return false;
    try {
        entry.name = parts[0];
        entry.score = std::stoi(parts[1]);
        entry.level = std::stoi(parts[2]);
        entry.wins = std::stoi(parts[3]);
        return true;
    } catch (...) {
        return false;
    }
}

class ScoreStore {
public:
    explicit ScoreStore(std::string file) : file_(std::move(file)) { load(); }

    void submit(ScoreEntry entry) {
        std::lock_guard<std::mutex> lock(mutex_);
        entry.name = sanitizeName(std::move(entry.name));
        auto it = std::find_if(entries_.begin(), entries_.end(), [&](const ScoreEntry& e) { return e.name == entry.name; });
        if (it == entries_.end()) entries_.push_back(std::move(entry));
        else if (entry.score > it->score) *it = std::move(entry);
        sortLocked();
        saveLocked();
    }

    std::vector<ScoreEntry> top() {
        std::lock_guard<std::mutex> lock(mutex_);
        return entries_;
    }

private:
    void sortLocked() {
        std::sort(entries_.begin(), entries_.end(), [](const ScoreEntry& a, const ScoreEntry& b) {
            if (a.score != b.score) return a.score > b.score;
            if (a.wins != b.wins) return a.wins > b.wins;
            return a.level > b.level;
        });
        if (entries_.size() > 10) entries_.resize(10);
    }

    void load() {
        std::ifstream in(file_);
        std::string line;
        while (std::getline(in, line)) {
            ScoreEntry entry;
            std::replace(line.begin(), line.end(), ',', '|');
            if (parseScore(line, entry)) entries_.push_back(entry);
        }
        sortLocked();
    }

    void saveLocked() {
        std::ofstream out(file_, std::ios::trunc);
        for (const auto& e : entries_) out << sanitizeName(e.name) << ',' << e.score << ',' << e.level << ',' << e.wins << '\n';
    }

    std::string file_;
    std::vector<ScoreEntry> entries_;
    std::mutex mutex_;
};
}

bool LeaderboardClient::submit(const std::string& host, std::uint16_t port, const ScoreEntry& entry, std::string& response) {
    SocketRuntime runtime;
    if (!runtime.ok()) { response = "Socket initialization failed"; return false; }
    SocketHandle socket = kInvalidSocket;
    if (!connectToHost(host, port, socket, response)) return false;
    const std::string request = "SUBMIT|" + sanitizeName(entry.name) + "|" + std::to_string(entry.score) + "|" + std::to_string(entry.level) + "|" + std::to_string(entry.wins) + "\n";
    const bool ok = sendAll(socket, request) && recvLine(socket, response);
    closeSocket(socket);
    if (!ok) response = "Network request failed";
    return ok && response.rfind("OK", 0) == 0;
}

bool LeaderboardClient::top(const std::string& host, std::uint16_t port, std::vector<ScoreEntry>& entries, std::string& response) {
    entries.clear();
    SocketRuntime runtime;
    if (!runtime.ok()) { response = "Socket initialization failed"; return false; }
    SocketHandle socket = kInvalidSocket;
    if (!connectToHost(host, port, socket, response)) return false;
    if (!sendAll(socket, "TOP\n")) {
        closeSocket(socket);
        response = "Could not send request";
        return false;
    }
    std::string line;
    while (recvLine(socket, line)) {
        if (line == "END") break;
        ScoreEntry entry;
        if (parseScore(line, entry)) entries.push_back(std::move(entry));
    }
    closeSocket(socket);
    response = "Loaded " + std::to_string(entries.size()) + " score(s)";
    return true;
}

int LeaderboardServer::run(std::uint16_t port, const std::string& dataFile) {
    SocketRuntime runtime;
    if (!runtime.ok()) {
        std::cerr << "Socket initialization failed\n";
        return 1;
    }
    SocketHandle server = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (server == kInvalidSocket) {
        std::cerr << "Could not create server socket\n";
        return 2;
    }
    int reuse = 1;
#ifdef _WIN32
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&reuse), sizeof(reuse));
#else
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));
#endif
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_ANY);
    address.sin_port = htons(port);
    if (bind(server, reinterpret_cast<sockaddr*>(&address), sizeof(address)) != 0 || listen(server, 8) != 0) {
        std::cerr << "Could not bind/listen on port " << port << "\n";
        closeSocket(server);
        return 3;
    }

    ScoreStore store(dataFile);
    std::cout << "CampusRPG leaderboard server listening on port " << port << "\n";
    std::cout << "Press Ctrl+C to stop.\n";

    while (true) {
        sockaddr_storage clientAddress{};
#ifdef _WIN32
        int length = sizeof(clientAddress);
#else
        socklen_t length = sizeof(clientAddress);
#endif
        SocketHandle client = accept(server, reinterpret_cast<sockaddr*>(&clientAddress), &length);
        if (client == kInvalidSocket) continue;
        setTimeout(client, 3000);
        std::string request;
        if (recvLine(client, request)) {
            if (request == "TOP") {
                for (const auto& e : store.top()) {
                    sendAll(client, sanitizeName(e.name) + "|" + std::to_string(e.score) + "|" + std::to_string(e.level) + "|" + std::to_string(e.wins) + "\n");
                }
                sendAll(client, "END\n");
            } else if (request.rfind("SUBMIT|", 0) == 0) {
                ScoreEntry entry;
                if (parseScore(request.substr(7), entry)) {
                    store.submit(std::move(entry));
                    sendAll(client, "OK|Score stored\n");
                } else {
                    sendAll(client, "ERR|Invalid score payload\n");
                }
            } else {
                sendAll(client, "ERR|Unknown command\n");
            }
        }
        closeSocket(client);
    }
}

} // namespace campus
