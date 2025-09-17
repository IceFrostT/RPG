//
// Created by lspic on 2025/9/10.
//

#ifndef RPG_PLAYER_H
#define RPG_PLAYER_H

#include <string>
#include "Enemy.h"

class Player {
protected:
    std::string name;       // 角色名
    int hp;                 // 血量
    int maxHP;              // 最大血量
    int damage;             // 伤害
    int exp;                // 经验
    int level;              // 等级

public:
    Player(const std::string& n, int health);   // 析构函数
    virtual ~Player() = default;                // 多态析构

    // 基础信息
    std::string getName() const;                // 获取角色名
    int getHP() const;                          // 获取HP
    int getMaxHP() const;                       // 获取最大血量
    int getDamage() const;                      // 获取伤害
    int getExp() const;                         // 获取当前经验
    int getLevel() const;                       // 获取当前等级

    // 展示区
    virtual void display() const;               // 展示


    // 改变区
    void changeHeal(int heal_amount);           // 改变血量
    void gainExp(int exp_amount);               // 获得经验,并检测经验是否满足升级条件
    virtual void LevelUp();                     // 不同职业的升级逻辑

    // 攻击受击区
    void takeDamage(int damage_amount);         // 受击
    virtual void attack(Enemy& enemy); // 攻击

};


#endif //RPG_PLAYER_H