#include "Mage.h"
#include "../Enemy/Enemy.h"
#include "Utils.h"
#include <iostream>

Mage::Mage(const std::string& n) : Player(n, 80) {
    STR += 2;
    DEX += 2;
    INT += 10; // 法师拥有更高的法力上限与法伤
    calculateDerivedStats();
}

void Mage::display() const {
    std::cout << "[法师] " << name << " | Level: " << level
              << " | HP: " << hp << "/" << maxHP
              << " | MP: " << MP << "/" << maxMP
              << " | STR: " << STR << " DEX: " << DEX << " INT: " << INT
              << " | Magic Damage: " << MPDamage << " | Defense: " << defense
              << " | Gold: " << gold << std::endl;
}

void Mage::levelUp() {
    level++;
    STR += 1;
    DEX += 2;
    INT += 5; // 法师每级提升更多智力
    calculateDerivedStats();
    std::cout << name << " leveled up to Mage Level " << level << "!\n";
}

int Mage::castSpell(Enemy& enemy) {
    const int cost = 4;
    if (!spendMP(cost)) return 0;

    int baseDamage = MPDamage + INT; // 法师更依赖智力与法伤
    int critRoll = Utils::randInt(0, 100);
    int dmg = baseDamage;

    if (critRoll < 25) { // 法术爆裂触发
        dmg = static_cast<int>(dmg * 1.6);
        std::cout << "元素共鸣! ";
    }

    std::cout << name << " 引导奥术冲击，对 " << enemy.getName()
              << " 造成 " << dmg << " 法术伤害 (消耗" << cost << " MP)\n";
    restoreMP(1); // 法术余波小幅回蓝
    std::cout << "奥术回响为 " << name << " 恢复 1 点MP。\n";
    enemy.takeDamage(dmg);
    return dmg;
}