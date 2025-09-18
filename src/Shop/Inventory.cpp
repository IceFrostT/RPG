//
// Created by lspic on 2025/9/18.
//

// Inventory.cpp
#include "Inventory.h"
#include "../logic/Player.h"
#include <iostream>
#include "Inventory.h"
#include "Item.h"

Inventory::Inventory() = default;
void Inventory::addItem(const Item& item) { items.push_back(item); }
void Inventory::removeItem(int index) { if(index>=0 && index<items.size()) items.erase(items.begin()+index);}
bool Inventory::isEmpty() const { return items.empty(); }

void Inventory::showInventory() const {
    std::cout << "=== 背包物品 ===\n";
    for(size_t i=0;i<items.size();++i)
        std::cout << i+1 << ". " << items[i].getName() << " 价格: " << items[i].getPrice() << "\n";
}

void Inventory::useItem(int index, Player& player) {
    if(index<0 || index>=items.size()) return;
    items[index].use(player);
    items.erase(items.begin()+index);
}

int Inventory::findItemByName(const std::string& name) const {
    for(size_t i=0;i<items.size();++i) if(items[i].getName()==name) return i;
    return -1;
}

