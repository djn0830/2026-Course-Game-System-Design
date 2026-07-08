#pragma once

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <memory>
#include <optional>
#include <random>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace campus {

enum class ItemType { Food, Medicine, Equipment };
enum class QuestState { Available, Accepted, Completed, Claimed };
enum class EnemyAction { Attack, HeavyAttack, Heal, Guard };

struct CharacterRecord {
    std::string name{"Player"};
    int level{1};
    int hp{100};
    int maxHp{100};
    int exp{0};
    int gold{120};
    int attack{18};
    int defense{6};
    int wins{0};
    int score{0};
};

struct ItemRecord {
    int id{0};
    ItemType type{ItemType::Food};
    std::string name;
    int price{0};
    int count{0};
    int p1{0};
    int p2{0};
};

struct ItemView {
    int id{0};
    ItemType type{ItemType::Food};
    std::string name;
    std::string description;
    int price{0};
    int count{0};
};

struct QuestRecord {
    int id{0};
    std::string name;
    std::string description;
    std::string target;
    int targetCount{1};
    int progress{0};
    int expReward{0};
    int goldReward{0};
    QuestState state{QuestState::Available};
};

struct StatPoint {
    std::int64_t timestamp{0};
    int level{1};
    int hp{100};
    int gold{0};
    int exp{0};
};

struct BattleHistoryRecord {
    std::string enemyName;
    std::string result;
    int turns{0};
    int hpLeft{0};
    int expGained{0};
    int goldGained{0};
    std::int64_t timestamp{0};
};

struct UseResult {
    bool success{false};
    bool consumed{false};
    std::string message;
};

struct ActionResult {
    bool success{false};
    bool battleFinished{false};
    bool playerWon{false};
    int damage{0};
    std::string message;
};

class Character {
public:
    Character() = default;
    explicit Character(std::string name);

    const std::string& name() const noexcept { return data_.name; }
    int level() const noexcept { return data_.level; }
    int hp() const noexcept { return data_.hp; }
    int maxHp() const noexcept { return data_.maxHp; }
    int exp() const noexcept { return data_.exp; }
    int gold() const noexcept { return data_.gold; }
    int attack() const noexcept { return data_.attack; }
    int defense() const noexcept { return data_.defense; }
    int wins() const noexcept { return data_.wins; }
    int score() const noexcept { return data_.score; }
    bool alive() const noexcept { return data_.hp > 0; }

    int expToNext() const noexcept;
    int gainExp(int amount);
    int heal(int amount);
    int takeDamage(int rawDamage);
    bool spendGold(int amount);
    void addGold(int amount);
    void addAttack(int amount);
    void addDefense(int amount);
    void addWin(int scoreGain);
    void reviveAfterLoss();
    void setHp(int hp);

    const CharacterRecord& record() const noexcept { return data_; }
    void loadRecord(const CharacterRecord& record);

private:
    CharacterRecord data_;
};

class Item {
public:
    Item(int id, std::string name, int price) : id_(id), name_(std::move(name)), price_(price) {}
    virtual ~Item() = default;

    int id() const noexcept { return id_; }
    const std::string& name() const noexcept { return name_; }
    int price() const noexcept { return price_; }

    virtual ItemType type() const noexcept = 0;
    virtual std::string description() const = 0;
    virtual UseResult use(Character& character) const = 0;
    virtual std::unique_ptr<Item> clone() const = 0;
    virtual ItemRecord toRecord(int count) const = 0;

protected:
    int id_;
    std::string name_;
    int price_;
};

class Food final : public Item {
public:
    Food(int id, std::string name, int price, int healAmount, int expBonus);
    ItemType type() const noexcept override { return ItemType::Food; }
    std::string description() const override;
    UseResult use(Character& character) const override;
    std::unique_ptr<Item> clone() const override;
    ItemRecord toRecord(int count) const override;

private:
    int healAmount_;
    int expBonus_;
};

class Medicine final : public Item {
public:
    Medicine(int id, std::string name, int price, int healAmount);
    ItemType type() const noexcept override { return ItemType::Medicine; }
    std::string description() const override;
    UseResult use(Character& character) const override;
    std::unique_ptr<Item> clone() const override;
    ItemRecord toRecord(int count) const override;

private:
    int healAmount_;
};

