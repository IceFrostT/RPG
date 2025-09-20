#include <iostream>
#include "src/Player/Player.h"
#include "Warrior.h"
#include "Mage.h"
#include "Inventory.h"
#include "Action.h"
#include <windows.h>

void characterSelection(std::unique_ptr<Player>& player) {
    std::cout << "=== 创建角色 ===\n";
    std::cout << "选择你的职业:\n";
    std::cout << "1. 战士 \n";
    std::cout << "2. 魔法师\n";
    std::cout << "3. 冒险者\n";

    int choice;
    std::string name;

    std::cout << "输入选项: ";
    std::cin >> choice;

    std::cout << "输入角色名: ";
    std::cin >> name;

    switch(choice) {
        case 1:
            player = std::make_unique<Warrior>(name);
            std::cout << "创建英勇的战士: " << name << "\n";
            break;
        case 2:
            player = std::make_unique<Mage>(name);
            std::cout << "创建邪恶的巫师: " << name << "\n";
            break;
        default:
            player = std::make_unique<Player>(name, 100);
            std::cout << "创建无辜的冒险者: " << name << "\n";
            break;
    }

    player->display();
}

int main() {
    SetConsoleOutputCP(CP_UTF8);   // 设置输出为 UTF-8
    SetConsoleCP(CP_UTF8);         // 设置输入为 UTF-8（可选）

    std::cout << "欢迎来到冰霜冒险世界！\n";

    std::unique_ptr<Player> player;
    characterSelection(player);

    Inventory inventory;

    // Give player some starting items
    inventory.addItem(Item("治疗药水", ItemType::Potion, 25, std::make_unique<HealEffect>(20)));
    inventory.addItem(Item("短剑（未实装）", ItemType::Weapon, 75, std::make_unique<AttackBoostEffect>(3)));

    std::cout << "\n你获得了一些基础物资!\n";
    inventory.showInventory();

    Action gameAction(*player, inventory);
    gameAction.showMenu();

    std::cout << "\n感谢游玩！~你最后的属性是：\n";
    player->display();

    return 0;
}

//==================== Compilation Instructions ====================
/*
To compile this project, save each section as separate files with the appropriate extensions (.h/.cpp).

File structure:
- Utils.h / Utils.cpp
- Item.h / Item.cpp
- Player.h / Player.cpp
- Enemy.h / Enemy.cpp
- Warrior.h / Warrior.cpp
- Mage.h / Mage.cpp
- Inventory.h / Inventory.cpp
- ItemPool.h / ItemPool.cpp
- EnemyPool.h / EnemyPool.cpp
- Shop.h / Shop.cpp
- Battle.h / Battle.cpp
- Action.h / Action.cpp
- main.cpp

Compile with:
g++ -std=c++14 *.cpp -o rpg_game

Or using a makefile:
CXX = g++
CXXFLAGS = -std=c++14 -Wall -Wextra
TARGET = rpg_game
SOURCES = $(wildcard *.cpp)

$(TARGET): $(SOURCES)
    $(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES)

clean:
    rm -f $(TARGET)
*/