#include <iostream>
#include <memory>
#ifdef _WIN32
#include <windows.h>
#endif

#include "Player.h"
#include "warrior.h"
#include "Mage.h"
#include "Item.h"
#include "Inventory.h"
#include "Action.h"

void characterSelection(std::unique_ptr<Player>& player) {
    std::cout << "=== 创建角色 ===\n";
    std::cout << "选择职业:\n1. 战士\n2. 魔法师\n3. 冒险者\n";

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
        default:
            player = std::make_unique<Player>(name, 100);
            std::cout << "创建冒险者: " << name << "\n";
            break;
    }

    player->display();
}

int main() {
    // 设置 UTF-8 控制台（仅在 Windows 上可用）
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    std::cout << "欢迎来到冰霜冒险世界！\n";

    std::unique_ptr<Player> player;
    characterSelection(player);

    // 给玩家初始物品，直接加到玩家的背包
    player->getInventory().addItem(Item("治疗药水", ItemType::Potion, 25, std::make_unique<HealEffect>(20), false));
    player->getInventory().addItem(Item("智慧之刃", ItemType::Weapon, 75, std::make_unique<AttackBoostEffect>(5), false));
    player->getInventory().addItem(Item("三相之力",ItemType::Weapon,0,std::make_unique<addSIDEffect>(10,5,5),false));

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