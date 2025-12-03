#include "Relic.h"
#include "Player.h"
#include "Enemy.h"
#include <iostream>
#include <algorithm>

// ========== GoldPowerRelic ==========
void GoldPowerRelic::onAttack(Player& player, Enemy& enemy, int& damage) {
    int bonus = player.getGold() / 50; // 每50金币+1攻击
    damage += bonus;
    if (bonus > 0) {
        std::cout << "[遗物触发] 金币之力: +" << bonus << " 额外伤害\n";
    }
}

// ========== LifestealRelic ==========
void LifestealRelic::onDamageDealt(Player& player, Enemy& enemy, int damage) {
    int heal = damage * 20 / 100;
    if (heal > 0) {
        player.changeHeal(heal);
        std::cout << "[遗物触发] 吸血之力: 回复 " << heal << " HP\n";
    }
}

// ========== IronSkinRelic ==========
void IronSkinRelic::onAcquire(Player& player) {
    player.allocatePoints(0, 0, 25); // 提升防御（假设和敏捷挂钩）
    std::cout << "[遗物获得] 铁甲护身: 防御提升\n";
}

// ========== ManaAmuletRelic ==========
void ManaAmuletRelic::onAcquire(Player& player) {
    player.allocatePoints(0, 10, 0); // INT +10
    std::cout << "[遗物获得] 法力护符: MP上限+10，法术伤害+5\n";
}

// ========== LuckyRingRelic ==========
void LuckyRingRelic::onAcquire(Player& player) {
    player.allocatePoints(0, 0, 20); // 敏捷+20
    std::cout << "[遗物获得] 幸运戒指: 暴击率提升\n";
}

// ========== ExpBookRelic ==========
void ExpBookRelic::onAcquire(Player& player) {
    player.allocatePoints(0, 5, 0); // INT+5
    player.changeExpEfficiency(0.2); // 经验获取效率 +20%
    std::cout << "[遗物获得] 经验之书: 经验获取效率提升\n";
}
