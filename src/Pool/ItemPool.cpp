#include "ItemPool.h"
#include "Utils.h"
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
    addItem(Item("Iron Sword", ItemType::Weapon, 100, std::make_unique<AttackBoostEffect>(5)));
    addItem(Item("Steel Sword", ItemType::Weapon, 200, std::make_unique<AttackBoostEffect>(10)));
    addItem(Item("Magic Staff", ItemType::Weapon, 150, std::make_unique<AttackBoostEffect>(7)));
    addItem(Item("Battle Axe", ItemType::Weapon, 180, std::make_unique<AttackBoostEffect>(12)));
    addItem(Item("Enchanted Dagger", ItemType::Weapon, 120, std::make_unique<AttackBoostEffect>(6)));
}

PotionPool::PotionPool() {
    initializeDefaultItems();  // Call the overridden version
}

void PotionPool::initializeDefaultItems() {
    items.clear();  // Now accessible because items is protected
    addItem(Item("Health Potion", ItemType::Potion, 50, std::make_unique<HealEffect>(30)));
    addItem(Item("Greater Health Potion", ItemType::Potion, 100, std::make_unique<HealEffect>(60)));
    addItem(Item("Super Health Potion", ItemType::Potion, 150, std::make_unique<HealEffect>(100)));
    addItem(Item("Mana Potion", ItemType::Potion, 40, std::make_unique<HealEffect>(20)));
    addItem(Item("Stamina Potion", ItemType::Potion, 35, std::make_unique<HealEffect>(25)));
}

MiscPool::MiscPool() {
    initializeDefaultItems();  // Call the overridden version
}

void MiscPool::initializeDefaultItems() {
    items.clear();  // Now accessible because items is protected
    addItem(Item("Lucky Coin", ItemType::Other, 25));
    addItem(Item("Ancient Scroll", ItemType::Material, 75));
    addItem(Item("Gem Stone", ItemType::Material, 120));
    addItem(Item("Magic Crystal", ItemType::Material, 200));
    addItem(Item("Rope", ItemType::Other, 15));
}
