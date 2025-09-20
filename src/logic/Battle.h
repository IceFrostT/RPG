//
// Created by lspic on 2025/9/10.
//

#ifndef RPG_BATTLE_H
#define RPG_BATTLE_H
#include<vector>
#include"Enemy.h"

class Player;


class Battle {
private:
    Player& player;
    std::vector<std::unique_ptr<Enemy>> enemies; // 当前敌人列表
    int turn;

public:
    Battle(Player& p, std::vector<std::unique_ptr<Enemy>> initialEnemies);
    // 单敌人构造（兼容Action）
    Battle(Player& p, Enemy& e);
    void start();
    void playerTurn();
    void enemyTurn();
    bool isOver() const;

};


#endif //RPG_BATTLE_H