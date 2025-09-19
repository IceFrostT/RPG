#include <iostream>
#include "Player.h"
#include "Warrior.h"
#include "Mage.h"
#include "Inventory.h"
#include "Action.h"

void characterSelection(std::unique_ptr<Player>& player) {
    std::cout << "=== Character Creation ===\n";
    std::cout << "Choose your class:\n";
    std::cout << "1. Warrior (High HP and Strength)\n";
    std::cout << "2. Mage (High MP and Intelligence)\n";
    std::cout << "3. Basic Adventurer (Balanced stats)\n";

    int choice;
    std::string name;

    std::cout << "Enter choice: ";
    std::cin >> choice;

    std::cout << "Enter your character name: ";
    std::cin >> name;

    switch(choice) {
        case 1:
            player = std::make_unique<Warrior>(name);
            std::cout << "Created Warrior: " << name << "\n";
            break;
        case 2:
            player = std::make_unique<Mage>(name);
            std::cout << "Created Mage: " << name << "\n";
            break;
        default:
            player = std::make_unique<Player>(name, 100);
            std::cout << "Created Adventurer: " << name << "\n";
            break;
    }

    player->display();
}

int main() {
    std::cout << "Welcome to the RPG Adventure Game!\n";

    std::unique_ptr<Player> player;
    characterSelection(player);

    Inventory inventory;

    // Give player some starting items
    inventory.addItem(Item("Starter Potion", ItemType::Potion, 25, std::make_unique<HealEffect>(20)));
    inventory.addItem(Item("Basic Sword", ItemType::Weapon, 75, std::make_unique<AttackBoostEffect>(3)));

    std::cout << "\nYou start with some basic equipment!\n";
    inventory.showInventory();

    Action gameAction(*player, inventory);
    gameAction.showMenu();

    std::cout << "\nThanks for playing! Final character status:\n";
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