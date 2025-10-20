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
    void addItem(const Item& item);                     // 添加物品
    void removeItem(int index);                         // 移除物品
    void showInventory() const;                         // 展示背包
    void useItem(int index, Player& player);            // 使用物品
    bool isEmpty() const;                               // 是否为空
    int findItemByName(const std::string& name) const;  // 寻找物品
    size_t size() const;
    const Item& getItem(int index) const;               // 获取物品

};

#endif //RPG_INVENTORY_H
