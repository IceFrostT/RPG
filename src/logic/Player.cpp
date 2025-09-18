//
// Created by lspic on 2025/9/10.
//

#include "Player.h"
#include "Utils.h"
#include <iostream>

Player::Player(const std::string &n, int health)
    : name(n), hp(health), maxHP(health), damage(5), exp(0), level(1),
      MP(10), STR(5), INT(5), DEX(5), expEff(1.0), defense(2),
      hitRate(5), hitDamage(10), MPDamage(5), gold(0) {
    calculateDerivedStats();
}

// getters
std::string Player::getName() const { return name; }
int Player::getHP() const { return hp; }
int Player::getMaxHP() const { return maxHP; }
int Player::getDamage() const { return damage; }
int Player::getExp() const { return exp; }
int Player::getLevel() const { return level; }
int Player::getMP() const { return MP; }
int Player::getSTR() const { return STR; }
int Player::getINT() const { return INT; }
int Player::getDEX() const { return DEX; }
int Player::getExpEff() const { return static_cast<int>(expEff * 100); } // 百分比
int Player::getDefense() const { return defense; }
int Player::getHitRate() const { return hitRate; }
int Player::getHitDamage() const { return hitDamage; }
int Player::getMPDamage() const { return MPDamage; }
int Player::getGold() const { return gold; }

// 展示
void Player::display() const {
    std::cout << "=== " << name << " ===\n";
    std::cout << "HP: " << hp << "/" << maxHP << " | MP: " << MP << "\n";
    std::cout << "Level: " << level << " | Exp: " << exp << "\n";
    std::cout << "STR: " << STR << " | INT: " << INT << " | DEX: " << DEX << "\n";
    std::cout << "Damage: " << damage << " | Defense: " << defense
              << " | CritRate: " << hitRate
              << " | CritDamage: " << hitDamage
              << " | MPDamage: " << MPDamage << "\n";
    std::cout << "Gold: " << gold << "\n";
}

// 改变属性
void Player::changeHeal(int heal_amount){
    hp += heal_amount;
    if(hp > maxHP) hp = maxHP;
    if(hp < 0) hp = 0;
}

void Player::gainExp(int exp_amount){
    int actualExp = static_cast<int>(exp_amount * expEff);
    exp += actualExp;
    int required = Utils::levelUp_amount(level);
    while(exp >= required){
        exp -= required;
        LevelUp();
        required = Utils::levelUp_amount(level);
    }
    std::cout << name << " 获得经验 " << actualExp << " (加成后)\n";
}

void Player::LevelUp(){
    level++;
    int points = 3; // 每次升级3点可分配属性
    std::cout << name << " 升级到 Level " << level
              << "，获得 " << points << " 属性点\n";
    calculateDerivedStats();
}

void Player::allocatePoints(int strPoints, int intPoints, int dexPoints){
    STR += strPoints;
    INT += intPoints;
    DEX += dexPoints;
    calculateDerivedStats();
}

void Player::calculateDerivedStats(){
    maxHP = 50 + STR * 10;
    damage = 5 + STR * 2;
    defense = 2 + DEX;
    hitRate = 5 + DEX / 2;
    hitDamage = 10 + STR / 2;
    MP = 10 + INT * 5;
    MPDamage = 5 + INT;
    expEff = 1.0 + INT * 0.05;
}

// 金币
void Player::addGold(int amount){ gold += amount; }
bool Player::spendGold(int amount){
    if(gold >= amount){ gold -= amount; return true; }
    return false;
}

// 战斗
void Player::takeDamage(int damage_amount){
    int actual = damage_amount - defense;
    if(actual < 0) actual = 0;
    hp -= actual;
    if(hp < 0) hp = 0;
    std::cout << name << " 受到 " << actual << " 点伤害，剩余HP: " << hp << "\n";
}

void Player::attack(Enemy &enemy){
    int critRoll = Utils::randInt(0,100);
    int dmg = damage;
    if(critRoll < hitRate){
        dmg += hitDamage;
        std::cout << "暴击！";
    }
    std::cout << name << " 攻击敌人造成 " << dmg << " 点伤害\n";
    enemy.takeDamage(dmg);
}

int Player::castSpell(Enemy &enemy){
    if(MP <= 0){
        std::cout << "MP不足，无法释放法术！\n";
        return 0;
    }
    int dmg = MPDamage;
    MP--;
    std::cout << name << " 施放法术，造成 " << dmg << " 点伤害\n";
    enemy.takeDamage(dmg);
    return dmg;
}
