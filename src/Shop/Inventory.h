//
// Created by lspic on 2025/9/18.
//

#ifndef RPG_INVENTORY_H
#define RPG_INVENTORY_H

#include <vector>
#include <string>

class Item;

class Player;

class Inventory {
private:
    std::vector<Item> items;
public:
    Inventory();
    void addItem(const Item& item);
    void removeItem(int index);
    void showInventory() const;
    void useItem(int index, Player& player);
    bool isEmpty() const;
    int findItemByName(const std::string& name) const;
};

#endif
