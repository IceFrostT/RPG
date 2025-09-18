//
// Created by lspic on 2025/9/17.
//

// warrior.cpp
#include "Warrior.h"
#include <iostream>
#include "Utils.h"

Warrior::Warrior(const std::string& n) : Player(n, 100) {
    STR += 5; // 战士初始力量更高
    DEX += 2;
    INT += 1;
    calculateDerivedStats();
}

void Warrior::display() const {
    std::cout << "[Warrior] " << name << " | Level: " << level
              << " | HP: " << hp << "/" << maxHP
              << " | STR: " << STR << " DEX: " << DEX << " INT: " << INT
              << " | Damage: " << damage << " | Defense: " << defense
              << " | Gold: " << gold << std::endl;
}

void Warrior::LevelUp() {
    level++;
    STR += 3;  // 战士升级力量增加更多
    DEX += 1;
    INT += 1;
    calculateDerivedStats();
    std::cout << name << " 升级为 Warrior Level " << level << "！\n";
}

void Warrior::attack(Enemy& enemy){
    int critRoll = Utils::randInt(0,100);
    int dmg = damage + STR; // 战士攻击加成力量
    if(critRoll < hitRate){
        dmg += hitDamage;
        std::cout << "暴击！";
    }
    std::cout << name << " 用大剑攻击敌人造成 " << dmg << " 点伤害\n";
    enemy.takeDamage(dmg);
}
