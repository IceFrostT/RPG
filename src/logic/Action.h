//
// Created by lspic on 2025/9/17.
//

#ifndef RPG_ACTION_H
#define RPG_ACTION_H

#include "Player.h"
#include "Enemy.h"
#include "../Shop/Shop.h"
#include "Utils.h"
#include "EnemyPool.h"

class Action {
private:
    Player& player;
    EnemyPool enemyPool;        // 随机敌人池管理
    Shop shop;                  // 商店模块
public:
    Action(Player& p);

    void showMenu();            // 游戏主菜单
    void viewAttributes();
    void rest();
    void encounterRandomEnemy();
    void challengeDungeon();
    void manageEquipment();
    void manageSkills();
    void shopInterface();
    void randomEvent();
    void challengeFinalBoss();
    void lottery();
};



#endif //RPG_ACTION_H