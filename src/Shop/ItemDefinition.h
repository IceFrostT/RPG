#ifndef RPG_ITEMDEFINITION_H
#define RPG_ITEMDEFINITION_H

#include <string>
#include "Item.h"

struct ItemDefinition {
    std::string name;
    ItemType type;
    int price;
    EffectData effectData{};
    bool canExchangeRelic{false};
};

inline Item makeItem(const ItemDefinition &definition) {
    return Item(definition.name, definition.type, definition.price, definition.effectData, definition.canExchangeRelic);
}

#endif //RPG_ITEMDEFINITION_H
