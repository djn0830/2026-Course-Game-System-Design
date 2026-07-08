#include "campus/Database.hpp"

#include <sqlite3.h>

#include <filesystem>
#include <sstream>

namespace campus {
namespace {
struct Statement {
    sqlite3_stmt* stmt{nullptr};
    ~Statement() { if (stmt) sqlite3_finalize(stmt); }
};

bool prepare(sqlite3* db, const char* sql, Statement& out, std::string& error) {
    if (sqlite3_prepare_v2(db, sql, -1, &out.stmt, nullptr) != SQLITE_OK) {
        error = sqlite3_errmsg(db);
        return false;
    }
    return true;
}

std::string columnText(sqlite3_stmt* stmt, int index) {
    const auto* text = sqlite3_column_text(stmt, index);
    return text ? reinterpret_cast<const char*>(text) : std::string{};
}
}

Database::Database(std::string path) : path_(std::move(path)) {}
Database::~Database() { close(); }

bool Database::open(std::string& error) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (db_) return true;
    try {
        const std::filesystem::path p(path_);
        if (p.has_parent_path()) std::filesystem::create_directories(p.parent_path());
    } catch (const std::exception& ex) {
        error = ex.what();
        return false;
    }
    if (sqlite3_open(path_.c_str(), &db_) != SQLITE_OK) {
        error = db_ ? sqlite3_errmsg(db_) : "sqlite3_open failed";
        if (db_) sqlite3_close(db_);
        db_ = nullptr;
        return false;
    }
    sqlite3_busy_timeout(db_, 1500);
    return initSchema(error);
}

void Database::close() {
    std::lock_guard<std::mutex> lock(mutex_);
    if (db_) {
        sqlite3_close(db_);
        db_ = nullptr;
    }
}

bool Database::exec(const std::string& sql, std::string& error) {
    char* rawError = nullptr;
    if (sqlite3_exec(db_, sql.c_str(), nullptr, nullptr, &rawError) != SQLITE_OK) {
        error = rawError ? rawError : "SQLite execution error";
        sqlite3_free(rawError);
        return false;
    }
    return true;
}

bool Database::initSchema(std::string& error) {
    const char* schema = R"SQL(
PRAGMA journal_mode=WAL;
PRAGMA foreign_keys=ON;
CREATE TABLE IF NOT EXISTS player(
    id INTEGER PRIMARY KEY CHECK(id=1),
    name TEXT NOT NULL,
    level INTEGER NOT NULL,
    hp INTEGER NOT NULL,
    max_hp INTEGER NOT NULL,
    exp INTEGER NOT NULL,
    gold INTEGER NOT NULL,
    attack INTEGER NOT NULL,
    defense INTEGER NOT NULL,
    wins INTEGER NOT NULL,
    score INTEGER NOT NULL,
    updated_at INTEGER NOT NULL
);
CREATE TABLE IF NOT EXISTS inventory(
    item_id INTEGER PRIMARY KEY,
    type INTEGER NOT NULL,
    name TEXT NOT NULL,
    price INTEGER NOT NULL,
    count INTEGER NOT NULL,
    p1 INTEGER NOT NULL,
    p2 INTEGER NOT NULL
);
CREATE TABLE IF NOT EXISTS quests(
    id INTEGER PRIMARY KEY,
    name TEXT NOT NULL,
    description TEXT NOT NULL,
    target TEXT NOT NULL,
    target_count INTEGER NOT NULL,
    progress INTEGER NOT NULL,
    exp_reward INTEGER NOT NULL,
    gold_reward INTEGER NOT NULL,
    state INTEGER NOT NULL
);
CREATE TABLE IF NOT EXISTS battle_history(
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    enemy_name TEXT NOT NULL,
    result TEXT NOT NULL,
    turns INTEGER NOT NULL,
    hp_left INTEGER NOT NULL,
    exp_gained INTEGER NOT NULL,
    gold_gained INTEGER NOT NULL,
    ts INTEGER NOT NULL
);
CREATE TABLE IF NOT EXISTS stat_history(
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    level INTEGER NOT NULL,
    hp INTEGER NOT NULL,
    gold INTEGER NOT NULL,
    exp INTEGER NOT NULL,
    ts INTEGER NOT NULL
);
)SQL";
    return exec(schema, error);
}

