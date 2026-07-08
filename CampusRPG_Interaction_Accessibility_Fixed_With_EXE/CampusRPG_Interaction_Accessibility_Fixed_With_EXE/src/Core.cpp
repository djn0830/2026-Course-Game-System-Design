#include "campus/Core.hpp"

#include <cmath>
#include <sstream>
#include <stdexcept>

namespace campus {
namespace {
int clampInt(int value, int low, int high) {
    return std::max(low, std::min(value, high));
}

}

std::int64_t unixNow() {
    return std::chrono::duration_cast<std::chrono::seconds>(
               std::chrono::system_clock::now().time_since_epoch())
        .count();
}

std::string questStateName(QuestState state) {
    switch (state) {
        case QuestState::Available: return "Available";
        case QuestState::Accepted: return "Accepted";
        case QuestState::Completed: return "Completed";
        case QuestState::Claimed: return "Claimed";
    }
    return "Unknown";
}

Character::Character(std::string name) {
    data_.name = name.empty() ? "Player" : std::move(name);
}

int Character::expToNext() const noexcept {
    return 100 + (data_.level - 1) * 55;
}

int Character::gainExp(int amount) {
    if (amount <= 0) return 0;
    data_.exp += amount;
    int levelsGained = 0;
    while (data_.exp >= expToNext()) {
        data_.exp -= expToNext();
        ++data_.level;
        ++levelsGained;
        data_.maxHp += 18;
        data_.attack += 4;
        data_.defense += 2;
        data_.hp = data_.maxHp;
        data_.score += 150;
    }
    return levelsGained;
}

int Character::heal(int amount) {
    if (amount <= 0) return 0;
    const int before = data_.hp;
    data_.hp = clampInt(data_.hp + amount, 0, data_.maxHp);
    return data_.hp - before;
}

int Character::takeDamage(int rawDamage) {
    const int actual = std::max(1, rawDamage - data_.defense);
    data_.hp = std::max(0, data_.hp - actual);
    return actual;
}

bool Character::spendGold(int amount) {
    if (amount < 0 || data_.gold < amount) return false;
    data_.gold -= amount;
    return true;
}

void Character::addGold(int amount) {
    data_.gold = std::max(0, data_.gold + amount);
}

void Character::addAttack(int amount) {
    data_.attack = std::max(1, data_.attack + amount);
}

void Character::addDefense(int amount) {
    data_.defense = std::max(0, data_.defense + amount);
}

void Character::addWin(int scoreGain) {
    ++data_.wins;
    data_.score += std::max(0, scoreGain);
}

void Character::reviveAfterLoss() {
    const int penalty = std::max(5, data_.gold / 10);
    data_.gold = std::max(0, data_.gold - penalty);
    data_.hp = std::max(1, data_.maxHp / 2);
}

void Character::setHp(int hp) {
    data_.hp = clampInt(hp, 0, data_.maxHp);
}

void Character::loadRecord(const CharacterRecord& record) {
    data_ = record;
    if (data_.name.empty()) data_.name = "Player";
    data_.level = std::max(1, data_.level);
    data_.maxHp = std::max(1, data_.maxHp);
    data_.hp = clampInt(data_.hp, 0, data_.maxHp);
    data_.attack = std::max(1, data_.attack);
    data_.defense = std::max(0, data_.defense);
    data_.gold = std::max(0, data_.gold);
}

Food::Food(int id, std::string name, int price, int healAmount, int expBonus)
    : Item(id, std::move(name), price), healAmount_(healAmount), expBonus_(expBonus) {}

std::string Food::description() const {
    return "Recover " + std::to_string(healAmount_) + " HP and gain " + std::to_string(expBonus_) + " EXP";
}

UseResult Food::use(Character& character) const {
    const int healed = character.heal(healAmount_);
    const int levels = character.gainExp(expBonus_);
    std::string msg = name_ + ": HP +" + std::to_string(healed) + ", EXP +" + std::to_string(expBonus_);
    if (levels > 0) msg += " (Level up x" + std::to_string(levels) + ")";
    return {true, true, msg};
}

std::unique_ptr<Item> Food::clone() const { return std::make_unique<Food>(*this); }
ItemRecord Food::toRecord(int count) const { return {id_, type(), name_, price_, count, healAmount_, expBonus_}; }

Medicine::Medicine(int id, std::string name, int price, int healAmount)
    : Item(id, std::move(name), price), healAmount_(healAmount) {}

std::string Medicine::description() const {
    return "Recover " + std::to_string(healAmount_) + " HP";
}

UseResult Medicine::use(Character& character) const {
    if (character.hp() >= character.maxHp()) return {false, false, "HP is already full"};
    const int healed = character.heal(healAmount_);
    return {true, true, name_ + ": HP +" + std::to_string(healed)};
}

std::unique_ptr<Item> Medicine::clone() const { return std::make_unique<Medicine>(*this); }
ItemRecord Medicine::toRecord(int count) const { return {id_, type(), name_, price_, count, healAmount_, 0}; }

Equipment::Equipment(int id, std::string name, int price, int attackBonus, int defenseBonus)
    : Item(id, std::move(name), price), attackBonus_(attackBonus), defenseBonus_(defenseBonus) {}

std::string Equipment::description() const {
    return "Permanent ATK +" + std::to_string(attackBonus_) + ", DEF +" + std::to_string(defenseBonus_);
}

UseResult Equipment::use(Character& character) const {
    character.addAttack(attackBonus_);
    character.addDefense(defenseBonus_);
    return {true, true, name_ + " equipped: ATK +" + std::to_string(attackBonus_) + ", DEF +" + std::to_string(defenseBonus_)};
}

std::unique_ptr<Item> Equipment::clone() const { return std::make_unique<Equipment>(*this); }
ItemRecord Equipment::toRecord(int count) const { return {id_, type(), name_, price_, count, attackBonus_, defenseBonus_}; }

std::unique_ptr<Item> createItemById(int id) {
    switch (id) {
        case 1: return std::make_unique<Food>(1, "Energy Sandwich", 28, 22, 8);
        case 2: return std::make_unique<Food>(2, "Campus Bento", 46, 38, 14);
        case 3: return std::make_unique<Medicine>(3, "First-Aid Spray", 55, 62);
        case 4: return std::make_unique<Medicine>(4, "Recovery Capsule", 95, 125);
        case 5: return std::make_unique<Equipment>(5, "Lab Gloves", 130, 6, 1);
        case 6: return std::make_unique<Equipment>(6, "Guardian Badge", 175, 2, 7);
        default: return nullptr;
    }
}

std::unique_ptr<Item> createItemFromRecord(const ItemRecord& r) {
    switch (r.type) {
        case ItemType::Food: return std::make_unique<Food>(r.id, r.name, r.price, r.p1, r.p2);
        case ItemType::Medicine: return std::make_unique<Medicine>(r.id, r.name, r.price, r.p1);
        case ItemType::Equipment: return std::make_unique<Equipment>(r.id, r.name, r.price, r.p1, r.p2);
    }
    return nullptr;
}

std::string itemTypeName(ItemType type) {
    switch (type) {
        case ItemType::Food: return "Food";
        case ItemType::Medicine: return "Medicine";
        case ItemType::Equipment: return "Equipment";
    }
    return "Unknown";
}

void Inventory::clear() { items_.clear(); }

void Inventory::add(std::unique_ptr<Item> item, int count) {
    if (!item || count <= 0) return;
    const int id = item->id();
    auto it = items_.find(id);
    if (it == items_.end()) {
        items_.emplace(id, Stack{std::move(item), count});
    } else {
        it->second.count += count;
    }
}

bool Inventory::removeOne(int itemId) {
    auto it = items_.find(itemId);
    if (it == items_.end() || it->second.count <= 0) return false;
    --it->second.count;
    if (it->second.count == 0) items_.erase(it);
    return true;
}

UseResult Inventory::use(int itemId, Character& character) {
    auto it = items_.find(itemId);
    if (it == items_.end()) return {false, false, "Item not found"};
    UseResult result = it->second.item->use(character);
    if (result.success && result.consumed) removeOne(itemId);
    return result;
}

int Inventory::count(int itemId) const {
    const auto it = items_.find(itemId);
    return it == items_.end() ? 0 : it->second.count;
}

std::vector<ItemView> Inventory::view(bool sortByPriceDescending) const {
    std::vector<ItemView> result;
    result.reserve(items_.size());
    for (const auto& [id, stack] : items_) {
        result.push_back({id, stack.item->type(), stack.item->name(), stack.item->description(), stack.item->price(), stack.count});
    }
    std::sort(result.begin(), result.end(), [sortByPriceDescending](const ItemView& a, const ItemView& b) {
        if (sortByPriceDescending && a.price != b.price) return a.price > b.price;
        if (a.type != b.type) return static_cast<int>(a.type) < static_cast<int>(b.type);
        return a.id < b.id;
    });
    return result;
}

std::vector<ItemRecord> Inventory::records() const {
    std::vector<ItemRecord> result;
    result.reserve(items_.size());
    for (const auto& [id, stack] : items_) result.push_back(stack.item->toRecord(stack.count));
    std::sort(result.begin(), result.end(), [](const ItemRecord& a, const ItemRecord& b) { return a.id < b.id; });
    return result;
}

void Inventory::loadRecords(const std::vector<ItemRecord>& records) {
    clear();
    for (const auto& r : records) add(createItemFromRecord(r), r.count);
}

bool Quest::accept() {
    if (data_.state != QuestState::Available) return false;
    data_.state = QuestState::Accepted;
    return true;
}

bool Quest::onEvent(const std::string& eventName, int amount) {
    if (data_.state != QuestState::Accepted || data_.target != eventName || amount <= 0) return false;
    data_.progress = std::min(data_.targetCount, data_.progress + amount);
    if (data_.progress >= data_.targetCount) data_.state = QuestState::Completed;
    return true;
}

bool Quest::claim(Character& character, std::string& message) {
    if (data_.state != QuestState::Completed) {
        message = "Quest is not ready to claim";
        return false;
    }
    data_.state = QuestState::Claimed;
    const int levels = character.gainExp(data_.expReward);
    character.addGold(data_.goldReward);
    message = "Quest reward: EXP +" + std::to_string(data_.expReward) + ", Gold +" + std::to_string(data_.goldReward);
    if (levels > 0) message += " (Level up x" + std::to_string(levels) + ")";
    return true;
}

void QuestManager::resetDefaults() {
    quests_.clear();
    quests_.emplace_back(QuestRecord{1, "First Victory", "Win one campus battle", "battle_win", 1, 0, 45, 55, QuestState::Available});
    quests_.emplace_back(QuestRecord{2, "Smart Shopper", "Buy two items from the campus shop", "buy_item", 2, 0, 30, 80, QuestState::Available});
    quests_.emplace_back(QuestRecord{3, "Campus Guardian", "Win three battles", "battle_win", 3, 0, 100, 160, QuestState::Available});
    quests_.emplace_back(QuestRecord{4, "Prepared Student", "Use three backpack items", "use_item", 3, 0, 60, 70, QuestState::Available});
}

std::vector<QuestRecord> QuestManager::records() const {
    std::vector<QuestRecord> out;
    out.reserve(quests_.size());
    for (const auto& q : quests_) out.push_back(q.record());
    return out;
}

void QuestManager::loadRecords(const std::vector<QuestRecord>& records) {
    quests_.clear();
    for (const auto& r : records) quests_.emplace_back(r);
    if (quests_.empty()) resetDefaults();
}

bool QuestManager::accept(int id, std::string& message) {
    auto it = std::find_if(quests_.begin(), quests_.end(), [id](const Quest& q) { return q.record().id == id; });
    if (it == quests_.end()) {
        message = "Quest not found";
        return false;
    }
    if (!it->accept()) {
        message = "Quest cannot be accepted in its current state";
        return false;
    }
    message = "Quest accepted: " + it->record().name;
    return true;
}

bool QuestManager::claim(int id, Character& character, std::string& message) {
    auto it = std::find_if(quests_.begin(), quests_.end(), [id](const Quest& q) { return q.record().id == id; });
    if (it == quests_.end()) {
        message = "Quest not found";
        return false;
    }
    return it->claim(character, message);
}

std::vector<std::string> QuestManager::notify(const std::string& eventName, int amount) {
    std::vector<std::string> messages;
    for (auto& q : quests_) {
        const QuestState before = q.record().state;
        if (q.onEvent(eventName, amount)) {
            if (q.record().state == QuestState::Completed && before != QuestState::Completed) {
                messages.push_back("Quest completed: " + q.record().name);
            }
        }
    }
    return messages;
}

Enemy::Enemy(std::string name, int maxHp, int attack, int defense, int rewardExp, int rewardGold)
    : name_(std::move(name)), hp_(maxHp), maxHp_(maxHp), attack_(attack), defense_(defense), rewardExp_(rewardExp), rewardGold_(rewardGold) {}

int Enemy::takeDamage(int rawDamage, bool guarded) {
    int actual = std::max(1, rawDamage - defense_);
    if (guarded) actual = std::max(1, actual / 2);
    hp_ = std::max(0, hp_ - actual);
    return actual;
}

int Enemy::heal(int amount) {
    const int before = hp_;
    hp_ = clampInt(hp_ + amount, 0, maxHp_);
    return hp_ - before;
}

CampusSlime::CampusSlime(int level)
    : Enemy("Campus Slime", 72 + level * 14, 13 + level * 3, 3 + level, 34 + level * 9, 28 + level * 6) {}
std::unique_ptr<Enemy> CampusSlime::clone() const { return std::make_unique<CampusSlime>(*this); }

LabRobot::LabRobot(int level)
    : Enemy("Lab Robot", 95 + level * 18, 18 + level * 4, 7 + level * 2, 52 + level * 12, 45 + level * 8) {}
std::unique_ptr<Enemy> LabRobot::clone() const { return std::make_unique<LabRobot>(*this); }

ExamPhantom::ExamPhantom(int level)
    : Enemy("Exam Phantom", 118 + level * 21, 22 + level * 5, 5 + level * 2, 76 + level * 15, 68 + level * 10) {}
std::unique_ptr<Enemy> ExamPhantom::clone() const { return std::make_unique<ExamPhantom>(*this); }

std::unique_ptr<Enemy> createEnemy(int index, int playerLevel) {
    switch (index) {
        case 0: return std::make_unique<CampusSlime>(playerLevel);
        case 1: return std::make_unique<LabRobot>(playerLevel);
        case 2: return std::make_unique<ExamPhantom>(playerLevel);
        default: return std::make_unique<CampusSlime>(playerLevel);
    }
}

BattleState::BattleState(std::unique_ptr<Enemy> enemy, std::uint32_t seed)
    : enemy_(std::move(enemy)), rng_(seed) {
    if (!enemy_) throw std::invalid_argument("BattleState requires an enemy");
}

ActionResult BattleState::finishIfNeeded(Character& player, const std::string& prefix) {
    if (!enemy_->alive()) {
        finished_ = true;
        playerWon_ = true;
        return {true, true, true, 0, prefix + " Enemy defeated."};
    }
    if (!player.alive()) {
        finished_ = true;
        playerWon_ = false;
        return {true, true, false, 0, prefix + " Player defeated."};
    }
    return {true, false, false, 0, prefix};
}

ActionResult BattleState::playerAttack(Character& player) {
    if (finished_) return {false, true, playerWon_, 0, "Battle is already finished"};
    const int damage = enemy_->takeDamage(player.attack(), enemyGuard_);
    enemyGuard_ = false;
    ++turns_;
    if (skillCooldown_ > 0) --skillCooldown_;
    auto result = finishIfNeeded(player, "Normal attack dealt " + std::to_string(damage) + " damage.");
    result.damage = damage;
    return result;
}

ActionResult BattleState::playerSkill(Character& player) {
    if (finished_) return {false, true, playerWon_, 0, "Battle is already finished"};
    if (skillCooldown_ > 0) return {false, false, false, 0, "Skill cooldown: " + std::to_string(skillCooldown_) + " turn(s)"};
    const int raw = static_cast<int>(std::round(player.attack() * 1.75));
    const int damage = enemy_->takeDamage(raw, enemyGuard_);
    enemyGuard_ = false;
    skillCooldown_ = 3;
    ++turns_;
    auto result = finishIfNeeded(player, "Focus Burst dealt " + std::to_string(damage) + " damage.");
    result.damage = damage;
    return result;
}

ActionResult BattleState::playerGuard(Character& player) {
    if (finished_) return {false, true, playerWon_, 0, "Battle is already finished"};
    playerGuard_ = true;
    ++turns_;
    if (skillCooldown_ > 0) --skillCooldown_;
    return finishIfNeeded(player, "You take a defensive stance.");
}

AIChoice BattleState::chooseAI(const Character& player) {
    const double enemyHpRatio = static_cast<double>(enemy_->hp()) / enemy_->maxHp();
    const double playerHpRatio = static_cast<double>(player.hp()) / player.maxHp();
    std::uniform_int_distribution<int> jitter(0, 12);

    std::vector<std::pair<EnemyAction, int>> utility;
    utility.push_back({EnemyAction::Attack, 48 + static_cast<int>(enemy_->aggression() * 20) + jitter(rng_)});
    utility.push_back({EnemyAction::HeavyAttack, 30 + static_cast<int>(enemy_->aggression() * 35) + (playerHpRatio < 0.35 ? 28 : 0) + jitter(rng_)});
    utility.push_back({EnemyAction::Heal, (enemyHpRatio < 0.45 ? 72 : 12) + (enemyHpRatio < 0.22 ? 25 : 0) + jitter(rng_)});
    utility.push_back({EnemyAction::Guard, (enemyHpRatio < 0.5 ? 46 : 18) + (playerHpRatio > 0.7 ? 18 : 0) + jitter(rng_)});

    const auto best = std::max_element(utility.begin(), utility.end(), [](const auto& a, const auto& b) { return a.second < b.second; });
    AIChoice choice;
    choice.action = best->first;
    choice.utility = best->second;
    switch (choice.action) {
        case EnemyAction::Attack: choice.reason = "stable damage has the highest utility"; break;
        case EnemyAction::HeavyAttack: choice.reason = "player HP is low, so finishing pressure is valuable"; break;
        case EnemyAction::Heal: choice.reason = "enemy HP is low, so survival utility dominates"; break;
        case EnemyAction::Guard: choice.reason = "defense can reduce the player's next burst"; break;
    }
    return choice;
}

ActionResult BattleState::enemyTurn(Character& player) {
    if (finished_) return {false, true, playerWon_, 0, "Battle is already finished"};
    lastAIChoice_ = chooseAI(player);
    int amount = 0;
    std::string message;

    switch (lastAIChoice_.action) {
        case EnemyAction::Attack: {
            int raw = enemy_->attack();
            if (playerGuard_) raw = std::max(1, raw / 2);
            amount = player.takeDamage(raw);
            message = enemy_->name() + " attacks for " + std::to_string(amount) + " damage";
            break;
        }
        case EnemyAction::HeavyAttack: {
            int raw = static_cast<int>(std::round(enemy_->attack() * 1.45));
            if (playerGuard_) raw = std::max(1, raw / 2);
            amount = player.takeDamage(raw);
            message = enemy_->name() + " uses " + enemy_->specialName() + " for " + std::to_string(amount) + " damage";
            break;
        }
        case EnemyAction::Heal: {
            amount = enemy_->heal(std::max(14, enemy_->maxHp() / 4));
            message = enemy_->name() + " repairs/heals " + std::to_string(amount) + " HP";
            break;
        }
        case EnemyAction::Guard: {
            enemyGuard_ = true;
            message = enemy_->name() + " guards against the next attack";
            break;
        }
    }
    playerGuard_ = false;
    message += " [AI utility " + std::to_string(lastAIChoice_.utility) + ": " + lastAIChoice_.reason + "]";
    auto result = finishIfNeeded(player, message);
    result.damage = amount;
    return result;
}

ActionResult BattleState::tryEscape(Character& player) {
    if (finished_) return {false, true, playerWon_, 0, "Battle is already finished"};
    std::uniform_int_distribution<int> chance(1, 100);
    ++turns_;
    if (chance(rng_) <= 55) {
        finished_ = true;
        playerWon_ = false;
        escaped_ = true;
        return {true, true, false, 0, "Escape succeeded. No rewards gained."};
    }
    if (skillCooldown_ > 0) --skillCooldown_;
    return finishIfNeeded(player, "Escape failed.");
}

Shop::Shop() : stock_{{1, 99}, {2, 99}, {3, 99}, {4, 99}, {5, 20}, {6, 20}} {}

bool Shop::buy(int itemId, Character& character, Inventory& inventory, std::string& message) {
    auto item = createItemById(itemId);
    if (!item) {
        message = "Unknown product";
        return false;
    }
    auto stockIt = std::find_if(stock_.begin(), stock_.end(), [itemId](const ShopEntry& e) { return e.itemId == itemId; });
    if (stockIt == stock_.end() || stockIt->stock <= 0) {
        message = "Out of stock";
        return false;
    }
    if (!character.spendGold(item->price())) {
        message = "Not enough gold";
        return false;
    }
    message = "Purchased " + item->name() + " for " + std::to_string(item->price()) + " gold";
    inventory.add(std::move(item));
    --stockIt->stock;
    return true;
}

bool Shop::sell(int itemId, Character& character, Inventory& inventory, std::string& message) {
    const auto views = inventory.view();
    auto it = std::find_if(views.begin(), views.end(), [itemId](const ItemView& v) { return v.id == itemId; });
    if (it == views.end()) {
        message = "Item not found in backpack";
        return false;
    }
    const int value = std::max(1, it->price / 2);
    if (!inventory.removeOne(itemId)) return false;
    character.addGold(value);
    message = "Sold " + it->name + " for " + std::to_string(value) + " gold";
    return true;
}

GameModel::GameModel() { newGame("Player"); }

void GameModel::newGame(const std::string& name) {
    player_ = Character(name);
    inventory_.clear();
    inventory_.add(createItemById(1), 2);
    inventory_.add(createItemById(3), 1);
    quests_.resetDefaults();
    shop_ = Shop();
    battle_.reset();
    stats_.clear();
    logs_.clear();
    pendingBattleHistory_.reset();
    addLog("New campus adventure started.");
    recordStat();
}

void GameModel::startBattle(int enemyIndex) {
    battle_.emplace(createEnemy(enemyIndex, player_.level()));
    addLog("Battle started against " + battle_->enemy().name() + ".");
}

ActionResult GameModel::afterPlayerAction(ActionResult result) {
    if (!battle_) return {false, false, false, 0, "No active battle"};
    if (result.success) addLog(result.message);
    finalizeBattleIfNeeded(result);
    if (!result.battleFinished && result.success && battle_ && !battle_->finished()) {
        ActionResult enemy = battle_->enemyTurn(player_);
        addLog(enemy.message);
        result.message += "\n" + enemy.message;
        if (enemy.battleFinished) {
            result.battleFinished = true;
            result.playerWon = enemy.playerWon;
            finalizeBattleIfNeeded(result);
        }
    }
    return result;
}

void GameModel::finalizeBattleIfNeeded(ActionResult& result) {
    if (!battle_ || !battle_->finished() || !result.battleFinished) return;

    BattleHistoryRecord history;
    history.enemyName = battle_->enemy().name();
    history.turns = battle_->turns();
    history.timestamp = unixNow();

    if (battle_->playerWon()) {
        const int expGain = battle_->enemy().rewardExp();
        const int goldGain = battle_->enemy().rewardGold();
        const int levels = player_.gainExp(expGain);
        player_.addGold(goldGain);
        player_.addWin(100 + battle_->enemy().maxHp());
        history.result = "WIN";
        history.hpLeft = player_.hp();
        history.expGained = expGain;
        history.goldGained = goldGain;
        addLog("Victory rewards: EXP +" + std::to_string(expGain) + ", Gold +" + std::to_string(goldGain));
        if (levels > 0) addLog("Level up! Current level: " + std::to_string(player_.level()));
        notifyQuestEvent("battle_win");
    } else {
        history.result = player_.alive() ? "ESCAPE" : "LOSS";
        history.hpLeft = player_.hp();
        if (!player_.alive()) {
            player_.reviveAfterLoss();
            addLog("Defeat: revived at the dormitory with a gold penalty.");
        }
    }
    pendingBattleHistory_ = history;
    recordStat();
}

ActionResult GameModel::battleAttack() {
    if (!battle_) return {false, false, false, 0, "No active battle"};
    return afterPlayerAction(battle_->playerAttack(player_));
}

ActionResult GameModel::battleSkill() {
    if (!battle_) return {false, false, false, 0, "No active battle"};
    return afterPlayerAction(battle_->playerSkill(player_));
}

ActionResult GameModel::battleGuard() {
    if (!battle_) return {false, false, false, 0, "No active battle"};
    return afterPlayerAction(battle_->playerGuard(player_));
}

ActionResult GameModel::battleEscape() {
    if (!battle_) return {false, false, false, 0, "No active battle"};
    return afterPlayerAction(battle_->tryEscape(player_));
}

ActionResult GameModel::battleUseItem(int itemId) {
    if (!battle_) return {false, false, false, 0, "No active battle"};
    UseResult used = inventory_.use(itemId, player_);
    if (!used.success) return {false, false, false, 0, used.message};
    notifyQuestEvent("use_item");
    ActionResult result{true, false, false, 0, used.message};
    return afterPlayerAction(result);
}

bool GameModel::buyItem(int itemId, std::string& message) {
    const bool ok = shop_.buy(itemId, player_, inventory_, message);
    addLog(message);
    if (ok) {
        notifyQuestEvent("buy_item");
        recordStat();
    }
    return ok;
}

bool GameModel::sellItem(int itemId, std::string& message) {
    const bool ok = shop_.sell(itemId, player_, inventory_, message);
    addLog(message);
    if (ok) recordStat();
    return ok;
}

UseResult GameModel::useItem(int itemId) {
    UseResult result = inventory_.use(itemId, player_);
    addLog(result.message);
    if (result.success) {
        notifyQuestEvent("use_item");
        recordStat();
    }
    return result;
}

bool GameModel::deleteItem(int itemId, std::string& message) {
    if (!inventory_.removeOne(itemId)) {
        message = "Item not found";
        return false;
    }
    message = "Deleted one item from the backpack";
    addLog(message);
    return true;
}

bool GameModel::acceptQuest(int questId, std::string& message) {
    const bool ok = quests_.accept(questId, message);
    addLog(message);
    return ok;
}

bool GameModel::claimQuest(int questId, std::string& message) {
    const bool ok = quests_.claim(questId, player_, message);
    addLog(message);
    if (ok) recordStat();
    return ok;
}

void GameModel::notifyQuestEvent(const std::string& eventName, int amount) {
    for (auto& message : quests_.notify(eventName, amount)) addLog(message);
}

void GameModel::restAtDorm() {
    const int cost = 10;
    if (!player_.spendGold(cost)) {
        addLog("Dorm rest failed: not enough gold.");
        return;
    }
    const int healed = player_.heal(player_.maxHp());
    addLog("Dorm rest: HP +" + std::to_string(healed) + ", cost " + std::to_string(cost) + " gold.");
    recordStat();
}

void GameModel::studyAtLibrary() {
    const int expGain = 18 + player_.level() * 2;
    const int levels = player_.gainExp(expGain);
    addLog("Library study session: EXP +" + std::to_string(expGain));
    if (levels > 0) addLog("Level up from study!");
    recordStat();
}

void GameModel::applyWorldEvent(const std::string& eventName) {
    if (eventName == "rain") {
        const int healed = player_.heal(12);
        addLog("Timed event - Campus rain: calm atmosphere restores " + std::to_string(healed) + " HP.");
    } else if (eventName == "club_fair") {
        player_.addGold(22);
        addLog("Timed event - Club fair: mini-game reward Gold +22.");
    } else if (eventName == "pop_quiz") {
        const int levels = player_.gainExp(20);
        addLog("Timed event - Pop quiz cleared: EXP +20.");
        if (levels > 0) addLog("Level up after pop quiz!");
    } else if (eventName == "lost_wallet") {
        const int reward = 35;
        player_.addGold(reward);
        addLog("Timed event - Returned a lost wallet: Gold +35.");
    } else {
        addLog("Timed event: " + eventName);
    }
    recordStat();
}

void GameModel::addLog(std::string message) {
    if (message.empty()) return;
    logs_.push_back(std::move(message));
    if (logs_.size() > 120) logs_.erase(logs_.begin(), logs_.begin() + 20);
}

void GameModel::clearBattle() { battle_.reset(); }

void GameModel::recordStat() {
    stats_.push_back({unixNow(), player_.level(), player_.hp(), player_.gold(), player_.exp()});
    if (stats_.size() > 200) stats_.erase(stats_.begin(), stats_.begin() + 25);
}

void GameModel::restore(const CharacterRecord& character,
                        const std::vector<ItemRecord>& items,
                        const std::vector<QuestRecord>& quests,
                        const std::vector<StatPoint>& stats) {
    player_.loadRecord(character);
    inventory_.loadRecords(items);
    quests_.loadRecords(quests);
    battle_.reset();
    stats_ = stats;
    if (stats_.empty()) recordStat();
    logs_.clear();
    addLog("Save data loaded successfully.");
    pendingBattleHistory_.reset();
}

std::optional<BattleHistoryRecord> GameModel::consumePendingBattleHistory() {
    auto out = pendingBattleHistory_;
    pendingBattleHistory_.reset();
    return out;
}

} // namespace campus
