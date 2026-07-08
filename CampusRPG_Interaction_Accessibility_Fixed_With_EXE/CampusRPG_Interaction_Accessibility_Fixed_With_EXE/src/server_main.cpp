#include "campus/Network.hpp"

#include <cstdint>
#include <filesystem>
#include <iostream>

int main() {
    try {
        std::filesystem::create_directories("data");
        campus::LeaderboardServer server;
        return server.run(static_cast<std::uint16_t>(53000), "data/leaderboard.csv");
    } catch (const std::exception& ex) {
        std::cerr << "Server fatal error: " << ex.what() << '\n';
        return 1;
    }
}
