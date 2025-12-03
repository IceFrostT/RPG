#include "EnemyPool.h"
#include "Utils.h"
#include <cstdlib>
#include <ctime>

// 技能头文件
#include "Skill.h"
#include "SkillPool.h"
#include "ItemPool.h"
#include "ItemLibrary.h"

EnemyPool::EnemyPool() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    initializeEnemies();
}

void EnemyPool::initializeEnemies() {
    PotionPool potionPool;
    ArmorPool armorPool;

    auto itemByName = [](const std::string &name) {
        if (const auto *def = ItemLibrary::findDefinitionByName(name)) {
            return makeItem(*def);
        }
        return Item(name, ItemType::Other, 0);
    };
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
         "食人魔", 99, 9, 3, 35, std::vector<Item>{armorPool.getRandomItem()}
    );

    normalEnemies.emplace_back(
        "流寇", 55, 12, 2, 30,
        std::vector<Item>{itemByName("猎人短弓")},
        std::move(SkillPool::getAssassinSkill())
    );


    // 稀有敌人
    std::vector<Item> eliteDrops;
    eliteDrops.emplace_back(itemByName("上古卷轴"));
    eliteDrops.emplace_back(itemByName("防护符咒"));

    eliteEnemies.emplace_back("兽人精英", 120, 18, 5, 80, eliteDrops, std::move(SkillPool::getGoblinSkill()));
    eliteEnemies.emplace_back("暗影刺客", 95, 22, 4, 95, std::vector<Item>{itemByName("暗影斗篷")}, std::move(SkillPool::getAssassinSkill()));
    eliteEnemies.emplace_back("Dark Wizard", 110, 18, 3, 90, std::vector<Item>{itemByName("元素护符")}, std::move(SkillPool::getMageSkill()));
    eliteEnemies.emplace_back("Stone Golem", 200, 15, 8, 100, std::vector<Item>{itemByName("守护者盾牌")});
    eliteEnemies.emplace_back("史莱姆之王", 500, 5, 20, 100, eliteDrops,std::move(SkillPool::getSlimeSkill()));


    // 大boss
    std::vector<Item> bossDrops;
    bossDrops.emplace_back(itemByName("雷霆战槌"));
    bossDrops.emplace_back(itemByName("浓缩魔力药水"));

    bosses.emplace_back("Dragon Lord", 500, 35, 10, 500, bossDrops, std::move(SkillPool::getBossSkill()));
    bosses.emplace_back("冰霜巨像", 600, 32, 15, 650, std::vector<Item>{itemByName("守护者盾牌"), itemByName("符文法杖")}, std::move(SkillPool::getMageSkill()));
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
    int idx = std::rand() % bosses.size();
    return bosses[idx];
}
