//
// Created by lspic on 2025/9/18.
//

#include "Mage.h"
#include <iostream>

Mage::Mage(const std::string& n) : Player(n, 70) {
    INT += 5;
    DEX += 1;
    STR += 1;
    calculateDerivedStats();
}

void Mage::display() const {
    std::cout << "[Mage] " << name << " | Level: " << level
              << " | HP: " << hp << "/" << maxHP
              << " | STR: " << STR << " DEX: " << DEX << " INT: " << INT
              << " | Damage: " << damage << " | MP: " << MP
              << " | MPDamage: " << MPDamage
              << " | Gold: " << gold << std::endl;
}

void Mage::LevelUp() {
    level++;
    INT += 3; // 法师升级智力提升更多
    DEX += 1;
    STR += 1;
    calculateDerivedStats();
    std::cout << name << " 升级为 Mage Level " << level << "！\n";
}

void Mage::attack(Enemy& enemy){
    int dmg = damage; // 法师普通攻击弱
    std::cout << name << " 用法杖攻击敌人造成 " << dmg << " 点伤害\n";
    enemy.takeDamage(dmg);
}

int Mage::castSpell(Enemy& enemy){
    if(MP <= 0){
        std::cout << "MP不足，无法释放法术！\n";
        return 0;
    }
    int dmg = MPDamage + INT; // 法术伤害受智力加成
    MP--;
    std::cout << name << " 释放强力法术造成 " << dmg << " 点伤害\n";
    enemy.takeDamage(dmg);
    return dmg;
}
