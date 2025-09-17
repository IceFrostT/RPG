//
// Created by lspic on 2025/9/10.
//

// enemy.cpp
#include "Enemy.h"
#include <iostream>

Enemy::Enemy(std::string n, int h, int d, int def)
    : name(n), hp(h), damage(d), defense(def) {}


int Enemy::getHP() const { return hp; }
int Enemy::getDamage() const { return damage; }
int Enemy::getDefense() const { return defense; }

void Enemy::display() {
    std::cout << "[敌人] " << name
              << " | 生命: " << hp
              << " | 攻击力: " << damage
              << " | 防御力: " << defense
              << std::endl;
}

void Enemy::takeDamage(int damage_amount) {
    int actualDamage = damage_amount - defense;
    if (actualDamage < 0) actualDamage = 0;
    hp -= actualDamage;
    if (hp < 0) hp = 0;
    std::cout << name << " 受到了 " << actualDamage
              << " 点伤害！剩余生命: " << hp << std::endl;
}
