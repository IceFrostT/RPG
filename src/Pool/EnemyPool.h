//
// Created by lspic on 2025/9/17.
//

#ifndef RPG_ENEMYPOOL_H
#define RPG_ENEMYPOOL_H

#include <vector>
#include "Enemy.h"

class EnemyPool {
private:
    std::vector<Enemy> normalEnemies; // 普通敌人模板
    std::vector<Enemy> eliteEnemies;  // 精英敌人模板
    std::vector<Enemy> bossEnemies;   // Boss模板

public:
    EnemyPool();

    Enemy getRandomNormal();
    Enemy getRandomElite();
    Enemy getBoss(int index = 0); // 默认取第一个Boss
};

#endif
