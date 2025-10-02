//
// Created by lspic on 2025/9/20.
//

#include "Skill.h"
#include "Player.h"
#include "Enemy.h"

//==================== Skill 基类 ====================
Skill::Skill(const std::string& n, const std::string& desc,double prob)
    : name(n), description(desc),probability(prob) {}

std::string Skill::getName() const { return name; }
std::string Skill::getDescription() const { return description; }
double Skill::getProbability() const { return probability; }

double prob = 0.5;

//==================== HeavyStrike ====================
HeavyStrike::HeavyStrike()
    : Skill("重击", "无视护甲的伤害",prob) {}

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
    : Skill("召唤", "召唤小史莱姆",prob) {}

std::unique_ptr<Enemy> Split::use(Player& target) {
    std::cout << "敌人使用了【" << name << "】："
              << description << std::endl;
    std::cout << "史莱姆召唤了小史莱姆！" << std::endl;

    auto newSlime = std::make_unique<Enemy>("小史莱姆", 15, 3, 1, 5);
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
    std::cout<<"第一段"<<std::endl;
    target.takeDamage(8);
    std::cout<<"第二段"<<std::endl;
    target.takeDamage(8);
    std::cout<<"第三段"<<std::endl;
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