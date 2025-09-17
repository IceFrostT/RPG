//
// Created by lspic on 2025/9/10.
//

#ifndef RPG_BATTLE_H
#define RPG_BATTLE_H
#include "Player.h"
#include "Enemy.h"


class Battle {
private:
    Player& player;
    Enemy& enemy;
    int turn;

public:
    Battle(Player& p, Enemy& e);

    void start();
    void playerTurn();
    void enemyTurn();
    bool isOver() const;



};


#endif //RPG_BATTLE_H