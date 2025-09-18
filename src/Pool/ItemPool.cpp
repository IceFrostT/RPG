//
// Created by lspic on 2025/9/18.
//

#include "ItemPool.h"

void ItemPool::addWeapon(const Item& item){ weapons.push_back(item); }
void ItemPool::addPotion(const Item& item){ potions.push_back(item); }
void ItemPool::addOther(const Item& item){ others.push_back(item); }

const std::vector<Item>& ItemPool::getWeapons() const { return weapons; }
const std::vector<Item>& ItemPool::getPotions() const { return potions; }
const std::vector<Item>& ItemPool::getOthers() const { return others; }
