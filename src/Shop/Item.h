//
// Created by lspic on 2025/9/17.
//

#ifndef RPG_ITEM_H
#define RPG_ITEM_H

#include <string>
#include <memory>
#include <iostream>

class Player;

enum class ItemType { Weapon, Armor, Potion, Material, Other };

class Effect {
public:
    virtual void apply(Player& player) = 0;
    virtual std::unique_ptr<Effect> clone() const = 0;
    virtual ~Effect() = default;
};

class HealEffect : public Effect {
    int amount;
public:
    HealEffect(int amt);
    void apply(Player& player) override;
    std::unique_ptr<Effect> clone() const override;
};

class AttackBoostEffect : public Effect {
    int boost;
public:
    AttackBoostEffect(int b);
    void apply(Player& player) override;
    std::unique_ptr<Effect> clone() const override;
};

class Item {
private:
    std::string name;
    ItemType type;
    int price;
    std::unique_ptr<Effect> effect;
public:
    Item(const std::string& n, ItemType t, int p, std::unique_ptr<Effect> e);

    Item(const Item& other);
    Item& operator=(const Item& other);

    const std::string& getName() const;
    int getPrice() const;
    ItemType getType() const;
    void use(Player& player);
};

#endif //RPG_ITEM_H
