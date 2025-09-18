//
// Created by lspic on 2025/9/17.
//

#ifndef RPG_ENEMYPOOL_H
#define RPG_ENEMYPOOL_H

#include <vector>

class Enemy;

class EnemyPool {
private:
    std::vector<Enemy*> normalEnemies;
    std::vector<Enemy*> eliteEnemies;
    std::vector<Enemy*> bossEnemies;

public:
    EnemyPool();
    Enemy getRandomNormal() const;
    Enemy getRandomElite() const;
    Enemy getBoss(int index=0) const;
};

#endif //RPG_ENEMYPOOL_H
