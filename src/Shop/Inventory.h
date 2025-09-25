#ifndef RPG_INVENTORY_H
#define RPG_INVENTORY_H

#include <vector>
#include <string>
#include "Item.h"

class Player;

class Inventory {
private:
    std::vector<Item> items;

public:
    Inventory() = default;
    void addItem(const Item& item);
    void removeItem(int index);
    void showInventory() const;
    void useItem(int index, Player& player);
    bool isEmpty() const;
    int findItemByName(const std::string& name) const;
    size_t size() const;
    const Item& getItem(int index) const;

};

#endif //RPG_INVENTORY_H
