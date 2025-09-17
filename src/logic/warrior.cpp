//
// Created by lspic on 2025/9/17.
//

// warrior.cpp
#include "warrior.h"
#include <iostream>

Warrior::Warrior(const std::string& n, int health)
    : Player(n, health) {
    damage = 15; // 战士初始攻击更高
}

void Warrior::display() const {
    std::cout << "[战士] " << getName()
              << " | 生命: " << getHP() << "/" << getMaxHP()
              << " | 等级: " << getLevel()
              << " | 经验: " << getExp()
              << " | 攻击力: " << getDamage()
              << std::endl;
}

void Warrior::LevelUp() {
    level++;
    maxHP += 20;  // 战士升级增加更多血量
    hp = maxHP;
    damage += 5;  // 战士攻击力提升快
    std::cout << getName() << " 升级了！当前等级: " << level << std::endl;
}

void Warrior::attack(Enemy& enemy) {
    std::cout << getName() << " 使用强力剑攻击！" << std::endl;
    enemy.takeDamage(damage);
}
