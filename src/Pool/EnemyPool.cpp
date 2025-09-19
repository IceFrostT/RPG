#include "EnemyPool.h"
#include "Utils.h"
#include <memory>

EnemyPool::EnemyPool() {
    initializeEnemies();
}

void EnemyPool::initializeEnemies() {
    // Normal enemies
    normalEnemies.emplace_back("Goblin", 50, 8, 2, 20);
    normalEnemies.emplace_back("Orc", 70, 12, 3, 30);
    normalEnemies.emplace_back("Wolf", 40, 10, 1, 15);
    
    // Elite enemies
    std::vector<Item> eliteDrops;
    eliteDrops.emplace_back("Magic Gem", ItemType::Material, 100, std::make_unique<HealEffect>(10));
    
    eliteEnemies.emplace_back("Orc Champion", 120, 18, 5, 80, eliteDrops);
    eliteEnemies.emplace_back("Dark Wizard", 100, 25, 3, 90, eliteDrops);
    eliteEnemies.emplace_back("Stone Golem", 200, 15, 8, 100, eliteDrops);
    
    // Boss
    std::vector<Item> bossDrops;
    bossDrops.emplace_back("Legendary Weapon", ItemType::Weapon, 500, std::make_unique<AttackBoostEffect>(20));
    bosses.emplace_back("Dragon Lord", 500, 35, 10, 500, bossDrops);
}

Enemy EnemyPool::getRandomNormal() const {
    if (normalEnemies.empty()) return Enemy();
    int index = Utils::randInt(0, static_cast<int>(normalEnemies.size()) - 1);
    return normalEnemies[index];
}

Enemy EnemyPool::getRandomElite() const {
    if (eliteEnemies.empty()) return Enemy();
    int index = Utils::randInt(0, static_cast<int>(eliteEnemies.size()) - 1);
    return eliteEnemies[index];
}

Enemy EnemyPool::getBoss() const {
    if (bosses.empty()) return Enemy();
    return bosses[0];
}