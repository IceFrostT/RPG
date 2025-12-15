#include "Action.h"
#include "Battle.h"
#include "Utils.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include "Relic.h"
#include "ItemLibrary.h"

Action::Action(Player& p, Inventory& inv)
    : player(p), inventory(inv),
      weaponShop(weaponPool.getItems()),
      potionShop(potionPool.getItems()),
      armorShop(armorPool.getItems()),
      miscShop(miscPool.getItems()) {}

void Action::showMenu() {
    auto promptChoice = [] (int min, int max) {
        int choice = 0;
        while (true) {
            std::cout << "➤ 请选择 (" << min << "-" << max << "): ";
            if (std::cin >> choice && choice >= min && choice <= max) {
                return choice;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "输入无效，请输入数字。\n";
        }
    };

    auto printMenu = [this]() {
        std::cout << "\n╔════════════════════════╗\n";
        std::cout << "║      冒险者的抉择      ║\n";
        std::cout << "╠════════════════════════╣\n";
        std::cout << "║ 1. 查看状态            ║\n";
        std::cout << "║ 2. 使用背包            ║\n";
        std::cout << "║ 3. 休整恢复            ║\n";
        std::cout << "║ 4. 探索冒险（战斗）    ║\n";
        std::cout << "║ 5. 遗物兑换            ║\n";
        std::cout << "║ 6. 前往商店            ║\n";
        std::cout << "║ 0. 离开游戏            ║\n";
        std::cout << "╚════════════════════════╝\n";
        std::cout << " 当前状态：HP " << player.getHP() << "/" << player.getMaxHP()
                  << " | MP " << player.getMP() << "/" << player.getMaxMP()
                  << " | 金币 " << player.getGold() << "\n";
    };

    while (true) {
        printMenu();
        int choice = promptChoice(0, 6);

        switch(choice) {
            case 1: viewAttributes(); break;
            case 2: manageEquipment(); break;
            case 3: rest(); break;
            case 4: encounterRandomEnemy(); break;
            case 5: manageRelicExchange(player, inventory, relicPool); break;
            case 6: shopInterface(); break;
            case 0:
                std::cout << "期待下一次的冒险，再见！\n";
                return;
            default:
                break;
        }
    }
}

void Action::viewAttributes() {
    player.display();
    inventory.showInventory();
}

void Action::rest() {
    int heal = player.getMaxHP() / 2;
    int restoreMP = player.getMaxMP() / 2;
    int beforeHP = player.getHP();
    int beforeMP = player.getMP();

    player.changeHeal(heal);
    player.restoreMP(restoreMP);

    std::cout << "你在篝火旁短暂休整。\n";
    std::cout << "  生命 +" << (player.getHP() - beforeHP)
              << " | 法力 +" << (player.getMP() - beforeMP) << "\n";
}

void Action::encounterRandomEnemy() {
    Enemy enemy = enemyPool.getRandomNormal();
    std::cout << "你在密林中遇到了敌人: ";
    enemy.display();
    battleEnemy(enemy);
}

void Action::manageEquipment() {
    std::cout << "打开背包...\n";
    inventory.showInventory();

    if (inventory.isEmpty()) {
        std::cout << "你没有物品可以使用\n";
        return;
    }

    std::cout << "输入序号已使用物品(输入0取消): ";
    int choice;
    std::cin >> choice;

    if (choice > 0 && choice <= static_cast<int>(inventory.size())) {
        inventory.useItem(choice - 1, player);
        std::cout << "使用成功!\n";
    }
}

/*void Action::manageSkills() {
    std::cout << "技能列表\n";
    std::cout << "当前技能:\n";
    std::cout << "1. 聚气凝神\n";
    std::cout << "2. 恶魔形态\n";
    std::cout << "请选择技能（按0放弃）: ";

    int choice;
    std::cin >> choice;

    switch(choice) {
        case 1:
            player.changeHeal(0); // This would restore MP if we had that method
            std::cout << "你已回复了魔法值\n";
            break;
        case 2:
            std::cout << "你的力量增强了\n";
            break;
        default:
            std::cout << "你放弃了选择.\n";
            break;
    }
}
*/

void Action::manageRelicExchange(Player& player, Inventory& inventory,const RelicPool& relicPool) {
    // 查找可兑换卷轴
    int scrollIndex = -1;
    for (size_t i = 0; i < inventory.size(); ++i) {
        const Item& it = inventory.getItem(i);
        if (it.canExchange()) {  // 使用 bool 标记判断
            scrollIndex = static_cast<int>(i);
            break;
        }
    }

    if (scrollIndex == -1) {
        std::cout << "你没有可用的卷轴，无法兑换遗物。\n";
        return;
    }

    // 从遗物池随机抽取三件不同的遗物
    std::vector<std::unique_ptr<Relic>> options;
    int poolSize = static_cast<int>(relicPool.size());
    if (poolSize == 0) {
        std::cout << "遗物池为空，无法兑换。\n";
        return;
    }

    std::vector<int> indices;
    while (indices.size() < 3 && indices.size() < poolSize) {
        int idx = Utils::randInt(0, poolSize - 1);
        if (std::find(indices.begin(), indices.end(), idx) == indices.end()) {
            indices.push_back(idx);
        }
    }

    for (int idx : indices) {
        options.push_back(relicPool.getRelicAt(idx)->clone());
    }

    // 显示遗物选项
    std::cout << "请选择你要兑换的遗物:\n";
    for (size_t i = 0; i < options.size(); ++i) {
        std::cout << i + 1 << ". " << options[i]->getName() << ": "
                  << options[i]->getDescription() << "\n";
    }

    int choice = 0;
    while (true) {
        std::cout << "输入数字选择 (0放弃): ";
        std::cin >> choice;
        if (choice >= 0 && choice <= static_cast<int>(options.size())) break;
    }

    if (choice == 0) {
        std::cout << "你放弃了兑换。\n";
        return;
    }

    // 玩家获得遗物
    player.addRelic(std::move(options[choice - 1]));
    // 成功兑换后才消耗卷轴
    inventory.removeItem(scrollIndex);

    std::cout << "你成功兑换了遗物!\n";
}


void Action::shopInterface() {
    int shopChoice;
    do {
        std::cout << "\n=== 商店选择 ===\n";
        std::cout << "1. 武器商店\n";
        std::cout << "2. 防具商店\n";
        std::cout << "3. 药水商店\n";
        std::cout << "4. 其他商店\n";
        std::cout << "0. 退出\n";
        std::cout << "请选择商店: ";
        std::cin >> shopChoice;

        Shop* currentShop = nullptr;
        switch(shopChoice) {
            case 1: currentShop = &weaponShop; break;
            case 2: currentShop = &armorShop; break;
            case 3: currentShop = &potionShop; break;
            case 4: currentShop = &miscShop; break;
            case 0: return;
            default: std::cout << "Invalid choice\n"; continue;
        }

        currentShop->enterShop(player, inventory);
    } while (shopChoice != 0);
}

void Action::battleEnemy(Enemy& enemy) {
    Battle battle(player, enemy);
    battle.start();
    if(enemy.getHP() <= 0) {
        obtainLoot(enemy);
    }
}

void Action::obtainLoot(Enemy& enemy) {
    int gold = enemy.getGoldDrop();
    player.addGold(gold);
    std::cout << "获得金币: " << gold << "\n";

    const auto& drops = enemy.getDeathDrop();
    for(const auto& item : drops) {
        inventory.addItem(item);
        std::cout << "获得物品: " << item.getName() << "\n";
    }
}
