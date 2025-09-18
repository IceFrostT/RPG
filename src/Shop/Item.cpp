//
// Created by lspic on 2025/9/17.
//

// Item.cpp
#include "Item.h"
#include "Player.h"

// HealEffect
HealEffect::HealEffect(int amt) : amount(amt) {}
void HealEffect::apply(Player& player) { player.changeHeal(amount); }
std::unique_ptr<Effect> HealEffect::clone() const { return std::make_unique<HealEffect>(*this); }

// AttackBoostEffect
AttackBoostEffect::AttackBoostEffect(int b) : boost(b) {}
void AttackBoostEffect::apply(Player& player) { /* 可根据逻辑实现临时加成 */ }
std::unique_ptr<Effect> AttackBoostEffect::clone() const { return std::make_unique<AttackBoostEffect>(*this); }

// Item
Item::Item(const std::string& n, ItemType t, int p, std::unique_ptr<Effect> e)
    : name(n), type(t), price(p), effect(std::move(e)) {}

Item::Item(const Item& other)
    : name(other.name), type(other.type), price(other.price),
      effect(other.effect ? other.effect->clone() : nullptr) {}

Item& Item::operator=(const Item& other) {
    if(this != &other){
        name = other.name;
        type = other.type;
        price = other.price;
        effect = other.effect ? other.effect->clone() : nullptr;
    }
    return *this;
}

const std::string& Item::getName() const { return name; }
int Item::getPrice() const { return price; }
ItemType Item::getType() const { return type; }
void Item::use(Player& player){ if(effect) effect->apply(player); }
