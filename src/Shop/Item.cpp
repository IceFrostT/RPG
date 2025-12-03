#include "Item.h"
#include "../Player/Player.h"

// HealEffect
HealEffect::HealEffect(int amt) : amount(amt) {}

void HealEffect::apply(Player& player) {
    player.changeHeal(amount);
}

std::unique_ptr<Effect> HealEffect::clone() const {
    return std::make_unique<HealEffect>(*this);
}

// AttackBoostEffect
AttackBoostEffect::AttackBoostEffect(int b) : boost(b) {}

void AttackBoostEffect::apply(Player& player) {
    player.changeDamage(boost);
}

std::unique_ptr<Effect> AttackBoostEffect::clone() const {
    return std::make_unique<AttackBoostEffect>(*this);
}

// StatBoostEffect
StatBoostEffect::StatBoostEffect(int s_amount,int i_amount,int d_amount)
    : STR_amount(s_amount), INT_amount(i_amount), DEX_amount(d_amount) {}

void StatBoostEffect::apply(Player& player) {
    player.allocatePoints(STR_amount,INT_amount, DEX_amount);
}

std::unique_ptr<Effect> StatBoostEffect::clone() const {
    return std::make_unique<StatBoostEffect>(*this);
}

// DefenseBoostEffect
DefenseBoostEffect::DefenseBoostEffect(int def_amount) : defense_amount(def_amount) {}

void DefenseBoostEffect::apply(Player &player) {
    player.changeDefense(defense_amount);
}

std::unique_ptr<Effect> DefenseBoostEffect::clone() const {
    return std::make_unique<DefenseBoostEffect>(*this);
}

// ManaRestoreEffect
ManaRestoreEffect::ManaRestoreEffect(int amt) : amount(amt) {}

void ManaRestoreEffect::apply(Player &player) {
    player.restoreMP(amount);
}

std::unique_ptr<Effect> ManaRestoreEffect::clone() const {
    return std::make_unique<ManaRestoreEffect>(*this);
}


// Item
Item::Item(const std::string& n, ItemType t, int p, std::unique_ptr<Effect> e, bool exchange)
    : name(n), type(t), price(p), effect(std::move(e)), canExchangeRelic(exchange) {}

Item::Item(const std::string& n, ItemType t, int p, const EffectData &effectData, bool exchange)
    : name(n), type(t), price(p), canExchangeRelic(exchange) {
    switch (effectData.kind) {
        case EffectKind::Heal:
            effect = std::make_unique<HealEffect>(effectData.value1);
            break;
        case EffectKind::AttackBoost:
            effect = std::make_unique<AttackBoostEffect>(effectData.value1);
            break;
        case EffectKind::StatBoost:
            effect = std::make_unique<StatBoostEffect>(effectData.value1, effectData.value2, effectData.value3);
            break;
        case EffectKind::DefenseBoost:
            effect = std::make_unique<DefenseBoostEffect>(effectData.value1);
            break;
        case EffectKind::ManaRestore:
            effect = std::make_unique<ManaRestoreEffect>(effectData.value1);
            break;
        case EffectKind::None:
        default:
            effect = nullptr;
            break;
    }
}

Item::Item(const Item& other)
    : name(other.name), type(other.type), price(other.price),
      effect(other.effect ? other.effect->clone() : nullptr),
      canExchangeRelic(other.canExchangeRelic)
{}

Item& Item::operator=(const Item& other) {
    if (this != &other) {
        name = other.name;
        type = other.type;
        price = other.price;
        effect = other.effect ? other.effect->clone() : nullptr;
        canExchangeRelic = other.canExchangeRelic;
    }
    return *this;
}

const std::string& Item::getName() const { return name; }
int Item::getPrice() const { return price; }
ItemType Item::getType() const { return type; }
bool Item::canExchange() const { return canExchangeRelic; }

void Item::use(Player& player) {
    if (effect) {
        effect->apply(player);
    }
}