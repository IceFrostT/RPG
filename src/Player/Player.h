//
// Created by lspic on 2025/9/10.
//

#ifndef RPG_PLAYER_H
#define RPG_PLAYER_H

#include <string>
#include <vector>
#include <memory>

class Enemy;
#include "Relic.h"
#include "Inventory.h"

class Player {
protected:
    std::string name; // 角色名
    int hp;           // 当前血量
    int maxHP;        // 最大血量
    int damage;       // 总伤害
    int baseDamage;   // 升级改变的基础伤害
    int bonusDamage;  // 其他改变增加的伤害
    int bonusDefense; // 临时防御加成
    int exp;          // 当前经验
    int level;        // 等级
    int MP;           // 法力上限
    int maxMP;

    int STR;          // 力量
    int INT;          // 智力
    int DEX;          // 敏捷

    double expEff;    // 经验获取效率
    int defense;      // 护甲
    int hitRate;      // 暴击率
    int hitDamage;    // 暴击伤害
    int MPDamage;     // 法术伤害

    int gold;         // 持有金币
    std::vector<std::unique_ptr<Relic>> relics; // 遗物
    Inventory inventory;

public:
    Player(const std::string &n, int health);
    virtual ~Player() = default; // 多态析构

    // getters
    std::string getName() const;
    int getHP() const;
    int getMaxHP() const;
    int getDamage() const;
    int getBaseDamage() const;
    int getBonusDamage() const;
    int getExp() const;
    int getLevel() const;
    int getMP() const;
    int getMaxMP() const;
    int getSTR() const;
    int getINT() const;
    int getDEX() const;
    int getExpEff() const;
    int getDefense() const;
    int getHitRate() const;
    int getHitDamage() const;
    int getMPDamage() const;
    int getGold() const;

    // 展示
    virtual void display() const;

    // 改变属性
    void changeHeal(int heal_amount);
    void changeDamage(int damage_amount);
    void changeDefense(int defense_amount);
    void restoreMP(int amount);
    void changeExpEfficiency(double delta);
    void gainExp(int exp_amount);
    virtual void levelUp();
    void allocatePoints(int strPoints, int intPoints, int dexPoints);

    void calculateDerivedStats(); // 根据属性计算HP、伤害、防御等

    void addGold(int amount);
    bool spendGold(int amount);

    // 战斗
    void takeDamage(int damage_amount);
    virtual void attack(Enemy &enemy);
    virtual int castSpell(Enemy &enemy); // 法术攻击
    bool spendMP(int amount);            // 消耗法力值

    // 遗物
    void addRelic(std::unique_ptr<Relic> relic);   //添加遗物时，直接生效的遗物

    // 背包
    Inventory& getInventory();             // 可修改
    const Inventory& getInventory() const; // 只读
};

#endif //RPG_PLAYER_H
