//
// Created by lspic on 2025/9/18.
//

// ItemPool.h
#ifndef RPG_ITEMPOOL_H
#define RPG_ITEMPOOL_H

class Item;
#include <vector>

class ItemPool {
private:
    std::vector<Item> weapons;
    std::vector<Item> potions;
    std::vector<Item> others;
public:
    void addWeapon(const Item& item);
    void addPotion(const Item& item);
    void addOther(const Item& item);

    const std::vector<Item>& getWeapons() const;
    const std::vector<Item>& getPotions() const;
    const std::vector<Item>& getOthers() const;
};

#endif //RPG_ITEMPOOL_H

