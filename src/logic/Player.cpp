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
int Player::getMP() const { return MP; }
int Player::getLevel() const { return level; }

int Player::getSTR() const { return STR; }
int Player::getINT() const { return INT; }
int Player::getDEX() const { return DEX; }

int Player::getexpEff() const { return expEff; }
int Player::getdefense() const { return defense; }
int Player::gethitRate() const { return hitRate; }
int Player::gethitDamage() const { return hitDamage; }
int Player::getMPDamage() const { return MPDamage; }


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
    exp = exp + exp_amount * (1 + expEff);      // 此处有经验获取效率
    int required = Utils::levelUp_amount(level);
    while (exp >= required) {
        exp -= required;
        LevelUp();
        required = Utils::levelUp_amount(level);
    }
}

void Player::LevelUp() {
    level++;
    std::cout << name << " 升级到 " << level << " 级！\n";
    int points = 5; // 升级可分配点数
    std::cout << "你获得了 " << points << " 点属性点，可分配到 STR/INT/DEX。\n";
    // 默认简单分配，实际可用输入/菜单选择
    allocatePoints(points / 3, points / 3, points / 3);
    calculateDerivedStats();
}

void Player::allocatePoints(int strPoints, int intPoints, int dexPoints) {
    STR += strPoints;
    INT += intPoints;
    DEX += dexPoints;
    std::cout << "分配属性点: 力量+" << strPoints
            << ", 智力+" << intPoints
            << ", 敏捷+" << dexPoints << "\n";
}

void Player::calculateDerivedStats() {
    maxHP = STR;
    damage = STR * 0.5;
    expEff = double(INT) * 0.01;
    MP = INT;
}

// 战斗
void Player::takeDamage(int damage_amount) {
    hp -= damage_amount;
    if (hp < 0) hp = 0;
    std::cout << name << " 受到了 " << damage_amount
            << " 点伤害！剩余生命: " << hp << std::endl;
}

void Player::attack(Enemy &enemy) {
    std::cout << name << " 发动攻击！" << std::endl;
    enemy.takeDamage(damage);
}
