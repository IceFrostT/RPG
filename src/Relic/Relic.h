//
// Created by lspic on 2025/9/25.
//

#ifndef RELIC_H
#define RELIC_H

#include <string>
#include <memory>

class Player;
class Enemy;

class Relic {
protected:
    std::string name;
    std::string description;

public:
    Relic(const std::string& name, const std::string& description)
        : name(name), description(description) {}

    virtual ~Relic() = default;
    // 玩家身上每个遗物都是独立的副本
    virtual std::unique_ptr<Relic> clone() const = 0;

    std::string getName() const { return name; }
    std::string getDescription() const { return description; }

    // ====== 钩子方法 ======
    virtual void onAcquire(Player& player) {}                               // 获得增强
    virtual void onAttack(Player& player, Enemy& enemy, int& damage) {}     // 攻击相关
    virtual void onDamageDealt(Player& player, Enemy& enemy, int damage) {} // 伤害相关
    virtual void onTakeDamage(Player& player, int& damage) {}               // 受伤相关
    virtual void onTurnStart(Player& player) {}                             // 回合开始buff
    virtual void onTurnEnd(Player& player) {}                               // 回合结束buff
    virtual void onLevelUp(Player& player) {}                               // 等级相关
};

// ========== 具体遗物类 ==========

// 金币之力：金币越多攻击越高（被动）
class GoldPowerRelic : public Relic {
public:
    GoldPowerRelic() : Relic("金币之力", "每50金币 +1 攻击") {}
    void onAttack(Player& player, Enemy& enemy, int& damage) override;
    std::unique_ptr<Relic> clone() const override {
        return std::make_unique<GoldPowerRelic>(*this);
    }
};

// 吸血之力：攻击时吸血
class LifestealRelic : public Relic {
public:
    LifestealRelic() : Relic("吸血之力", "造成伤害时回复20%生命值") {}
    void onDamageDealt(Player& player, Enemy& enemy, int damage) override;
    std::unique_ptr<Relic> clone() const override {
        return std::make_unique<LifestealRelic>(*this);
    }
};

// 铁甲护身：获得时提升防御
class IronSkinRelic : public Relic {
public:
    IronSkinRelic() : Relic("铁甲护身", "获得时提升防御") {}
    void onAcquire(Player& player) override;
    std::unique_ptr<Relic> clone() const override {
        return std::make_unique<IronSkinRelic>(*this);
    }
};

// 法力护符：提升智力
class ManaAmuletRelic : public Relic {
public:
    ManaAmuletRelic() : Relic("法力护符", "提升智力 +10") {}
    void onAcquire(Player& player) override;
    std::unique_ptr<Relic> clone() const override {
        return std::make_unique<ManaAmuletRelic>(*this);
    }
};

// 幸运戒指：提升敏捷
class LuckyRingRelic : public Relic {
public:
    LuckyRingRelic() : Relic("幸运戒指", "提升敏捷 +20") {}
    void onAcquire(Player& player) override;
    std::unique_ptr<Relic> clone() const override {
        return std::make_unique<LuckyRingRelic>(*this);
    }
};

// 经验之书：提升经验效率
class ExpBookRelic : public Relic {
public:
    ExpBookRelic() : Relic("经验之书", "提升经验获取效率") {}
    void onAcquire(Player& player) override;
    std::unique_ptr<Relic> clone() const override {
        return std::make_unique<ExpBookRelic>(*this);
    }
};

#endif // RELIC_H
