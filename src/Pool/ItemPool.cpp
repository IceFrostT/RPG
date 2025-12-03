#include "ItemPool.h"
#include "Utils.h"
#include "ItemLibrary.h"
#include <memory>

ItemPool::ItemPool() {
    // Don't call initializeDefaultItems here, let derived classes handle it
}

void ItemPool::addItem(const Item& item) {
    items.push_back(item);
}

const std::vector<Item>& ItemPool::getItems() const {
    return items;
}

Item ItemPool::getRandomItem() const {
    if (items.empty()) {
        return Item("Empty Item", ItemType::Other, 0);
    }
    int index = Utils::randInt(0, static_cast<int>(items.size()) - 1);
    return items[index];
}

void ItemPool::initializeDefaultItems() {
    // Base class has no default items
}

WeaponPool::WeaponPool() {
    initializeDefaultItems();  // Call the overridden version
}

void WeaponPool::initializeDefaultItems() {
    items.clear();  // Now accessible because items is protected
    for (const auto &definition : ItemLibrary::weaponDefinitions()) {
        addItem(makeItem(definition));
    }
}

PotionPool::PotionPool() {
    initializeDefaultItems();  // Call the overridden version
}

void PotionPool::initializeDefaultItems() {
    items.clear();  // Now accessible because items is protected
    for (const auto &definition : ItemLibrary::potionDefinitions()) {
        addItem(makeItem(definition));
    }
}

MiscPool::MiscPool() {
    initializeDefaultItems();  // Call the overridden version
}

void MiscPool::initializeDefaultItems() {
    items.clear();  // Now accessible because items is protected
    for (const auto &definition : ItemLibrary::miscDefinitions()) {
        addItem(makeItem(definition));
    }
}

ArmorPool::ArmorPool() {
    initializeDefaultItems();
}

void ArmorPool::initializeDefaultItems() {
    items.clear();
    for (const auto &definition : ItemLibrary::armorDefinitions()) {
        addItem(makeItem(definition));
    }
}