class Equipment final : public Item {
public:
    Equipment(int id, std::string name, int price, int attackBonus, int defenseBonus);
    ItemType type() const noexcept override { return ItemType::Equipment; }
    std::string description() const override;
    UseResult use(Character& character) const override;
    std::unique_ptr<Item> clone() const override;
    ItemRecord toRecord(int count) const override;

private:
    int attackBonus_;
    int defenseBonus_;
};

std::unique_ptr<Item> createItemById(int id);
std::unique_ptr<Item> createItemFromRecord(const ItemRecord& record);
std::string itemTypeName(ItemType type);

class Inventory {
public:
    void clear();
    void add(std::unique_ptr<Item> item, int count = 1);
    bool removeOne(int itemId);
    UseResult use(int itemId, Character& character);
    int count(int itemId) const;
    bool empty() const noexcept { return items_.empty(); }

    std::vector<ItemView> view(bool sortByPriceDescending = false) const;
    std::vector<ItemRecord> records() const;
    void loadRecords(const std::vector<ItemRecord>& records);

private:
    struct Stack {
        std::unique_ptr<Item> item;
        int count{0};
    };
    std::unordered_map<int, Stack> items_;
};

class Quest {
public:
    Quest() = default;
    explicit Quest(QuestRecord record) : data_(std::move(record)) {}

    const QuestRecord& record() const noexcept { return data_; }
    bool accept();
    bool onEvent(const std::string& eventName, int amount = 1);
    bool claim(Character& character, std::string& message);
    void loadRecord(const QuestRecord& record) { data_ = record; }

private:
    QuestRecord data_;
};

class QuestManager {
public:
    void resetDefaults();
    std::vector<QuestRecord> records() const;
    void loadRecords(const std::vector<QuestRecord>& records);
    bool accept(int id, std::string& message);
    bool claim(int id, Character& character, std::string& message);
    std::vector<std::string> notify(const std::string& eventName, int amount = 1);

private:
    std::vector<Quest> quests_;
};

class Enemy {
public:
    Enemy(std::string name, int maxHp, int attack, int defense, int rewardExp, int rewardGold);
    virtual ~Enemy() = default;

    const std::string& name() const noexcept { return name_; }
    int hp() const noexcept { return hp_; }
    int maxHp() const noexcept { return maxHp_; }
    int attack() const noexcept { return attack_; }
    int defense() const noexcept { return defense_; }
    int rewardExp() const noexcept { return rewardExp_; }
    int rewardGold() const noexcept { return rewardGold_; }
    bool alive() const noexcept { return hp_ > 0; }

    int takeDamage(int rawDamage, bool guarded);
    int heal(int amount);
    virtual std::string archetype() const = 0;
    virtual std::string specialName() const = 0;
    virtual double aggression() const noexcept = 0;
    virtual std::unique_ptr<Enemy> clone() const = 0;

protected:
    std::string name_;
    int hp_;
    int maxHp_;
    int attack_;
    int defense_;
    int rewardExp_;
    int rewardGold_;
};

class CampusSlime final : public Enemy {
public:
    explicit CampusSlime(int playerLevel);
    std::string archetype() const override { return "Nature"; }
    std::string specialName() const override { return "Sticky Rush"; }
    double aggression() const noexcept override { return 0.65; }
    std::unique_ptr<Enemy> clone() const override;
};

class LabRobot final : public Enemy {
public:
    explicit LabRobot(int playerLevel);
    std::string archetype() const override { return "Machine"; }
    std::string specialName() const override { return "Overclock Strike"; }
    double aggression() const noexcept override { return 0.9; }
    std::unique_ptr<Enemy> clone() const override;
};

class ExamPhantom final : public Enemy {
public:
    explicit ExamPhantom(int playerLevel);
    std::string archetype() const override { return "Spirit"; }
    std::string specialName() const override { return "Deadline Panic"; }
    double aggression() const noexcept override { return 0.78; }
    std::unique_ptr<Enemy> clone() const override;
};

std::unique_ptr<Enemy> createEnemy(int index, int playerLevel);

struct AIChoice {
    EnemyAction action{EnemyAction::Attack};
    int utility{0};
    std::string reason;
};

class BattleState {
public:
    explicit BattleState(std::unique_ptr<Enemy> enemy, std::uint32_t seed = std::random_device{}());
    BattleState(BattleState&&) noexcept = default;
    BattleState& operator=(BattleState&&) noexcept = default;
    BattleState(const BattleState&) = delete;
    BattleState& operator=(const BattleState&) = delete;

