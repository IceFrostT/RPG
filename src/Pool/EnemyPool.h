#ifndef RPG_ENEMYPOOL_H
#define RPG_ENEMYPOOL_H

#include <vector>
#include "Enemy.h"

class EnemyPool {
private:
    std::vector<Enemy> normalEnemies;
    std::vector<Enemy> eliteEnemies;
    std::vector<Enemy> bosses;

public:
    EnemyPool();
    Enemy getRandomNormal() const;
    Enemy getRandomElite() const;
    Enemy getBoss() const;

private:
    void initializeEnemies();
};

#endif // RPG_ENEMYPOOL_H
