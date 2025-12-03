#ifndef RPG_SHOP_H
#define RPG_SHOP_H

#include <vector>
#include <iostream>
#include "Item.h"

class Inventory;
class Player;

class Shop {
protected:
    std::vector<Item> items;

public:
    Shop() = default;
    virtual ~Shop() = default;

    void showItems() const;
    void initItemsFromPool(const std::vector<Item>& pool, int count);
    void enterShop(Player& player, Inventory& inventory);
    virtual void buyItem(Player& player, Inventory& inventory, int choice);
};

class WeaponShop : public Shop {
public:
    explicit WeaponShop(const std::vector<Item>& pool);
};

class PotionShop : public Shop {
public:
    explicit PotionShop(const std::vector<Item>& pool);
};

class ArmorShop : public Shop {
public:
    explicit ArmorShop(const std::vector<Item>& pool);
};

class MiscShop : public Shop {
public:
    explicit MiscShop(const std::vector<Item>& pool);
};

#endif //RPG_SHOP_H