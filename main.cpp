#include <iostream>
#include <memory>
#include "platform_console.h"

#include "Player.h"
#include "Warrior.h"
#include "Mage.h"
#include "Assassin.h"
#include "Item.h"
#include "Inventory.h"
#include "ItemLibrary.h"
#include "Action.h"

void characterSelection(std::unique_ptr<Player>& player) {
    std::cout << "=== 创建角色 ===\n";
    std::cout << "选择职业:\n1. 战士\n2. 魔法师\n3. 冒险者\n4. 刺客\n";

    int choice;
    std::string name;
    std::cout << "输入选项: ";
    std::cin >> choice;

    std::cout << "输入角色名: ";
    std::cin >> name;

    switch(choice) {
        case 1:
            player = std::make_unique<Warrior>(name);
            std::cout << "创建战士: " << name << "\n";
            break;
        case 2:
            player = std::make_unique<Mage>(name);
            std::cout << "创建魔法师: " << name << "\n";
            break;
        case 4:
            player = std::make_unique<Assassin>(name);
            std::cout << "创建刺客: " << name << "\n";
            break;
        default:
            player = std::make_unique<Player>(name, 100);
            std::cout << "创建冒险者: " << name << "\n";
            break;
    }

    player->display();
}

int main() {
    // 设置 UTF-8 控制台
    configure_console();

    std::cout << "欢迎来到冰霜冒险世界！\n";

    std::unique_ptr<Player> player;
    characterSelection(player);

    // 给玩家初始物品，直接加到玩家的背包
    for (const auto &starter : ItemLibrary::starterKit()) {
        player->getInventory().addItem(makeItem(starter));
    }

    std::cout << "\n你获得了一些基础物资!\n";
    player->getInventory().showInventory();

    // 传入玩家背包
    Action gameAction(*player, player->getInventory());
    gameAction.showMenu();

    std::cout << "\n游戏结束，你的最终状态：\n";
    player->display();
    player->getInventory().showInventory();

    return 0;
}
