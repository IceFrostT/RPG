#ifndef RPG_ITEMLIBRARY_H
#define RPG_ITEMLIBRARY_H

#include <vector>
#include "ItemDefinition.h"

namespace ItemLibrary {
    const std::vector<ItemDefinition>& weaponDefinitions();
    const std::vector<ItemDefinition>& armorDefinitions();
    const std::vector<ItemDefinition>& potionDefinitions();
    const std::vector<ItemDefinition>& miscDefinitions();
    const std::vector<ItemDefinition>& starterKit();
    const ItemDefinition* findDefinitionByName(const std::string &name);
}

#endif //RPG_ITEMLIBRARY_H
