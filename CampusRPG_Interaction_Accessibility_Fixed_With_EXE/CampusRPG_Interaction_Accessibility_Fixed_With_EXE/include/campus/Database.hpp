#pragma once

#include "campus/Core.hpp"

#include <mutex>
#include <string>
#include <vector>

struct sqlite3;

namespace campus {

struct BattleSummary {
    int total{0};
    int wins{0};
    int losses{0};
    int escapes{0};
    int totalTurns{0};
    std::vector<BattleHistoryRecord> recent;
};

class Database {
public:
    explicit Database(std::string path);
    ~Database();

    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    bool open(std::string& error);
    void close();
    bool isOpen() const noexcept { return db_ != nullptr; }

    bool save(GameModel& model, std::string& error);
    bool load(GameModel& model, std::string& error);
    BattleSummary battleSummary(std::string& error);

    const std::string& path() const noexcept { return path_; }

private:
    bool initSchema(std::string& error);
    bool exec(const std::string& sql, std::string& error);

    std::string path_;
    sqlite3* db_{nullptr};
    mutable std::mutex mutex_;
};

} // namespace campus
