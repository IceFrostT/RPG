#include "Enemy.h"
#include "Player.h"
#include <iostream>
#include "Utils.h"

//==================== 构造与拷贝 ====================
Enemy::Enemy()
    : name("Unknown"), hp(0), damage(0), defense(0), goldDrop(0), skill(nullptr) {}

Enemy::Enemy(std::string n, int h, int d, int def, int gold,
             const std::vector<Item>& drops, std::unique_ptr<Skill> sk)
    : name(std::move(n)), hp(h), damage(d), defense(def), goldDrop(gold), deathDrop(drops), skill(std::move(sk)) {}

Enemy::Enemy(const Enemy& other)
    : name(other.name), hp(other.hp), damage(other.damage),
      defense(other.defense), goldDrop(other.goldDrop),
      deathDrop(other.deathDrop),
      skill(other.skill ? other.skill->clone() : nullptr) {}

Enemy& Enemy::operator=(const Enemy& other) {
    if (this != &other) {
        name = other.name;
        hp = other.hp;
        damage = other.damage;
        defense = other.defense;
        goldDrop = other.goldDrop;
        deathDrop = other.deathDrop;
        skill = other.skill ? other.skill->clone() : nullptr;
    }
    return *this;
}

//==================== Getter ====================
const std::string& Enemy::getName() const { return name; }
int Enemy::getHP() const { return hp; }
int Enemy::getDamage() const { return damage; }
int Enemy::getDefense() const { return defense; }
int Enemy::getGoldDrop() const { return goldDrop; }
const std::vector<Item>& Enemy::getDeathDrop() const { return deathDrop; }
Skill* Enemy::getSkill(){ return skill.get(); }

//==================== 操作 ====================
void Enemy::display() const {
    std::cout << "[敌人] " << name
              << " | 血量: " << hp
              << " | 伤害: " << damage
              << " | 防御: " << defense
              << " | 金币: " << goldDrop << std::endl;
}

void Enemy::takeDamage(int damage_amount) {
    int realDamage = damage_amount - defense;
    if (realDamage < 0) realDamage = 0;
    hp -= realDamage;
    if (hp < 0) hp = 0;
}

bool Enemy::isDead() const {
    return hp <= 0;
}

void Enemy::takeAction(Player& target, std::vector<std::unique_ptr<Enemy>>& enemies) {
    if(skill && Utils::chance(skill->getProbability())) {
        auto newEnemy = skill->use(target);
        if(newEnemy) {
            std::cout << name << " 生成: " << newEnemy->getName() << std::endl;
            enemies.push_back(std::move(newEnemy));
        }
    } else {
        int dmg = getDamage();
        std::cout << name << " 攻击玩家，造成 " << dmg << " 伤害\n";
        target.takeDamage(dmg);
    }
}

