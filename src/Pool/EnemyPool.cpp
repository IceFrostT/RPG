//
// Created by lspic on 2025/9/17.
//

#include "EnemyPool.h"
#include "Utils.h"

// 初始化敌人模板
EnemyPool::EnemyPool() {
    // 普通敌人
    Enemy goblin("哥布林", 50, 5,2);
    Enemy slime("史莱姆", 40, 3, 1);
    Enemy skeleton("骷髅", 60, 6, 3);

    normalEnemies.push_back(goblin);
    normalEnemies.push_back(slime);
    normalEnemies.push_back(skeleton);

    // 精英敌人
    Enemy orc("兽人精英", 120, 12, 5);
    Enemy mage("黑暗法师", 80, 15, 2);
    eliteEnemies.push_back(orc);
    eliteEnemies.push_back(mage);

    // Boss
    Enemy dragon("火龙Boss", 500, 40, 10);
    bossEnemies.push_back(dragon);
}

// 随机普通敌人
Enemy EnemyPool::getRandomNormal() {
    int idx = Utils::randInt(0, normalEnemies.size() - 1);
    return normalEnemies[idx]; // 返回模板的副本
}

// 随机精英
Enemy EnemyPool::getRandomElite() {
    int idx = Utils::randInt(0, eliteEnemies.size() - 1);
    return eliteEnemies[idx];
}

// 获取Boss
Enemy EnemyPool::getBoss(int index) {
    if (index >= 0 && index < bossEnemies.size())
        return bossEnemies[index];
    return bossEnemies[0]; // 默认返回第一个
}
