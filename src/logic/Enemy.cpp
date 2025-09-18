//
// Created by lspic on 2025/9/10.
//

#include "Enemy.h"
#include <iostream>

Enemy::Enemy() : name("Goblin"), hp(50), damage(5), defense(2), goldDrop(10) {}

Enemy::Enemy(std::string n,int h,int d,int def,int gold,const std::vector<Item*>& drops)
    : name(n), hp(h), damage(d), defense(def), goldDrop(gold), deathDrop(drops) {}

int Enemy::getHP() const { return hp; }
int Enemy::getDamage() const { return damage; }
int Enemy::getDefense() const { return defense; }
int Enemy::getGoldDrop() const { return goldDrop; }
const std::vector<Item*>& Enemy::getDeathDrop() const { return deathDrop; }

void Enemy::display() const {
    std::cout << "[敌人] " << name << " | HP: " << hp
              << " | Damage: " << damage
              << " | Defense: " << defense
              << std::endl;
}

void Enemy::takeDamage(int damage_amount) {
    int actual = damage_amount - defense;
    if(actual<0) actual=0;
    hp -= actual;
    if(hp<0) hp=0;
    std::cout << name << " 受到 " << actual << " 点伤害，剩余HP: " << hp << "\n";
}

bool Enemy::isDead() const { return hp <=0; }
