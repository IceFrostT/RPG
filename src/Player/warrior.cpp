#include "Warrior.h"
#include "../Enemy/Enemy.h"
#include "Utils.h"
#include <iostream>

Warrior::Warrior(const std::string& n) : Player(n, 100) {
    STR += 7;
    DEX -= 4;
    INT -= 8;
    calculateDerivedStats();
}

void Warrior::display() const {
    std::cout << "[战士] " << name << " | 等级: " << level
              << " | 血量: " << hp << "/" << maxHP
              << " | 力量: " << STR << " 敏捷: " << DEX << " 智力: " << INT
              << " | 伤害: " << damage << " | 防御: " << defense
              << " | 金币: " << gold << std::endl;
}

void Warrior::levelUp() {
    level++;
    STR += 8;
    DEX += 4;
    INT += 3;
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