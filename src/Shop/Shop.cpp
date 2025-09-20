#include "Shop.h"
#include "../Player/Player.h"
#include "Inventory.h"
#include "Utils.h"
#include <iostream>

void Shop::showItems() const {
    std::cout << "\n=== Shop Items ===\n";
    for (size_t i = 0; i < items.size(); ++i) {
        std::cout << i + 1 << ". " << items[i].getName()
                  << " | Price: " << items[i].getPrice() << "\n";
    }
    std::cout << "0. Return\n";
}

void Shop::initItemsFromPool(const std::vector<Item>& pool, int count) {
    items.clear();
    int n = static_cast<int>(pool.size());
    if (n == 0) return;
    for (int i = 0; i < count; ++i) {
        int randomIndex = Utils::randInt(0, n - 1);
        items.push_back(pool[randomIndex]);
    }
}

void Shop::enterShop(Player& player, Inventory& inventory) {
    int choice;
    do {
        showItems();
        std::cout << "Choose item number to buy (0 to return): ";
        std::cin >> choice;

        if (choice == 0) break;
        buyItem(player, inventory, choice);
    } while (true);
}

void Shop::buyItem(Player& player, Inventory& inventory, int choice) {
    if (choice < 1 || choice > static_cast<int>(items.size())) {
        std::cout << "Invalid choice\n";
        return;
    }

    const Item& item = items[choice - 1];
    if (player.getGold() < item.getPrice()) {
        std::cout << "Not enough gold to buy this item\n";
        return;
    }

    player.spendGold(item.getPrice());
    inventory.addItem(item);
    std::cout << "Successfully purchased: " << item.getName() << "\n";
}

WeaponShop::WeaponShop(const std::vector<Item>& pool) {
    initItemsFromPool(pool, 5);
}

PotionShop::PotionShop(const std::vector<Item>& pool) {
    initItemsFromPool(pool, 5);
}

MiscShop::MiscShop(const std::vector<Item>& pool) {
    initItemsFromPool(pool, 5);
}
