#include "Assassin.h"
#include "../Enemy/Enemy.h"
#include "Utils.h"
#include <iostream>

Assassin::Assassin(const std::string& n) : Player(n, 90) {
    STR += 4;
    DEX += 9;
    INT += 3;
    calculateDerivedStats();
}

void Assassin::display() const {
    std::cout << "[刺客] " << name << " | 等级: " << level
              << " | 血量: " << hp << "/" << maxHP
              << " | MP: " << MP << "/" << maxMP
              << " | 力量: " << STR << " 敏捷: " << DEX << " 智力: " << INT
              << " | 攻击: " << damage << " | 法伤: " << MPDamage
              << " | 防御: " << defense << " | 暴击率: " << hitRate << "%"
              << std::endl;
}

void Assassin::levelUp() {
    level++;
    STR += 4;
    DEX += 7;
    INT += 3;
    calculateDerivedStats();
    std::cout << name << " 的刺客等级提升至 " << level << "！\n";
}

int Assassin::castSpell(Enemy& enemy) {
    const int cost = 3;
    if (!spendMP(cost)) return 0;

    int dmg = MPDamage + DEX / 2;
    int critRoll = Utils::randInt(0, 100);
    if (critRoll < hitRate + 10) {
        dmg += hitDamage + DEX / 3;
        std::cout << "致命背刺! ";
    }

    std::cout << name << " 施放影袭，对 " << enemy.getName()
              << " 造成 " << dmg << " 伤害，并进入潜行姿态 (消耗" << cost << " MP)\n";
    changeDefense(2); // 潜行提高生存
    enemy.takeDamage(dmg);
    return dmg;
}
