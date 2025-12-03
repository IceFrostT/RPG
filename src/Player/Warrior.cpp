#include "Warrior.h"
#include "../Enemy/Enemy.h"
#include "Utils.h"
#include <iostream>

Warrior::Warrior(const std::string& n) : Player(n, 120) {
    STR += 8;
    DEX -= 2;
    INT -= 6;
    calculateDerivedStats();
    changeDefense(3); // 初始更耐打
}

void Warrior::display() const {
    std::cout << "[战士] " << name << " | 等级: " << level
              << " | 血量: " << hp << "/" << maxHP
              << " | MP: " << MP << "/" << maxMP
              << " | 力量: " << STR << " 敏捷: " << DEX << " 智力: " << INT
              << " | 伤害: " << damage << " | 防御: " << defense
              << " | 金币: " << gold << std::endl;
}

void Warrior::levelUp() {
    level++;
    STR += 9;
    DEX += 3;
    INT += 2;
    calculateDerivedStats();
    std::cout << name << " 战士等级提升到 " << level << "级!\n";
}

void Warrior::attack(Enemy& enemy) {
    int critRoll = Utils::randInt(0, 100);
    int dmg = damage;
    for (auto& relic : relics) {
        relic->onAttack(*this, enemy, dmg);
    }
    if (critRoll < hitRate) {
        dmg += hitDamage;
        std::cout << "暴击! ";
    }
    std::cout << name << " 造成 " << dmg << " 伤害\n";
    enemy.takeDamage(dmg);
    // 遗物效果：吸血等
    for (auto& relic : relics) {
        relic->onDamageDealt(*this, enemy, dmg);
    }
}

int Warrior::castSpell(Enemy& enemy) {
    const int cost = 3;
    if (!spendMP(cost)) return 0;

    int dmg = damage + STR / 2;
    int armorGain = 5;
    changeDefense(armorGain);
    std::cout << name << " 释放斗气震击，对 " << enemy.getName()
              << " 造成 " << dmg << " 伤害，并获得 " << armorGain
              << " 点额外护甲 (消耗" << cost << " MP)\n";
    enemy.takeDamage(dmg);
    return dmg;
}