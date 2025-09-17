//
// Created by lspic on 2025/9/10.
//
#include "Player.h"
#include <iostream>
#include "Utils.h"

Player::Player(const std::string &n, int health)
    : name(n), hp(health), maxHP(health), damage(10), exp(0), level(1) {
}

// getters
std::string Player::getName() const { return name; }
int Player::getHP() const { return hp; }
int Player::getMaxHP() const { return maxHP; }
int Player::getDamage() const { return damage; }
int Player::getExp() const { return exp; }
int Player::getLevel() const { return level; }

// 展示
void Player::display() const {
    std::cout << "[玩家] " << name
              << " | 生命: " << hp << "/" << maxHP
              << " | 等级: " << level
              << " | 经验: " << exp
              << " | 攻击力: " << damage
              << std::endl;
}

// 改变
void Player::changeHeal(int heal_amount) {
    hp += heal_amount;
    if (hp > maxHP) hp = maxHP;
    if (hp < 0) hp = 0;
}

void Player::gainExp(int exp_amount) {
    exp += exp_amount;
    int required = Utils::levelUp_amount(level);
    while (exp >= required) {
        exp -= required;
        LevelUp();
        required = Utils::levelUp_amount(level);
    }
}

void Player::LevelUp() {
    level++;
    maxHP += 10;
    hp = maxHP;
    damage += 2;
    std::cout << name << " 升级了！当前等级: " << level << std::endl;
}

// 战斗
void Player::takeDamage(int damage_amount) {
    hp -= damage_amount;
    if (hp < 0) hp = 0;
    std::cout << name << " 受到了 " << damage_amount
              << " 点伤害！剩余生命: " << hp << std::endl;
}

void Player::attack(Enemy& enemy) {
    std::cout << name << " 发动攻击！" << std::endl;
    enemy.takeDamage(damage);
}

