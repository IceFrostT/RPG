#ifndef RPG_ITEMPOOL_H
#define RPG_ITEMPOOL_H

#include <vector>
#include "Item.h"

class ItemPool {
protected:  // Changed from private to protected
    std::vector<Item> items;

public:
    ItemPool();
    virtual ~ItemPool() = default;  // Added virtual destructor
    void addItem(const Item& item);
    const std::vector<Item>& getItems() const;
    Item getRandomItem() const;
    virtual void initializeDefaultItems();  // Made virtual
};

class WeaponPool : public ItemPool {
public:
    WeaponPool();
    void initializeDefaultItems() override;  // Override the virtual function
};

class PotionPool : public ItemPool {
public:
    PotionPool();
    void initializeDefaultItems() override;  // Override the virtual function
};

class ArmorPool : public ItemPool {
public:
    ArmorPool();
    void initializeDefaultItems() override;
};

class MiscPool : public ItemPool {
public:
    MiscPool();
    void initializeDefaultItems() override;  // Override the virtual function
};

#endif //RPG_ITEMPOOL_H
