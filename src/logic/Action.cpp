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

Action::Action(Player& p) : player(p) {}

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

void Action::viewAttributes() {
    player.display();
}

void Action::rest() {
    int healAmount = player.getMaxHP() / 2;
    player.changeHeal(healAmount);
    std::cout << "休息完成，恢复 " << healAmount << " 点HP。\n";
}

void Action::encounterRandomEnemy() {
    // 从敌人池随机获取一个普通敌人
    Enemy enemy = enemyPool.getRandomNormal();
    Battle battle(player, enemy);
    battle.start();
}


void Action::challengeDungeon() {
    std::vector<Enemy> dungeonEnemies;
    // 副本挑战随机生成3个普通/精英敌人
    for (int i = 0; i < 3; i++) {
        // 30%概率生成精英
        if (Utils::chance(0.3)) {
            dungeonEnemies.push_back(enemyPool.getRandomElite());
        } else {
            dungeonEnemies.push_back(enemyPool.getRandomNormal());
        }
    }

    // 逐个战斗
    for (Enemy& e : dungeonEnemies) {
        Battle battle(player, e);
        battle.start();
        if (player.getHP() <= 0) {
            std::cout << "玩家在副本中阵亡！\n";
            return;
        }
    }

    std::cout << "副本挑战完成！\n";
}


void Action::manageEquipment() {
    std::cout << "装备界面（TODO: 实现装备操作）\n";
}

void Action::manageSkills() {
    std::cout << "技能界面（TODO: 实现技能学习和使用）\n";
}

void Action::shopInterface() {
    shop.showItems();
    int choice;
    std::cout << "输入购买编号: ";
    std::cin >> choice;
    shop.buyItem(player, choice);
}

void Action::randomEvent() {
    std::cout << "随机事件触发！（TODO: 添加剧情/陷阱/奖励）\n";
}

void Action::challengeFinalBoss() {
    Enemy boss = enemyPool.getBoss(); // 默认第一个Boss
    Battle battle(player, boss);
    battle.start();
}


void Action::lottery() {
    std::cout << "抽奖系统（TODO: 实现随机奖励逻辑）\n";
}
