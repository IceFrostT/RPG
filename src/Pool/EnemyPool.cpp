#include "EnemyPool.h"
#include "Utils.h"
#include <cstdlib>
#include <ctime>

// 技能头文件
#include "Skill.h"
#include "SkillPool.h"

EnemyPool::EnemyPool() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    initializeEnemies();
}

void EnemyPool::initializeEnemies() {
    // 普通怪
    normalEnemies.emplace_back(
        "史莱姆", 30, 5, 1, 10, std::vector<Item>{},
        std::move(SkillPool::getSlimeSkill())
    );

    normalEnemies.emplace_back(
        "哥布林", 40, 8, 2, 15, std::vector<Item>{},
        std::move(SkillPool::getGoblinSkill())
    );

    normalEnemies.emplace_back("Wolf", 40, 10, 1, 15);

    // 稀有敌人
    std::vector<Item> eliteDrops;
    eliteDrops.emplace_back("史莱姆核心", ItemType::Material, 100, nullptr);

    eliteEnemies.emplace_back("兽人精英", 120, 18, 5, 80, eliteDrops, std::make_unique<HeavyStrike>());
    eliteEnemies.emplace_back("Dark Wizard", 100, 25, 3, 90, eliteDrops);
    eliteEnemies.emplace_back("Stone Golem", 200, 15, 8, 100, eliteDrops);

    // 大boss
    std::vector<Item> bossDrops;
    bossDrops.emplace_back("Legendary Weapon", ItemType::Weapon, 500, nullptr);

    bosses.emplace_back("Dragon Lord", 500, 35, 10, 500, bossDrops, std::make_unique<HeavyStrike>());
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
