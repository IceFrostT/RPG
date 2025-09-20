#ifndef RPG_ACTION_H
#define RPG_ACTION_H

#include "../Player/Player.h"
#include "../Enemy/Enemy.h"
#include "Inventory.h"
#include "ItemPool.h"
#include "EnemyPool.h"
#include "Shop.h"

class Action {
private:
    Player& player;
    Inventory& inventory;
    EnemyPool enemyPool;
    
    WeaponPool weaponPool;
    PotionPool potionPool;
    MiscPool miscPool;
    
    WeaponShop weaponShop;
    PotionShop potionShop;
    MiscShop miscShop;

public:
    Action(Player& p, Inventory& inv);
    
    void showMenu();
    
    // Core game functions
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
    void battleEnemy(Enemy& enemy);
    void obtainLoot(Enemy& enemy);
};

#endif //RPG_ACTION_H
