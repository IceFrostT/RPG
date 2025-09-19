#include "Player.h"
#include "Enemy.h"
#include "Utils.h"
#include <iostream>

Player::Player(const std::string& n, int health)
    : name(n), hp(health), maxHP(health), damage(5), exp(0), level(1),
      MP(10), maxMP(10), STR(5), INT(5), DEX(5), expEff(1.0), defense(2),
      hitRate(5), hitDamage(10), MPDamage(5), gold(100) {
    calculateDerivedStats();
}

// Getters
std::string Player::getName() const { return name; }
int Player::getHP() const { return hp; }
int Player::getMaxHP() const { return maxHP; }
int Player::getDamage() const { return damage; }
int Player::getExp() const { return exp; }
int Player::getLevel() const { return level; }
int Player::getMP() const { return MP; }
int Player::getMaxMP() const { return maxMP; }
int Player::getSTR() const { return STR; }
int Player::getINT() const { return INT; }
int Player::getDEX() const { return DEX; }
int Player::getExpEff() const { return static_cast<int>(expEff * 100); }
int Player::getDefense() const { return defense; }
int Player::getHitRate() const { return hitRate; }
int Player::getHitDamage() const { return hitDamage; }
int Player::getMPDamage() const { return MPDamage; }
int Player::getGold() const { return gold; }

void Player::display() const {
    std::cout << "=== " << name << " ===\n";
    std::cout << "HP: " << hp << "/" << maxHP << " | MP: " << MP << "/" << maxMP << "\n";
    std::cout << "Level: " << level << " | Exp: " << exp << "\n";
    std::cout << "STR: " << STR << " | INT: " << INT << " | DEX: " << DEX << "\n";
    std::cout << "Damage: " << damage << " | Defense: " << defense
              << " | CritRate: " << hitRate << "%"
              << " | CritDamage: " << hitDamage
              << " | MPDamage: " << MPDamage << "\n";
    std::cout << "Gold: " << gold << "\n";
}

void Player::changeHeal(int heal_amount) {
    hp += heal_amount;
    if (hp > maxHP) hp = maxHP;
    if (hp < 0) hp = 0;
}

void Player::gainExp(int exp_amount) {
    int actualExp = static_cast<int>(exp_amount * expEff);
    exp += actualExp;
    int required = Utils::levelUpAmount(level);
    while (exp >= required) {
        exp -= required;
        levelUp();
        required = Utils::levelUpAmount(level);
    }
    std::cout << name << " gained " << actualExp << " experience (after bonus)\n";
}

void Player::levelUp() {
    level++;
    int points = 3;
    STR += 1;
    INT += 1;
    DEX += 1;
    std::cout << name << " leveled up to Level " << level
              << ", gained " << points << " attribute points\n";
    calculateDerivedStats();
}

void Player::allocatePoints(int strPoints, int intPoints, int dexPoints) {
    STR += strPoints;
    INT += intPoints;
    DEX += dexPoints;
    calculateDerivedStats();
}

void Player::calculateDerivedStats() {
    maxHP = 50 + STR * 10;
    if (hp > maxHP) hp = maxHP;
    damage = 5 + STR * 2;
    defense = 2 + DEX;
    hitRate = 5 + DEX / 2;
    hitDamage = 10 + STR / 2;
    maxMP = 10 + INT * 5;
    if (MP > maxMP) MP = maxMP;
    MPDamage = 5 + INT;
    expEff = 1.0 + INT * 0.05;
}

void Player::addGold(int amount) { gold += amount; }

bool Player::spendGold(int amount) {
    if (gold >= amount) {
        gold -= amount;
        return true;
    }
    return false;
}

void Player::takeDamage(int damage_amount) {
    int actual = damage_amount - defense;
    if (actual < 0) actual = 0;
    hp -= actual;
    if (hp < 0) hp = 0;
    std::cout << name << " takes " << actual << " damage, remaining HP: " << hp << "\n";
}

void Player::attack(Enemy& enemy) {
    int critRoll = Utils::randInt(0, 100);
    int dmg = damage;
    if (critRoll < hitRate) {
        dmg += hitDamage;
        std::cout << "Critical hit! ";
    }
    std::cout << name << " attacks enemy for " << dmg << " damage\n";
    enemy.takeDamage(dmg);
}

int Player::castSpell(Enemy& enemy) {
    if (MP <= 0) {
        std::cout << "Not enough MP to cast spell!\n";
        return 0;
    }
    int dmg = MPDamage;
    MP--;
    std::cout << name << " casts spell for " << dmg << " damage\n";
    enemy.takeDamage(dmg);
    return dmg;
}