#include "Player.h"
#include "../Enemy/Enemy.h"
#include "../logic/Utils.h"
#include "../Relic/Relic.h"

#include <iostream>

Player::Player(const std::string& n, int health)
    : name(n), hp(health), maxHP(health), damage(0), baseDamage(0), bonusDamage(0), bonusDefense(0),
      exp(0), level(1), MP(10), maxMP(10), STR(15), INT(15), DEX(15), expEff(1.0),
      defense(2), hitRate(5), hitDamage(10), MPDamage(5), gold(100) {
    calculateDerivedStats();
}

// Getters
std::string Player::getName() const { return name; }
int Player::getHP() const { return hp; }
int Player::getMaxHP() const { return maxHP; }
int Player::getDamage() const { return damage; }
int Player::getBaseDamage() const { return baseDamage; }
int Player::getBonusDamage() const { return bonusDamage; }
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
    std::cout << "血量: " << hp << "/" << maxHP << " | 法力值: " << MP << "/" << maxMP << "\n";
    std::cout << "等级: " << level << " | 经验: " << exp << "\n";
    std::cout << "力量: " << STR << " | 法力: " << INT << " | 敏捷: " << DEX << "\n";
    std::cout << "伤害: " << damage << " | 防御: " << defense
              << " | 暴击率: " << hitRate << "%"
              << " | 暴击伤害: " << hitDamage
              << " | 法伤: " << MPDamage << "\n";
    std::cout << "金币: " << gold << "\n";
    std::cout << "持有遗物: " << relics.size() << " 个\n";
}

void Player::changeHeal(int heal_amount) {
    hp += heal_amount;
    if (hp > maxHP) hp = maxHP;
    if (hp < 0) hp = 0;
}

void Player::changeDamage(int delta) {
    bonusDamage += delta;
    damage = baseDamage + bonusDamage;
}

void Player::changeDefense(int defense_amount) {
    bonusDefense += defense_amount;
    defense = static_cast<int>(DEX * 0.2) + bonusDefense;
    if (defense < 0) defense = 0;
}

void Player::restoreMP(int amount) {
    MP += amount;
    if (MP > maxMP) MP = maxMP;
    if (MP < 0) MP = 0;
}

void Player::changeExpEfficiency(double delta) {
    expEff += delta;
    if (expEff < 0.1) expEff = 0.1; // 避免经验获取为负
}

bool Player::spendMP(int amount) {
    if (amount <= 0) return true;
    if (MP < amount) {
        std::cout << name << " 的法力不足，至少需要 " << amount << " 点MP!\n";
        return false;
    }
    MP -= amount;
    return true;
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
    std::cout << name << " 获得 " << actualExp << " 经验\n";
}

void Player::levelUp() {
    level++;
    int points = 15;
    STR += 5;
    INT += 5;
    DEX += 5;
    std::cout << name << " 升级到 " << level
              << "级, 获得共 " << points << " 属性点\n";
    calculateDerivedStats();
}

void Player::allocatePoints(int strPoints, int intPoints, int dexPoints) {
    STR += strPoints;
    INT += intPoints;
    DEX += dexPoints;
    calculateDerivedStats();
}

void Player::calculateDerivedStats() {
    maxHP = STR * 1;
    if (hp > maxHP) hp = maxHP;
    baseDamage = STR * 0.5;
    defense = static_cast<int>(DEX * 0.2) + bonusDefense;
    hitRate = DEX * 0.5;
    hitDamage = DEX * 1;
    maxMP = 10 + INT;
    if (MP > maxMP) MP = maxMP;
    MPDamage = 5 + INT;
    expEff = 1.0 + INT * 0.1;
    damage = baseDamage + bonusDamage;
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
    std::cout << name << " 受到 " << actual << " 伤害，剩余血量: " << hp << "\n";
}

void Player::attack(Enemy& enemy) {
    int critRoll = Utils::randInt(0, 100);
    int dmg = damage;
    for (auto& relic : relics) {
        relic->onAttack(*this, enemy, dmg);
    }
    if (critRoll < hitRate) {
        dmg += hitDamage;
        std::cout << "暴击! ";
    }
    std::cout << name << " 造成 " << dmg << " 伤害\n";
    enemy.takeDamage(dmg);

    // 遗物效果：吸血等
    for (auto& relic : relics) {
        relic->onDamageDealt(*this, enemy, dmg);
    }
}

int Player::castSpell(Enemy& enemy) {
    const int cost = 2;
    if (!spendMP(cost)) return 0;
    int dmg = MPDamage + INT / 4;
    std::cout << name << " 释放基础法术，对 " << enemy.getName()
              << " 造成 " << dmg << " 伤害 (消耗" << cost << " MP)\n";
    enemy.takeDamage(dmg);
    return dmg;
}

// 遗物相关
void Player::addRelic(std::unique_ptr<Relic> relic) {
    relic->onAcquire(*this); // 立即触发被动加成
    relics.push_back(std::move(relic));
}

Inventory& Player::getInventory() {
    return inventory;
}

const Inventory& Player::getInventory() const {
    return inventory;
}

