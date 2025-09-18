//
// Created by lspic on 2025/9/17.
//
#include "EnemyPool.h"
#include "Utils.h"

EnemyPool::EnemyPool() {
    normalEnemies.emplace_back("Goblin",50,5,2,10,std::vector<Item*>{});
    eliteEnemies.emplace_back("Orc",100,15,5,30,std::vector<Item>{});
    bossEnemies.emplace_back("Dragon",300,40,10,100,std::vector<Item>{});
}

Enemy EnemyPool::getRandomNormal() const {
    int idx = Utils::randInt(0,(int)normalEnemies.size()-1);
    return normalEnemies[idx];
}
Enemy EnemyPool::getRandomElite() const {
    int idx = Utils::randInt(0,(int)eliteEnemies.size()-1);
    return eliteEnemies[idx];
}
Enemy EnemyPool::getBoss(int index) const {
    if(index>=0 && index<(int)bossEnemies.size()) return bossEnemies[index];
    return bossEnemies[0];
}