bool Database::save(GameModel& model, std::string& error) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!db_) {
        error = "Database is not open";
        return false;
    }
    if (!exec("BEGIN IMMEDIATE TRANSACTION;", error)) return false;
    bool ok = true;

    do {
        Statement playerStmt;
        if (!prepare(db_, R"SQL(
INSERT INTO player(id,name,level,hp,max_hp,exp,gold,attack,defense,wins,score,updated_at)
VALUES(1,?,?,?,?,?,?,?,?,?,?,?)
ON CONFLICT(id) DO UPDATE SET
 name=excluded.name, level=excluded.level, hp=excluded.hp, max_hp=excluded.max_hp,
 exp=excluded.exp, gold=excluded.gold, attack=excluded.attack, defense=excluded.defense,
 wins=excluded.wins, score=excluded.score, updated_at=excluded.updated_at;
)SQL", playerStmt, error)) { ok = false; break; }
        const auto& p = model.player().record();
        sqlite3_bind_text(playerStmt.stmt, 1, p.name.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(playerStmt.stmt, 2, p.level);
        sqlite3_bind_int(playerStmt.stmt, 3, p.hp);
        sqlite3_bind_int(playerStmt.stmt, 4, p.maxHp);
        sqlite3_bind_int(playerStmt.stmt, 5, p.exp);
        sqlite3_bind_int(playerStmt.stmt, 6, p.gold);
        sqlite3_bind_int(playerStmt.stmt, 7, p.attack);
        sqlite3_bind_int(playerStmt.stmt, 8, p.defense);
        sqlite3_bind_int(playerStmt.stmt, 9, p.wins);
        sqlite3_bind_int(playerStmt.stmt, 10, p.score);
        sqlite3_bind_int64(playerStmt.stmt, 11, unixNow());
        if (sqlite3_step(playerStmt.stmt) != SQLITE_DONE) { error = sqlite3_errmsg(db_); ok = false; break; }

        if (!exec("DELETE FROM inventory;", error)) { ok = false; break; }
        Statement itemStmt;
        if (!prepare(db_, "INSERT INTO inventory(item_id,type,name,price,count,p1,p2) VALUES(?,?,?,?,?,?,?);", itemStmt, error)) { ok = false; break; }
        for (const auto& r : model.inventoryRecords()) {
            sqlite3_reset(itemStmt.stmt);
            sqlite3_clear_bindings(itemStmt.stmt);
            sqlite3_bind_int(itemStmt.stmt, 1, r.id);
            sqlite3_bind_int(itemStmt.stmt, 2, static_cast<int>(r.type));
            sqlite3_bind_text(itemStmt.stmt, 3, r.name.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_int(itemStmt.stmt, 4, r.price);
            sqlite3_bind_int(itemStmt.stmt, 5, r.count);
            sqlite3_bind_int(itemStmt.stmt, 6, r.p1);
            sqlite3_bind_int(itemStmt.stmt, 7, r.p2);
            if (sqlite3_step(itemStmt.stmt) != SQLITE_DONE) { error = sqlite3_errmsg(db_); ok = false; break; }
        }
        if (!ok) break;

        if (!exec("DELETE FROM quests;", error)) { ok = false; break; }
        Statement questStmt;
        if (!prepare(db_, "INSERT INTO quests(id,name,description,target,target_count,progress,exp_reward,gold_reward,state) VALUES(?,?,?,?,?,?,?,?,?);", questStmt, error)) { ok = false; break; }
        for (const auto& q : model.questRecords()) {
            sqlite3_reset(questStmt.stmt);
            sqlite3_clear_bindings(questStmt.stmt);
            sqlite3_bind_int(questStmt.stmt, 1, q.id);
            sqlite3_bind_text(questStmt.stmt, 2, q.name.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(questStmt.stmt, 3, q.description.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(questStmt.stmt, 4, q.target.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_int(questStmt.stmt, 5, q.targetCount);
            sqlite3_bind_int(questStmt.stmt, 6, q.progress);
            sqlite3_bind_int(questStmt.stmt, 7, q.expReward);
            sqlite3_bind_int(questStmt.stmt, 8, q.goldReward);
            sqlite3_bind_int(questStmt.stmt, 9, static_cast<int>(q.state));
            if (sqlite3_step(questStmt.stmt) != SQLITE_DONE) { error = sqlite3_errmsg(db_); ok = false; break; }
        }
        if (!ok) break;

        if (!exec("DELETE FROM stat_history;", error)) { ok = false; break; }
        Statement statStmt;
        if (!prepare(db_, "INSERT INTO stat_history(level,hp,gold,exp,ts) VALUES(?,?,?,?,?);", statStmt, error)) { ok = false; break; }
        for (const auto& s : model.stats()) {
            sqlite3_reset(statStmt.stmt);
            sqlite3_clear_bindings(statStmt.stmt);
            sqlite3_bind_int(statStmt.stmt, 1, s.level);
            sqlite3_bind_int(statStmt.stmt, 2, s.hp);
            sqlite3_bind_int(statStmt.stmt, 3, s.gold);
            sqlite3_bind_int(statStmt.stmt, 4, s.exp);
            sqlite3_bind_int64(statStmt.stmt, 5, s.timestamp);
            if (sqlite3_step(statStmt.stmt) != SQLITE_DONE) { error = sqlite3_errmsg(db_); ok = false; break; }
        }
        if (!ok) break;

        if (auto history = model.consumePendingBattleHistory()) {
            Statement battleStmt;
            if (!prepare(db_, "INSERT INTO battle_history(enemy_name,result,turns,hp_left,exp_gained,gold_gained,ts) VALUES(?,?,?,?,?,?,?);", battleStmt, error)) { ok = false; break; }
            sqlite3_bind_text(battleStmt.stmt, 1, history->enemyName.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(battleStmt.stmt, 2, history->result.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_int(battleStmt.stmt, 3, history->turns);
            sqlite3_bind_int(battleStmt.stmt, 4, history->hpLeft);
            sqlite3_bind_int(battleStmt.stmt, 5, history->expGained);
            sqlite3_bind_int(battleStmt.stmt, 6, history->goldGained);
            sqlite3_bind_int64(battleStmt.stmt, 7, history->timestamp);
            if (sqlite3_step(battleStmt.stmt) != SQLITE_DONE) { error = sqlite3_errmsg(db_); ok = false; break; }
        }
    } while (false);

    if (ok) {
        if (!exec("COMMIT;", error)) ok = false;
    } else {
        std::string ignored;
        exec("ROLLBACK;", ignored);
    }
    return ok;
}

bool Database::load(GameModel& model, std::string& error) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!db_) {
        error = "Database is not open";
        return false;
    }

    CharacterRecord p;
    {
        Statement stmt;
        if (!prepare(db_, "SELECT name,level,hp,max_hp,exp,gold,attack,defense,wins,score FROM player WHERE id=1;", stmt, error)) return false;
        if (sqlite3_step(stmt.stmt) != SQLITE_ROW) {
            error = "No save data found";
            return false;
        }
        p.name = columnText(stmt.stmt, 0);
        p.level = sqlite3_column_int(stmt.stmt, 1);
        p.hp = sqlite3_column_int(stmt.stmt, 2);
        p.maxHp = sqlite3_column_int(stmt.stmt, 3);
        p.exp = sqlite3_column_int(stmt.stmt, 4);
        p.gold = sqlite3_column_int(stmt.stmt, 5);
        p.attack = sqlite3_column_int(stmt.stmt, 6);
        p.defense = sqlite3_column_int(stmt.stmt, 7);
        p.wins = sqlite3_column_int(stmt.stmt, 8);
        p.score = sqlite3_column_int(stmt.stmt, 9);
    }

    std::vector<ItemRecord> items;
    {
        Statement stmt;
        if (!prepare(db_, "SELECT item_id,type,name,price,count,p1,p2 FROM inventory ORDER BY item_id;", stmt, error)) return false;
        while (sqlite3_step(stmt.stmt) == SQLITE_ROW) {
            ItemRecord r;
            r.id = sqlite3_column_int(stmt.stmt, 0);
            r.type = static_cast<ItemType>(sqlite3_column_int(stmt.stmt, 1));
            r.name = columnText(stmt.stmt, 2);
            r.price = sqlite3_column_int(stmt.stmt, 3);
            r.count = sqlite3_column_int(stmt.stmt, 4);
            r.p1 = sqlite3_column_int(stmt.stmt, 5);
            r.p2 = sqlite3_column_int(stmt.stmt, 6);
            items.push_back(r);
        }
    }

    std::vector<QuestRecord> quests;
    {
        Statement stmt;
        if (!prepare(db_, "SELECT id,name,description,target,target_count,progress,exp_reward,gold_reward,state FROM quests ORDER BY id;", stmt, error)) return false;
        while (sqlite3_step(stmt.stmt) == SQLITE_ROW) {
            QuestRecord q;
            q.id = sqlite3_column_int(stmt.stmt, 0);
            q.name = columnText(stmt.stmt, 1);
            q.description = columnText(stmt.stmt, 2);
            q.target = columnText(stmt.stmt, 3);
            q.targetCount = sqlite3_column_int(stmt.stmt, 4);
            q.progress = sqlite3_column_int(stmt.stmt, 5);
            q.expReward = sqlite3_column_int(stmt.stmt, 6);
            q.goldReward = sqlite3_column_int(stmt.stmt, 7);
            q.state = static_cast<QuestState>(sqlite3_column_int(stmt.stmt, 8));
            quests.push_back(q);
        }
    }

    std::vector<StatPoint> stats;
    {
        Statement stmt;
        if (!prepare(db_, "SELECT level,hp,gold,exp,ts FROM stat_history ORDER BY id;", stmt, error)) return false;
        while (sqlite3_step(stmt.stmt) == SQLITE_ROW) {
            stats.push_back({sqlite3_column_int64(stmt.stmt, 4), sqlite3_column_int(stmt.stmt, 0), sqlite3_column_int(stmt.stmt, 1), sqlite3_column_int(stmt.stmt, 2), sqlite3_column_int(stmt.stmt, 3)});
        }
    }

    model.restore(p, items, quests, stats);
    return true;
}

BattleSummary Database::battleSummary(std::string& error) {
    std::lock_guard<std::mutex> lock(mutex_);
    BattleSummary summary;
    if (!db_) {
        error = "Database is not open";
        return summary;
    }
    {
        Statement stmt;
        if (!prepare(db_, "SELECT COUNT(*), SUM(result='WIN'), SUM(result='LOSS'), SUM(result='ESCAPE'), COALESCE(SUM(turns),0) FROM battle_history;", stmt, error)) return summary;
        if (sqlite3_step(stmt.stmt) == SQLITE_ROW) {
            summary.total = sqlite3_column_int(stmt.stmt, 0);
            summary.wins = sqlite3_column_int(stmt.stmt, 1);
            summary.losses = sqlite3_column_int(stmt.stmt, 2);
            summary.escapes = sqlite3_column_int(stmt.stmt, 3);
            summary.totalTurns = sqlite3_column_int(stmt.stmt, 4);
        }
    }
    {
        Statement stmt;
        if (!prepare(db_, "SELECT enemy_name,result,turns,hp_left,exp_gained,gold_gained,ts FROM battle_history ORDER BY id DESC LIMIT 8;", stmt, error)) return summary;
        while (sqlite3_step(stmt.stmt) == SQLITE_ROW) {
            summary.recent.push_back({columnText(stmt.stmt, 0), columnText(stmt.stmt, 1), sqlite3_column_int(stmt.stmt, 2), sqlite3_column_int(stmt.stmt, 3), sqlite3_column_int(stmt.stmt, 4), sqlite3_column_int(stmt.stmt, 5), sqlite3_column_int64(stmt.stmt, 6)});
        }
    }
    return summary;
}

} // namespace campus
