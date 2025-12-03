//
// Created by lspic on 2025/9/20.
//

#ifndef RPG_SKILL_H
#define RPG_SKILL_H

#include <string>
#include <memory>
#include <iostream>

class Player;  // 前向声明
class Enemy;

//==================== 基类 Skill ====================
class Skill {
protected:
    std::string name;
    std::string description;
    double probability;         //释放概率

public:
    explicit Skill(const std::string& n, const std::string& desc = "",double prob=0.0);
    virtual ~Skill() = default;

    // use 返回可能生成的新敌人
    virtual std::unique_ptr<Enemy> use(Player& target) = 0;
    virtual std::unique_ptr<Skill> clone() const = 0;

    std::string getName() const;
    std::string getDescription() const;
    double getProbability() const;
};

//==================== 示例技能：重击 ====================
class HeavyStrike : public Skill {
public:
    HeavyStrike();
    std::unique_ptr<Enemy> use(Player& target) override;
    std::unique_ptr<Skill> clone() const override;
};

//==================== 示例技能：分裂 ====================
class Split : public Skill {
public:
    Split();
    std::unique_ptr<Enemy> use(Player& target) override;
    std::unique_ptr<Skill> clone() const override;
};

//==================== 爪击 ====================
class Wolf : public Skill {
public:
    Wolf();
    std::unique_ptr<Enemy> use(Player& target) override;
    std::unique_ptr<Skill> clone() const override;
};

//==================== 野蛮冲撞 ====================
class GOGOGO : public Skill {
public:
    GOGOGO();
    std::unique_ptr<Enemy> use(Player& target) override;
    std::unique_ptr<Skill> clone() const override;
};

//==================== 削甲 ====================
class ArmorBreak : public Skill {
public:
    ArmorBreak();
    std::unique_ptr<Enemy> use(Player &target) override;
    std::unique_ptr<Skill> clone() const override;
};

//==================== 吸魔 ====================
class ManaDrain : public Skill {
public:
    ManaDrain();
    std::unique_ptr<Enemy> use(Player &target) override;
    std::unique_ptr<Skill> clone() const override;
};

#endif // RPG_SKILL_H