    const Enemy& enemy() const noexcept { return *enemy_; }
    Enemy& enemy() noexcept { return *enemy_; }
    int turns() const noexcept { return turns_; }
    int skillCooldown() const noexcept { return skillCooldown_; }
    bool finished() const noexcept { return finished_; }
    bool playerWon() const noexcept { return finished_ && playerWon_; }
    bool escaped() const noexcept { return finished_ && escaped_; }
    const AIChoice& lastAIChoice() const noexcept { return lastAIChoice_; }

    ActionResult playerAttack(Character& player);
    ActionResult playerSkill(Character& player);
    ActionResult playerGuard(Character& player);
    ActionResult enemyTurn(Character& player);
    ActionResult tryEscape(Character& player);

private:
    AIChoice chooseAI(const Character& player);
    ActionResult finishIfNeeded(Character& player, const std::string& prefix);

    std::unique_ptr<Enemy> enemy_;
    int turns_{0};
    int skillCooldown_{0};
    bool playerGuard_{false};
    bool enemyGuard_{false};
    bool finished_{false};
    bool playerWon_{false};
    bool escaped_{false};
    std::mt19937 rng_;
    AIChoice lastAIChoice_;
};

struct ShopEntry {
    int itemId{0};
    int stock{0};
};

class Shop {
public:
    Shop();
    const std::vector<ShopEntry>& stock() const noexcept { return stock_; }
    bool buy(int itemId, Character& character, Inventory& inventory, std::string& message);
    bool sell(int itemId, Character& character, Inventory& inventory, std::string& message);

private:
    std::vector<ShopEntry> stock_;
};

class GameModel {
public:
    GameModel();

    void newGame(const std::string& name);
    bool hasActiveBattle() const noexcept { return battle_.has_value(); }
    const BattleState* battle() const noexcept { return battle_ ? &*battle_ : nullptr; }
    BattleState* battle() noexcept { return battle_ ? &*battle_ : nullptr; }

    Character& player() noexcept { return player_; }
    const Character& player() const noexcept { return player_; }
    Inventory& inventory() noexcept { return inventory_; }
    const Inventory& inventory() const noexcept { return inventory_; }
    QuestManager& quests() noexcept { return quests_; }
    const QuestManager& quests() const noexcept { return quests_; }
    Shop& shop() noexcept { return shop_; }
    const Shop& shop() const noexcept { return shop_; }
    const std::vector<StatPoint>& stats() const noexcept { return stats_; }
    const std::vector<std::string>& logs() const noexcept { return logs_; }

    void startBattle(int enemyIndex);
    ActionResult battleAttack();
    ActionResult battleSkill();
    ActionResult battleGuard();
    ActionResult battleEscape();
    ActionResult battleUseItem(int itemId);

    bool buyItem(int itemId, std::string& message);
    bool sellItem(int itemId, std::string& message);
    UseResult useItem(int itemId);
    bool deleteItem(int itemId, std::string& message);
    bool acceptQuest(int questId, std::string& message);
    bool claimQuest(int questId, std::string& message);

    void restAtDorm();
    void studyAtLibrary();
    void applyWorldEvent(const std::string& eventName);
    void addLog(std::string message);
    void clearBattle();
    void recordStat();

    std::vector<ItemRecord> inventoryRecords() const { return inventory_.records(); }
    std::vector<QuestRecord> questRecords() const { return quests_.records(); }
    void restore(const CharacterRecord& character,
                 const std::vector<ItemRecord>& items,
                 const std::vector<QuestRecord>& quests,
                 const std::vector<StatPoint>& stats);

    std::optional<BattleHistoryRecord> consumePendingBattleHistory();

private:
    ActionResult afterPlayerAction(ActionResult result);
    void finalizeBattleIfNeeded(ActionResult& result);
    void notifyQuestEvent(const std::string& eventName, int amount = 1);

    Character player_;
    Inventory inventory_;
    QuestManager quests_;
    Shop shop_;
    std::optional<BattleState> battle_;
    std::vector<StatPoint> stats_;
    std::vector<std::string> logs_;
    std::optional<BattleHistoryRecord> pendingBattleHistory_;
};

std::int64_t unixNow();
std::string questStateName(QuestState state);

} // namespace campus
