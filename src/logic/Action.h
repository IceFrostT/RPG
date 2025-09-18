//
// Created by lspic on 2025/9/17.
//

#ifndef RPG_ACTION_H
#define RPG_ACTION_H

// 前向声明
class Player;
class Enemy;
class Battle;
class Army;
class Poison;
class Other;
class Inventory;
class EnemyPool;
class ItemPool;

class Action {
private:
    Player& player;
    Inventory& inventory;
    EnemyPool& enemyPool;

    ItemPool& weaponPool; // 武器池
    ItemPool& potionPool; // 药剂池
    ItemPool& miscPool;   // 杂货池

    // 三个商店对象
    Army& weaponShop;
    Poison& potionShop;
    Other& miscShop;




public:
    Action(Player& p);

    void showMenu();            // 游戏主菜单

    // 游戏核心功能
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

private:
    void battleEnemy(Enemy& enemy); // 封装战斗流程
    void obtainLoot(Enemy& enemy);  // 战斗奖励分配
};

#endif //RPG_ACTION_H