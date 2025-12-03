#ifndef RPG_ACTION_H
#define RPG_ACTION_H

#include "../Player/Player.h"
#include "../Enemy/Enemy.h"
#include "Inventory.h"
#include "ItemPool.h"
#include "EnemyPool.h"
#include "Shop.h"
#include "RelicPool.h"

class Action {
private:
    Player& player;
    Inventory& inventory;
    EnemyPool enemyPool;
    
    WeaponPool weaponPool;
    PotionPool potionPool;
    ArmorPool armorPool;
    MiscPool miscPool;

    WeaponShop weaponShop;
    PotionShop potionShop;
    ArmorShop armorShop;
    MiscShop miscShop;

    RelicPool relicPool;

public:
    Action(Player& p, Inventory& inv);
    
    void showMenu();
    
    // Core game functions
    void viewAttributes();
    void rest();
    void encounterRandomEnemy();
    void challengeDungeon();
    void manageEquipment();
    // void manageSkills();
    void manageRelicExchange(Player& player, Inventory& inventory,const RelicPool& relicPool);// 遗物兑换(暂时关闭技能）
    void shopInterface();
    void randomEvent();
    void challengeFinalBoss();
    void lottery();
    void smallGame();

private:
    void battleEnemy(Enemy& enemy);
    void obtainLoot(Enemy& enemy);
};

#endif //RPG_ACTION_H
