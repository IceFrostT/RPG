#include "EnemyPool.h"
#include "Utils.h"
#include <cstdlib>
#include <ctime>

// 技能头文件
#include "Skill.h"
#include "SkillPool.h"
#include "ItemPool.h"

EnemyPool::EnemyPool() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    initializeEnemies();
}

void EnemyPool::initializeEnemies() {
    PotionPool potionPool;
    // 普通怪
    normalEnemies.emplace_back(
        "史莱姆", 30, 5, 1, 10, std::vector<Item>{potionPool.getRandomItem()},
        std::move(SkillPool::getSlimeSkill())
    );

    normalEnemies.emplace_back(
        "哥布林", 40, 8, 2, 15, std::vector<Item>{potionPool.getRandomItem()},
        std::move(SkillPool::getGoblinSkill())
    );

    normalEnemies.emplace_back(
        "狼人", 40, 10, 1, 15, std::vector<Item>{potionPool.getRandomItem()},
        std::move(SkillPool::getWolfSkill())
        );

    normalEnemies.emplace_back(
         "食人魔", 99, 9, 3, 35, std::vector<Item>{potionPool.getRandomItem()}
    );


    // 稀有敌人
    std::vector<Item> eliteDrops;
    eliteDrops.emplace_back("上古卷轴", ItemType::Material, 75,nullptr,true);

    eliteEnemies.emplace_back("兽人精英", 120, 18, 5, 80, eliteDrops, std::move(SkillPool::getGoblinSkill()));
    eliteEnemies.emplace_back("Dark Wizard", 100, 25, 3, 90, eliteDrops);
    eliteEnemies.emplace_back("Stone Golem", 200, 15, 8, 100, eliteDrops);
    eliteEnemies.emplace_back("史莱姆之王", 500, 5, 20, 100, eliteDrops,std::move(SkillPool::getSlimeSkill()));


    // 大boss
    std::vector<Item> bossDrops;
    bossDrops.emplace_back("传说之剑", ItemType::Weapon, 500, std::make_unique<AttackBoostEffect>(10000));

    bosses.emplace_back("Dragon Lord", 500, 35, 10, 500, bossDrops, std::move(SkillPool::getBossSkill()));
}

Enemy EnemyPool::getRandomNormal() const {
    int idx = std::rand() % normalEnemies.size();
    return normalEnemies[idx];
}

Enemy EnemyPool::getRandomElite() const {
    int idx = std::rand() % eliteEnemies.size();
    return eliteEnemies[idx];
}

Enemy EnemyPool::getBoss() const {
    return bosses[0];
}
