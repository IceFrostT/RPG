#include "Inventory.h"
#include "../Player/Player.h"
#include <iostream>

void Inventory::addItem(const Item& item) {
    items.push_back(item);
}

void Inventory::removeItem(int index) {
    if (index >= 0 && index < static_cast<int>(items.size())) {
        items.erase(items.begin() + index);
    }
}

bool Inventory::isEmpty() const {
    return items.empty();
}

void Inventory::showInventory() const {
    std::cout << "=== Inventory ===\n";
    if (items.empty()) {
        std::cout << "No items in inventory.\n";
        return;
    }
    for (size_t i = 0; i < items.size(); ++i) {
        std::cout << i + 1 << ". " << items[i].getName()
                  << " | Price: " << items[i].getPrice() << "\n";
    }
}

void Inventory::useItem(int index, Player& player) {
    if (index < 0 || index >= static_cast<int>(items.size())) return;
    items[index].use(player);
    items.erase(items.begin() + index);
}

int Inventory::findItemByName(const std::string& name) const {
    for (size_t i = 0; i < items.size(); ++i) {
        if (items[i].getName() == name) return static_cast<int>(i);
    }
    return -1;
}

size_t Inventory::size() const {
    return items.size();
}

const Item& Inventory::getItem(int index) const {
    return items[index];
}