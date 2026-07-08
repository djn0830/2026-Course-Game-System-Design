#include "campus/Core.hpp"

#include <cassert>
#include <iostream>

using namespace campus;

int main() {
    {
        Character player("Tester");
        const int oldLevel = player.level();
        player.gainExp(500);
        assert(player.level() > oldLevel);
        assert(player.maxHp() > 100);
    }

    {
        Character player("InventoryTester");
        player.takeDamage(60);
        Inventory bag;
        bag.add(createItemById(3), 2);
        const int before = player.hp();
        UseResult result = bag.use(3, player);
        assert(result.success);
        assert(player.hp() > before);
        assert(bag.count(3) == 1);
    }

    {
        Character player("QuestTester");
        QuestManager quests;
        quests.resetDefaults();
        std::string message;
        assert(quests.accept(1, message));
        auto updates = quests.notify("battle_win");
        assert(!updates.empty());
        assert(quests.claim(1, player, message));
        assert(player.gold() > 120);
    }

    {
        Character player("ShopTester");
        Inventory bag;
        Shop shop;
        std::string message;
        assert(shop.buy(1, player, bag, message));
        assert(bag.count(1) == 1);
        assert(shop.sell(1, player, bag, message));
        assert(bag.count(1) == 0);
    }

    {
        Character player("BattleTester");
        BattleState battle(createEnemy(0, player.level()), 12345);
        while (!battle.finished() && player.alive()) {
            ActionResult action = battle.playerAttack(player);
            if (!action.battleFinished) battle.enemyTurn(player);
        }
        assert(battle.finished());
    }

    {
        GameModel model;
        model.newGame("IntegrationTester");
        model.startBattle(0);
        assert(model.hasActiveBattle());
        for (int i = 0; i < 50 && model.battle() && !model.battle()->finished(); ++i) model.battleAttack();
        assert(model.battle()->finished());
        assert(model.consumePendingBattleHistory().has_value());
    }

    std::cout << "All CampusRPG core tests passed.\n";
    return 0;
}
