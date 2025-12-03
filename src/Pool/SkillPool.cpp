//
// Created by lspic on 2025/9/20.
//

#include "SkillPool.h"

std::unique_ptr<Skill> SkillPool::getGoblinSkill() {
    return std::make_unique<HeavyStrike>();
}

std::unique_ptr<Skill> SkillPool::getSlimeSkill() {
    return std::make_unique<Split>();
}

std::unique_ptr<Skill> SkillPool::getWolfSkill() {
    return std::make_unique<Wolf>();
}

std::unique_ptr<Skill> SkillPool::getBossSkill() {
    return std::make_unique<GOGOGO>();
}

std::unique_ptr<Skill> SkillPool::getAssassinSkill() {
    return std::make_unique<ArmorBreak>();
}

std::unique_ptr<Skill> SkillPool::getMageSkill() {
    return std::make_unique<ManaDrain>();
}

