//
// Created by lspic on 2025/9/10.
//

#ifndef RPG_ENEMY_H
#define RPG_ENEMY_H

#include <string>
#include <vector>
#include <memory>
#include "Item.h"
#include "Skill.h"

class Player;  // 前向声明

class Enemy {
private:
    std::string name;
    int hp;
    int damage;
    int defense;
    int goldDrop;
    std::vector<Item> deathDrop;
    std::unique_ptr<Skill> skill;  // 每个敌人一个技能

public:
    Enemy();
    Enemy(std::string n, int h, int d, int def, int gold,
          const std::vector<Item>& drops = {},
          std::unique_ptr<Skill> sk = nullptr);

    Enemy(const Enemy& other);              // 拷贝构造
    Enemy& operator=(const Enemy& other);   // 拷贝赋值
    Enemy(Enemy&&) noexcept = default;      // 移动构造
    Enemy& operator=(Enemy&&) noexcept = default;

    // Getters
    const std::string& getName() const;
    int getHP() const;
    int getDamage() const;
    int getDefense() const;
    int getGoldDrop() const;
    const std::vector<Item>& getDeathDrop() const;
    Skill* getSkill();

    // 操作
    void display() const;
    void takeDamage(int damage_amount);
    bool isDead() const;

    void takeAction(Player& target, std::vector<std::unique_ptr<Enemy>>& enemies);
};

#endif // RPG_ENEMY_H
