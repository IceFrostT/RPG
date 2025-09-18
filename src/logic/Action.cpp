//
// Created by lspic on 2025/9/17.
//

#include <iostream>
#include <vector>
#include "Player.h"
#include "Enemy.h"
#include "Battle.h"
#include "../Shop/Shop.h"
#include "Action.h"

// Action.cpp
Action::Action(Player& p)
    : player(p),
      weaponShop(weaponPool.getWeapons()),
      potionShop(potionPool.getPotions()),
      miscShop(miscPool.getOthers())
{
    // 可以在这里向weaponPool、potionPool、itemPool添加初始物品
}


void Action::showMenu() {
    int choice;
    do {
        std::cout << "\n=== 自由探索菜单 ===\n";
        std::cout << "1. 查看属性\n";
        std::cout << "2. 休息\n";
        std::cout << "3. 遭遇随机敌人\n";
        std::cout << "4. 挑战副本\n";
        std::cout << "5. 装备界面\n";
        std::cout << "6. 技能界面\n";
        std::cout << "7. 商店\n";
        std::cout << "8. 随机事件\n";
        std::cout << "9. 挑战最终Boss\n";
        std::cout << "10. 抽奖\n";
        std::cout << "0. 退出游戏\n";

        std::cout << "请输入你的选择: ";
        std::cin >> choice;

        // 确认选择
        int confirm;
        std::cout << "你输入的选项是：" << choice << "。确认请按1，否则按其他键重新输入: ";
        std::cin >> confirm;

        if (confirm != 1) {
            std::cout << "重新输入选项。\n";
            continue; // 重新进入循环
        }

        switch(choice) {
            case 1: viewAttributes(); break;
            case 2: rest(); break;
            case 3: encounterRandomEnemy(); break;
            case 4: challengeDungeon(); break;
            case 5: manageEquipment(); break;
            case 6: manageSkills(); break;
            case 7: shopInterface(); break;
            case 8: randomEvent(); break;
            case 9: challengeFinalBoss(); break;
            case 10: lottery(); break;
            case 0: std::cout << "退出游戏\n"; break;
            default: std::cout << "无效选择，请重新输入\n";
        }

    } while (choice != 0);

}

// 展示玩家属性
void Action::viewAttributes() {
    player.display();
    inventory.showInventory();
}

// 休息恢复HP/MP
void Action::rest() {
    int heal = player.getMaxHP() / 2;
    int restoreMP = player.getMP() / 2;
    player.changeHeal(heal);
    std::cout << "休息后恢复 " << heal << " HP 和 " << restoreMP << " MP\n";
}

// 遭遇随机敌人
void Action::encounterRandomEnemy() {
    Enemy enemy = enemyPool.getRandomNormal();
    std::cout << "你遇到了敌人：";
    enemy.display();
    battleEnemy(enemy);
}

// 挑战副本（多波敌人）
void Action::challengeDungeon() {
    std::cout << "进入副本！\n";
    for(int i=0;i<3;i++){
        Enemy enemy = enemyPool.getRandomElite();
        std::cout << "第 " << i+1 << " 波敌人出现：";
        enemy.display();
        battleEnemy(enemy);
        if(player.getHP() <= 0){
            std::cout << "你在副本中死亡！\n";
            return;
        }
    }
    std::cout << "成功完成副本！\n";
}

// 管理装备
void Action::manageEquipment() {
    std::cout << "打开背包...\n";
    inventory.showInventory();
}

// 管理技能
void Action::manageSkills() {
    std::cout << "技能界面\n";
    // Mage 可以castSpell等
}

void Action::shopInterface() {
    int shopChoice;
    do {
        std::cout << "1. 武器商店 2. 药剂商店 3. 杂货商店 0. 退出\n";
        std::cin >> shopChoice;

        Shop* currentShop = nullptr;
        switch(shopChoice) {
            case 1: currentShop = &weaponShop; break;
            case 2: currentShop = &potionShop; break;
            case 3: currentShop = &miscShop; break;
            case 0: return;
            default: std::cout << "无效选择\n"; continue;
        }

        currentShop->enterShop(player, inventory);
    } while (shopChoice != 0);
}




// 随机事件
void Action::randomEvent() {
    double r = Utils::randDouble(0.0,1.0);
    if(r < 0.5){
        std::cout << "触发随机事件：获得金币50\n";
        player.addGold(50);
    } else {
        std::cout << "触发随机事件：遭遇陷阱，损失20 HP\n";
        player.changeHeal(-20);
    }
}

// 挑战最终Boss
void Action::challengeFinalBoss() {
    Enemy boss = enemyPool.getBoss();
    std::cout << "最终Boss出现：";
    boss.display();
    battleEnemy(boss);
}

// 抽奖
void Action::lottery() {
    std::cout << "抽奖系统！\n";
    int r = Utils::randInt(1,100);
    if(r <= 10){
        std::cout << "获得稀有物品！\n";
    } else {
        std::cout << "获得普通物品！\n";
    }
}

// 封装战斗流程
void Action::battleEnemy(Enemy& enemy){
    Battle battle(player, enemy);
    battle.start();
    if(enemy.getHP() <= 0){
        obtainLoot(enemy);
    }
}

// 掉落奖励分配
void Action::obtainLoot(Enemy& enemy){
    int gold = enemy.getGoldDrop();
    player.addGold(gold);
    std::cout << "获得金币：" << gold << "\n";

    const auto& drops = enemy.getDeathDrop();
    for(const auto& item: drops){
        inventory.addItem(item);
        std::cout << "获得物品：" << item.getName() << "\n";
    }
}