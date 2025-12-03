#ifndef RPG_ITEM_H
#define RPG_ITEM_H

#include <string>
#include <memory>
#include <functional>

class Player;

enum class ItemType { Weapon, Armor, Potion, Material, Other };

enum class EffectKind { None, Heal, AttackBoost, StatBoost, DefenseBoost, ManaRestore };

struct EffectData {
    EffectKind kind{EffectKind::None};
    int value1{0};
    int value2{0};
    int value3{0};
};

class Effect {
public:
    virtual void apply(Player &player) = 0;

    virtual std::unique_ptr<Effect> clone() const = 0;

    virtual ~Effect() = default;
};

class Item {
private:
    std::string name;
    ItemType type;
    int price;
    std::unique_ptr<Effect> effect;
    bool canExchangeRelic;

public:
    Item(const std::string &n, ItemType t, int p, std::unique_ptr<Effect> e = nullptr, bool exchange = false);

    Item(const std::string &n, ItemType t, int p, const EffectData &effectData, bool exchange = false);

    Item(const Item &other);

    Item &operator=(const Item &other);

    Item(Item &&other) noexcept = default;

    Item &operator=(Item &&other) noexcept = default;


    const std::string &getName() const;

    int getPrice() const;

    ItemType getType() const;

    bool canExchange() const;

    void use(Player &player);
};

class HealEffect : public Effect {
    int amount;

public:
    explicit HealEffect(int amt);

    void apply(Player &player) override;

    std::unique_ptr<Effect> clone() const override;
};

class AttackBoostEffect : public Effect {
    int boost;

public:
    explicit AttackBoostEffect(int b);

    void apply(Player &player) override;

    std::unique_ptr<Effect> clone() const override;
};

class StatBoostEffect : public Effect {
    int STR_amount;
    int INT_amount;
    int DEX_amount;

public:
    explicit StatBoostEffect(int i_amount, int d_amount, int s_amount);

    void apply(Player &player) override;

    std::unique_ptr<Effect> clone() const override;
};

class DefenseBoostEffect : public Effect {
    int defense_amount;

public:
    explicit DefenseBoostEffect(int def_amount);

    void apply(Player &player) override;

    std::unique_ptr<Effect> clone() const override;
};

class ManaRestoreEffect : public Effect {
    int amount;

public:
    explicit ManaRestoreEffect(int amt);

    void apply(Player &player) override;

    std::unique_ptr<Effect> clone() const override;
};

#endif //RPG_ITEM_H
