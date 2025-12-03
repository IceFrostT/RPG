//
// Created by lspic on 2025/9/20.
//

#include "Skill.h"
#include "Player.h"
#include "Enemy.h"

namespace {
    constexpr double kDefaultProb = 0.5;
}

//==================== Skill 基类 ====================
Skill::Skill(const std::string& n, const std::string& desc,double prob)
    : name(n), description(desc),probability(prob) {}

std::string Skill::getName() const { return name; }
std::string Skill::getDescription() const { return description; }
double Skill::getProbability() const { return probability; }

//==================== HeavyStrike ====================
HeavyStrike::HeavyStrike()
    : Skill("重击", "无视护甲的伤害",kDefaultProb) {}

std::unique_ptr<Enemy> HeavyStrike::use(Player& target) {
    std::cout << "敌人使用了【" << name << "】："
              << description << std::endl;
    target.takeDamage(15+target.getDefense());  // 造成伤害，无视护甲
    return nullptr;         // 不生成新敌人
}

std::unique_ptr<Skill> HeavyStrike::clone() const {
    return std::make_unique<HeavyStrike>(*this);
}

//==================== Split ====================
Split::Split()
    : Skill("召唤", "召唤小史莱姆",kDefaultProb) {}

std::unique_ptr<Enemy> Split::use(Player& target) {
    std::cout << "敌人使用了【" << name << "】："
              << description << std::endl;
    std::cout << "召唤了小史莱姆！" << std::endl;

    auto newSlime = std::make_unique<Enemy>("小史莱姆", 5, target.getHP()/5, 0, 0);
    return newSlime;                        //生成了小史莱姆，用于判断是否生成了敌人
}

std::unique_ptr<Skill> Split::clone() const {
    return std::make_unique<Split>(*this);
}

//==================== 爪击 ====================
Wolf::Wolf()
    : Skill("爪击","具有多段伤害",0.3){}

std::unique_ptr<Enemy> Wolf::use(Player& target) {
    std::cout << "敌人使用了【" << name << "】："
              << description << std::endl;
    std::cout<<"第一段"<<" ";
    target.takeDamage(8);
    std::cout<<"第二段"<<" ";
    target.takeDamage(8);
    std::cout<<"第三段"<<" ";
    target.takeDamage(8);
    return nullptr;
}

std::unique_ptr<Skill> Wolf::clone() const {
    return std::make_unique<Wolf>(*this);
}

//==================== 野蛮冲撞 ====================
GOGOGO::GOGOGO()
    : Skill("野蛮冲撞","够够够，出发咯！",0.5){}

std::unique_ptr<Enemy> GOGOGO::use(Player& target) {
    std::cout << "敌人使用了【" << name << "】："
              << description << std::endl;
    target.takeDamage(100);
    return nullptr;
}

std::unique_ptr<Skill> GOGOGO::clone() const {
    return std::make_unique<GOGOGO>(*this);
}

//==================== 削甲 ====================
ArmorBreak::ArmorBreak()
    : Skill("削甲", "降低玩家护甲并造成伤害", 0.45) {}

std::unique_ptr<Enemy> ArmorBreak::use(Player &target) {
    std::cout << "敌人使用了【" << name << "】：" << description << std::endl;
    target.takeDamage(12);
    target.changeDefense(-3);
    return nullptr;
}

std::unique_ptr<Skill> ArmorBreak::clone() const {
    return std::make_unique<ArmorBreak>(*this);
}

//==================== 吸魔 ====================
ManaDrain::ManaDrain()
    : Skill("吸魔", "汲取玩家的法力并造成小量伤害", 0.35) {}

std::unique_ptr<Enemy> ManaDrain::use(Player &target) {
    std::cout << "敌人使用了【" << name << "】：" << description << std::endl;
    target.restoreMP(-12);
    target.takeDamage(8);
    return nullptr;
}

std::unique_ptr<Skill> ManaDrain::clone() const {
    return std::make_unique<ManaDrain>(*this);
}
