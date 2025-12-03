#include "Battle.h"
#include "Player.h"
#include <iostream>
#include <limits>
#include <algorithm>
#include "Inventory.h"
#include "Texas.h"

Battle::Battle(Player &p, std::vector<std::unique_ptr<Enemy> > initialEnemies)
    : player(p), enemies(std::move(initialEnemies)), turn(1) {
}

Battle::Battle(Player &p, Enemy &e)
    : player(p), turn(1) {
    enemies.push_back(std::make_unique<Enemy>(e));
}

int defeatedCount = 0;

bool Battle::isOver() const {
    if (player.getHP() <= 0) return true;
    bool allDead = true;
    for (const auto &e: enemies) {
        if (!e->isDead()) {
            allDead = false;
            break;
        }
    }
    return allDead;
}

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
    } else {
        std::cout << "所有敌人被击败，战斗胜利！" << std::endl;
        player.gainExp(200 * defeatedCount); // ✅ 经验基于击杀数量
    }
}

void Battle::playerTurn() {
    std::cout << "\n===== 玩家回合 =====\n";
    player.display();

    std::cout << "敌人列表:\n";
    for (size_t i = 0; i < enemies.size(); ++i) {
        std::cout << i + 1 << ". ";
        enemies[i]->display();
    }

    auto handleDefeat = [&](size_t index) {
        if (!enemies[index]->isDead()) return;
        std::cout << enemies[index]->getName() << " 被击败！\n";
        for (auto &item: enemies[index]->getDeathDrop()) {
            player.getInventory().addItem(item);
            std::cout << "掉落了 " << item.getName() << "！\n";
        }
        defeatedCount++;
    };

    std::cout << "选择操作:\n1. 攻击\n2. 治疗(+20HP)\n3. 德州扑克决斗（对目标造成/承受=底池伤害；All-in 翻倍）\n4. 施放技能/法术(消耗MP)\n> ";
    int choice;
    std::cin >> choice;

    if (!std::cin) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        choice = 1;
    }

    if (choice == 1) {
        std::cout << "选择攻击目标编号: ";
        int targetIndex;
        std::cin >> targetIndex;
        if (targetIndex < 1 || targetIndex > (int) enemies.size()) targetIndex = 1;

        player.attack(*enemies[targetIndex - 1]);
        handleDefeat(static_cast<size_t>(targetIndex - 1));
    } else if (choice == 2) {
        player.changeHeal(20);
        std::cout << player.getName() << " 恢复了 20 点 HP！" << std::endl;
    } else if (choice == 3) {
        std::cout << "选择德州扑克对战目标编号: ";
        int targetIndex;
        std::cin >> targetIndex;
        if (targetIndex < 1 || targetIndex > (int) enemies.size()) targetIndex = 1;
        Enemy &target = *enemies[targetIndex - 1];

        std::cout << "\n=== 德州扑克决斗开始（盲注10/20，单手） ===\n";
        int playerChips = std::max(1, player.getHP());
        int enemyChips  = std::max(1, target.getHP());
        TexasDuelResult duel = runTexasDuelOneHand(playerChips, enemyChips);

        int baseDamage = std::min(duel.pot, target.getHP());
        int damage = baseDamage * (duel.playerAllIn ? 2 : 1);
        if (damage <= 0) damage = 1;

        if (duel.playerWon) {
            std::cout << "你赢下底池 " << duel.pot
                    << " ，对 " << target.getName()
                    << " 造成 " << damage << " 点伤害！\n";
            target.takeDamage(damage);

            if (target.isDead()) {
                std::cout << target.getName() << " 被击败！\n";
                for (auto &item: target.getDeathDrop()) {
                    player.getInventory().addItem(item);
                    std::cout << "掉落了 " << item.getName() << "！\n";
                }
                defeatedCount++;
            }
        } else {
            int selfBase = std::min(duel.pot, player.getHP());
            int selfDamage = selfBase * (duel.playerAllIn ? 2 : 1);
            if (selfDamage <= 0) selfDamage = 1;
            std::cout << "你被击败！承受 " << selfDamage << " 点伤害！\n";
            player.changeHeal(-selfDamage);
        }
    } else if (choice == 4) {
        std::cout << "选择施法目标编号: ";
        int targetIndex;
        std::cin >> targetIndex;
        if (targetIndex < 1 || targetIndex > (int) enemies.size()) targetIndex = 1;
        int dealt = player.castSpell(*enemies[targetIndex - 1]);
        if (dealt > 0) {
            handleDefeat(static_cast<size_t>(targetIndex - 1));
        }
    } else {
        std::cout << "输入无效，默认攻击第一个敌人！" << std::endl;
        player.attack(*enemies[0]);
        handleDefeat(0);
    }

    // ✅ 攻击回合结束后清理死亡敌人
    enemies.erase(std::remove_if(enemies.begin(), enemies.end(),
                                 [](const std::unique_ptr<Enemy> &e) { return e->isDead(); }),
                  enemies.end());
}

void Battle::enemyTurn() {
    std::cout << "\n===== 敌人回合 =====\n";

    for (size_t i = 0; i < enemies.size(); ++i) {
        auto &enemy = enemies[i];
        if (enemy->isDead()) continue;

        std::cout << enemy->getName() << " 的行动:\n";
        enemy->takeAction(player, enemies);

        std::cout << "玩家剩余 HP: " << player.getHP() << "\n";
    }

    // ✅ 敌人回合结束后清理死亡敌人（以防技能自杀等情况）
    enemies.erase(std::remove_if(enemies.begin(), enemies.end(),
                                 [](const std::unique_ptr<Enemy> &e) { return e->isDead(); }),
                  enemies.end());
}
