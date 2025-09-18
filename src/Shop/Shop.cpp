#include "Shop.h"
#include "Item.h"
#include "Player.h"
#include "ItemPool.h"
#include "Inventory.h"
#include <cstdlib>

void Shop::showItems() const {
    std::cout << "\n=== 商店物品 ===\n";
    for (size_t i = 0; i < items.size(); ++i) {
        std::cout << i + 1 << ". " << items[i].getName()
                  << " | 价格: " << items[i].getPrice() << "\n";
    }
    std::cout << "0. 返回\n";
}

void Shop::initItemsFromPool(const std::vector<Item>& pool, int count) {
    items.clear();
    int n = pool.size();
    if (n == 0) return;
    for (int i = 0; i < count; ++i) {
        items.push_back(pool[rand() % n]);
    }
}

void Shop::enterShop(Player& player, Inventory& inventory) {
    int choice;
    do {
        showItems();
        std::cout << "选择购买编号，0返回: ";
        std::cin >> choice;

        if (choice == 0) break;
        buyItem(player, inventory, choice);
    } while (true);
}

void Shop::buyItem(Player& player, Inventory& inventory, int choice) {
    if (choice < 1 || choice > static_cast<int>(items.size())) {
        std::cout << "无效选择\n";
        return;
    }

    Item& item = items[choice - 1];
    if (player.getGold() < item.getPrice()) {
        std::cout << "金币不足，无法购买\n";
        return;
    }

    player.spendGold(item.getPrice());
    inventory.addItem(item);
    std::cout << "购买成功: " << item.getName() << "\n";
}

// ---------------- 具体商店 ----------------
Army::Army(const std::vector<Item>& pool) {
    initItemsFromPool(pool, 5); // 默认生成5件武器
}

Poison::Poison(const std::vector<Item>& pool) {
    initItemsFromPool(pool, 5); // 默认生成5件药水
}

Other::Other(const std::vector<Item>& pool) {
    initItemsFromPool(pool, 5); // 默认生成5件杂货
}
