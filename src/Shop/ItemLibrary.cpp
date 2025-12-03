#include "ItemLibrary.h"

namespace {
    const std::vector<ItemDefinition> kWeaponDefinitions = {
        {"铁剑", ItemType::Weapon, 100, {EffectKind::AttackBoost, 5}},
        {"大剑", ItemType::Weapon, 200, {EffectKind::AttackBoost, 10}},
        {"魔法剑", ItemType::Weapon, 150, {EffectKind::AttackBoost, 7}},
        {"大斧", ItemType::Weapon, 180, {EffectKind::AttackBoost, 12}},
        {"小斧", ItemType::Weapon, 120, {EffectKind::AttackBoost, 6}},
        {"猎人短弓", ItemType::Weapon, 160, {EffectKind::StatBoost, 0, 0, 6}},
        {"刺客匕首", ItemType::Weapon, 140, {EffectKind::StatBoost, 0, 0, 8}},
        {"符文法杖", ItemType::Weapon, 220, {EffectKind::StatBoost, 0, 10, 0}},
        {"雷霆战槌", ItemType::Weapon, 260, {EffectKind::AttackBoost, 18}},
    };

    const std::vector<ItemDefinition> kArmorDefinitions = {
        {"骑士胸甲", ItemType::Armor, 160, {EffectKind::DefenseBoost, 6}},
        {"秘银护臂", ItemType::Armor, 120, {EffectKind::StatBoost, 3, 0, 3}},
        {"暗影斗篷", ItemType::Armor, 180, {EffectKind::StatBoost, 0, 0, 10}},
        {"元素护符", ItemType::Armor, 210, {EffectKind::StatBoost, 0, 12, 0}},
        {"守护者盾牌", ItemType::Armor, 190, {EffectKind::DefenseBoost, 10}},
    };

    const std::vector<ItemDefinition> kPotionDefinitions = {
        {"治疗药水", ItemType::Potion, 50, {EffectKind::Heal, 30}},
        {"强效治疗药水", ItemType::Potion, 100, {EffectKind::Heal, 60}},
        {"超级治疗药水", ItemType::Potion, 150, {EffectKind::Heal, 100}},
        {"小药水", ItemType::Potion, 40, {EffectKind::Heal, 20}},
        {"中等药水", ItemType::Potion, 45, {EffectKind::Heal, 25}},
        {"法力药水", ItemType::Potion, 60, {EffectKind::ManaRestore, 30}},
        {"浓缩魔力药水", ItemType::Potion, 110, {EffectKind::ManaRestore, 60}},
    };

    const std::vector<ItemDefinition> kMiscDefinitions = {
        {"幸运硬币", ItemType::Other, 25, {EffectKind::None}},
        {"上古卷轴", ItemType::Material, 75, {EffectKind::None}, true},
        {"Gem Stone", ItemType::Material, 120, {EffectKind::None}},
        {"Magic Crystal", ItemType::Material, 200, {EffectKind::None}},
        {"Rope", ItemType::Other, 15, {EffectKind::None}},
        {"冒险者手册", ItemType::Other, 90, {EffectKind::StatBoost, 5, 5, 5}},
        {"防护符咒", ItemType::Other, 80, {EffectKind::DefenseBoost, 4}},
    };

    const std::vector<ItemDefinition> kStarterKit = {
        {"治疗药水", ItemType::Potion, 25, {EffectKind::Heal, 20}},
        {"智慧之刃", ItemType::Weapon, 75, {EffectKind::AttackBoost, 5}},
        {"三相之力", ItemType::Weapon, 0, {EffectKind::StatBoost, 10, 5, 5}},
        {"法力药水", ItemType::Potion, 0, {EffectKind::ManaRestore, 20}},
    };

    const std::vector<const std::vector<ItemDefinition>*> kAllDefinitions = {
        &kWeaponDefinitions,
        &kArmorDefinitions,
        &kPotionDefinitions,
        &kMiscDefinitions,
        &kStarterKit
    };
}

const std::vector<ItemDefinition>& ItemLibrary::weaponDefinitions() { return kWeaponDefinitions; }
const std::vector<ItemDefinition>& ItemLibrary::armorDefinitions() { return kArmorDefinitions; }
const std::vector<ItemDefinition>& ItemLibrary::potionDefinitions() { return kPotionDefinitions; }
const std::vector<ItemDefinition>& ItemLibrary::miscDefinitions() { return kMiscDefinitions; }
const std::vector<ItemDefinition>& ItemLibrary::starterKit() { return kStarterKit; }

const ItemDefinition* ItemLibrary::findDefinitionByName(const std::string &name) {
    for (const auto *set : kAllDefinitions) {
        for (const auto &def : *set) {
            if (def.name == name) {
                return &def;
            }
        }
    }
    return nullptr;
}
