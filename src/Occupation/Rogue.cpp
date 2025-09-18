//
// Created by lspic on 2025/9/18.
//

#include "Rogue.h"
#include <iostream>
#include "Utils.h"

Rogue::Rogue(const std::string& n) : Player(n, 80) {
    DEX += 5; // 盗贼初始敏捷高
    STR += 2;
    INT += 1;
    calculateDerivedStats();
}

void Rogue::display() const {
    std::cout << "[Rogue] " << name << " | Level: " << level
              << " | HP: " << hp << "/" << maxHP
              << " | STR: " << STR << " DEX: " << DEX << " INT: " << INT
              << " | Damage: " << damage << " | Defense: " << defense
              << " | Gold: " << gold << std::endl;
}

void Rogue::LevelUp() {
    level++;
    DEX += 3; // 敏捷提升更多
    STR += 1;
    INT += 1;
    calculateDerivedStats();
    std::cout << name << " 升级为 Rogue Level " << level << "！\n";
}

void Rogue::attack(Enemy& enemy){
    int critRoll = Utils::randInt(0,100);
    int dmg = damage + DEX; // 攻击加敏捷
    if(critRoll < hitRate){
        dmg += hitDamage;
        std::cout << "暴击！";
    }
    std::cout << name << " 用匕首快速攻击敌人造成 " << dmg << " 点伤害\n";
    enemy.takeDamage(dmg);
}
