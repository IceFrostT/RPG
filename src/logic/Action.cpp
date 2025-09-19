#include "Action.h"
#include "Battle.h"
#include "Utils.h"
#include <iostream>

Action::Action(Player& p, Inventory& inv)
    : player(p), inventory(inv), 
      weaponShop(weaponPool.getItems()),
      potionShop(potionPool.getItems()),
      miscShop(miscPool.getItems()) {}

void Action::showMenu() {
    int choice;
    do {
        std::cout << "\n=== Adventure Menu ===\n";
        std::cout << "1. View Attributes\n";
        std::cout << "2. Rest\n";
        std::cout << "3. Encounter Random Enemy\n";
        std::cout << "4. Challenge Dungeon\n";
        std::cout << "5. Equipment Interface\n";
        std::cout << "6. Skills Interface\n";
        std::cout << "7. Shop\n";
        std::cout << "8. Random Event\n";
        std::cout << "9. Challenge Final Boss\n";
        std::cout << "10. Lottery\n";
        std::cout << "0. Exit Game\n";

        std::cout << "Enter your choice: ";
        std::cin >> choice;

        // Confirm choice
        int confirm;
        std::cout << "You entered: " << choice << ". Press 1 to confirm, other key to re-enter: ";
        std::cin >> confirm;

        if (confirm != 1) {
            std::cout << "Re-entering choice.\n";
            continue;
        }

        switch(choice) {
            case 1: viewAttributes(); break;
            case 2: rest(); break;
            case 3: encounterRandomEnemy(); break;
            case 4: challengeDungeon(); break;
            case 5: manageEquipment(); break;
            case 6: manageSkills(); break;
            case 7: shopInterface(); break;
            case 8: randomEvent(); break;
            case 9: challengeFinalBoss(); break;
            case 10: lottery(); break;
            case 0: std::cout << "Exiting game\n"; break;
            default: std::cout << "Invalid choice, please try again\n";
        }

    } while (choice != 0);
}

void Action::viewAttributes() {
    player.display();
    inventory.showInventory();
}

void Action::rest() {
    int heal = player.getMaxHP() / 2;
    int restoreMP = player.getMaxMP() / 2;
    player.changeHeal(heal);
    std::cout << "After rest, recovered " << heal << " HP and " << restoreMP << " MP\n";
}

void Action::encounterRandomEnemy() {
    Enemy enemy = enemyPool.getRandomNormal();
    std::cout << "You encountered an enemy: ";
    enemy.display();
    battleEnemy(enemy);
}

void Action::challengeDungeon() {
    std::cout << "Entering dungeon!\n";
    for(int i = 0; i < 3; i++) {
        Enemy enemy = enemyPool.getRandomElite();
        std::cout << "Wave " << i + 1 << " enemy appears: ";
        enemy.display();
        battleEnemy(enemy);
        if(player.getHP() <= 0) {
            std::cout << "You died in the dungeon!\n";
            return;
        }
    }
    std::cout << "Successfully completed the dungeon!\n";
    player.addGold(200); // Bonus reward for completing dungeon
}

void Action::manageEquipment() {
    std::cout << "Opening inventory...\n";
    inventory.showInventory();
    
    if (inventory.isEmpty()) {
        std::cout << "No items to use.\n";
        return;
    }
    
    std::cout << "Enter item number to use (0 to cancel): ";
    int choice;
    std::cin >> choice;
    
    if (choice > 0 && choice <= static_cast<int>(inventory.size())) {
        inventory.useItem(choice - 1, player);
        std::cout << "Item used successfully!\n";
    }
}

void Action::manageSkills() {
    std::cout << "Skills Interface\n";
    std::cout << "Available skills:\n";
    std::cout << "1. Meditation (Restore MP)\n";
    std::cout << "2. Focus (Temporary damage boost)\n";
    std::cout << "Choose skill (0 to cancel): ";
    
    int choice;
    std::cin >> choice;
    
    switch(choice) {
        case 1:
            player.changeHeal(0); // This would restore MP if we had that method
            std::cout << "You meditate and feel refreshed.\n";
            break;
        case 2:
            std::cout << "You focus your mind for battle.\n";
            break;
        default:
            std::cout << "No skill used.\n";
            break;
    }
}

void Action::shopInterface() {
    int shopChoice;
    do {
        std::cout << "\n=== Shop Selection ===\n";
        std::cout << "1. Weapon Shop\n";
        std::cout << "2. Potion Shop\n";
        std::cout << "3. Misc Shop\n";
        std::cout << "0. Exit\n";
        std::cout << "Choose shop: ";
        std::cin >> shopChoice;

        Shop* currentShop = nullptr;
        switch(shopChoice) {
            case 1: currentShop = &weaponShop; break;
            case 2: currentShop = &potionShop; break;
            case 3: currentShop = &miscShop; break;
            case 0: return;
            default: std::cout << "Invalid choice\n"; continue;
        }

        currentShop->enterShop(player, inventory);
    } while (shopChoice != 0);
}

void Action::randomEvent() {
    double r = Utils::randDouble(0.0, 1.0);
    if(r < 0.3) {
        int goldFound = Utils::randInt(20, 100);
        std::cout << "Random event: Found " << goldFound << " gold!\n";
        player.addGold(goldFound);
    } else if(r < 0.6) {
        std::cout << "Random event: Found a healing spring! Restored full HP!\n";
        player.changeHeal(player.getMaxHP());
    } else {
        int damage = Utils::randInt(10, 30);
        std::cout << "Random event: Fell into a trap! Lost " << damage << " HP\n";
        player.changeHeal(-damage);
    }
}

void Action::challengeFinalBoss() {
    if (player.getLevel() < 5) {
        std::cout << "You need to be at least level 5 to challenge the final boss!\n";
        return;
    }
    
    Enemy boss = enemyPool.getBoss();
    std::cout << "The final boss appears: ";
    boss.display();
    std::cout << "This is your ultimate challenge! Good luck!\n";
    battleEnemy(boss);
    
    if (boss.getHP() <= 0) {
        std::cout << "Congratulations! You have defeated the final boss and won the game!\n";
    }
}

void Action::lottery() {
    int cost = 50;
    if (player.getGold() < cost) {
        std::cout << "Not enough gold! Lottery costs " << cost << " gold.\n";
        return;
    }
    
    player.spendGold(cost);
    std::cout << "Lottery system! Spinning...\n";
    
    int r = Utils::randInt(1, 100);
    if(r <= 5) {
        std::cout << "JACKPOT! You won a legendary item!\n";
        Item legendaryItem("Legendary Ring", ItemType::Other, 1000, std::make_unique<HealEffect>(100));
        inventory.addItem(legendaryItem);
    } else if(r <= 20) {
        std::cout << "Great! You won a rare item!\n";
        Item rareItem = weaponPool.getRandomItem();
        inventory.addItem(rareItem);
    } else if(r <= 50) {
        int goldWon = Utils::randInt(60, 150);
        std::cout << "You won " << goldWon << " gold!\n";
        player.addGold(goldWon);
    } else {
        std::cout << "Better luck next time! You got a consolation prize.\n";
        Item consolationItem = potionPool.getRandomItem();
        inventory.addItem(consolationItem);
    }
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
    std::cout << "Obtained gold: " << gold << "\n";

    const auto& drops = enemy.getDeathDrop();
    for(const auto& item : drops) {
        inventory.addItem(item);
        std::cout << "Obtained item: " << item.getName() << "\n";
    }
}
