//
// Created by lspic on 2025/9/10.
//

#include "Battle.h"
#include "Player.h"
#include "Enemy.h"
#include <iostream>
#include <limits>

Battle::Battle(Player& p, Enemy& e) : player(p), enemy(e), turn(1) {}



void Battle::start() {
    std::cout << "战斗开始！" << std::endl;
    while (!isOver()) {
        std::cout << "\n--- 第 " << turn << " 回合 ---\n";
        playerTurn();
        if (isOver()) break;
        enemyTurn();
        turn++;
    }

    if (player.getHP() <= 0) {
        std::cout << "玩家阵亡，战斗失败！" << std::endl;
    } else if (enemy.getHP() <= 0) {
        std::cout << "敌人被击败，战斗胜利！" << std::endl;
        player.gainExp(200); // 击败敌人奖励经验
    }
}

void Battle::playerTurn() {
    std::cout << "\n===== 玩家回合 =====\n";
    player.display();
    enemy.display();

    std::cout << "选择操作:\n1. 攻击\n2. 治疗(+20HP)\n> ";
    int choice;
    std::cin >> choice;

    if (!std::cin) { // 输入防御
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        choice = 1;
    }

    if (choice == 1) {
        player.attack(enemy);
    } else if (choice == 2) {
        player.changeHeal(20);
        std::cout << player.getName() << " 恢复了 20 点 HP！" << std::endl;
    } else {
        std::cout << "输入无效，默认攻击！" << std::endl;
        player.attack(enemy);
    }
}

void Battle::enemyTurn() {
    std::cout << "\n===== 敌人回合 =====\n";
    int dmg = enemy.getDamage();
    player.takeDamage(dmg);
}

bool Battle::isOver() const {
    return player.getHP() <= 0 || enemy.getHP() <= 0;
}
