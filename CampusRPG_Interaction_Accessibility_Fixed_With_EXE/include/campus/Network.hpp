#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace campus {

struct ScoreEntry {
    std::string name;
    int score{0};
    int level{1};
    int wins{0};
};

class LeaderboardClient {
public:
    bool submit(const std::string& host, std::uint16_t port, const ScoreEntry& entry, std::string& response);
    bool top(const std::string& host, std::uint16_t port, std::vector<ScoreEntry>& entries, std::string& response);
};

class LeaderboardServer {
public:
    int run(std::uint16_t port, const std::string& dataFile);
};

} // namespace campus
