#include "Shop.h"
#include "../Player/Player.h"
#include "Inventory.h"
#include "Utils.h"
#include <iostream>

void Shop::showItems() const {
    std::cout << "\n=== 商店列表 ===\n";
    for (size_t i = 0; i < items.size(); ++i) {
        std::cout << i + 1 << ". " << items[i].getName()
                  << " | 价格: " << items[i].getPrice() << "\n";
    }
    std::cout << "0. 返回\n";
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
        std::cout << "选择物品以购买 (0 以返回): ";
        std::cin >> choice;

        if (choice == 0) break;
        buyItem(player, inventory, choice);
    } while (true);
}

void Shop::buyItem(Player& player, Inventory& inventory, int choice) {
    if (choice < 1 || choice > static_cast<int>(items.size())) {
        std::cout << "无效选项\n";
        return;
    }

    const Item& item = items[choice - 1];
    if (player.getGold() < item.getPrice()) {
        std::cout << "金币储量不足\n";
        return;
    }

    player.spendGold(item.getPrice());
    inventory.addItem(item);
    std::cout << "成功购买: " << item.getName() << "\n";
}

WeaponShop::WeaponShop(const std::vector<Item>& pool) {
    initItemsFromPool(pool, 5);
}

PotionShop::PotionShop(const std::vector<Item>& pool) {
    initItemsFromPool(pool, 5);
}

ArmorShop::ArmorShop(const std::vector<Item>& pool) {
    initItemsFromPool(pool, 5);
}

MiscShop::MiscShop(const std::vector<Item>& pool) {
    initItemsFromPool(pool, 5);
}
