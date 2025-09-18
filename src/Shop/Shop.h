#ifndef RPG_SHOP_H
#define RPG_SHOP_H

#include <vector>
#include <iostream>

class Item;

class Inventory;

class Player;

class Shop {
protected:
    std::vector<Item> items;  // 商店当前出售的物品

public:
    Shop() = default;
    virtual ~Shop() = default;

    // 展示物品
    void showItems() const;

    // 从物品池初始化商店物品
    void initItemsFromPool(const std::vector<Item>& pool, int count);

    // 购买流程
    void enterShop(Player& player, Inventory& inventory);

    // 单次购买
    virtual void buyItem(Player& player, Inventory& inventory, int choice);
};

// 各类型商店继承
class Army : public Shop {
public:
    Army(const std::vector<Item>& pool); // 武器商店
};

class Poison : public Shop {
public:
    Poison(const std::vector<Item>& pool); // 药剂商店
};

class Other : public Shop {
public:
    Other(const std::vector<Item>& pool); // 杂货商店
};

#endif //RPG_SHOP_H
