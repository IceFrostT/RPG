//
// Created by lspic on 2025/9/20.
//

#ifndef RPG_SKILLPOOL_H
#define RPG_SKILLPOOL_H

#include "Skill.h"
#include <memory>

class SkillPool {
public:
    static std::unique_ptr<Skill> getGoblinSkill();
    static std::unique_ptr<Skill> getSlimeSkill();
    static std::unique_ptr<Skill> getWolfSkill();
    static std::unique_ptr<Skill> getBossSkill();
    static std::unique_ptr<Skill> getAssassinSkill();
    static std::unique_ptr<Skill> getMageSkill();
};

#endif // RPG_SKILLPOOL_H
