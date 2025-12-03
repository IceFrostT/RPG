#ifndef TEXAS_H
#define TEXAS_H
#pragma once

// 轻量公开接口：与 Texas.cpp 完全匹配
// 用途：
// 1) 主菜单小游戏：runTexasMiniGame()
// 2) 战斗联动单手决斗：runTexasDuelOneHand() -> TexasDuelResult

// 单手德扑决斗结果（给 Battle 用来换算伤害）
struct TexasDuelResult {
    bool playerWon{false};   // 玩家是否赢下此手
    int  pot{0};             // 底池大小（作为伤害基数）
    bool playerAllIn{false}; // 玩家是否在此手做过 All-in（用于伤害翻倍）
};

// 自由玩多手的德州扑克小游戏（循环进行，直到玩家退出）
void runTexasMiniGame();

// 一次性“单手决斗”入口：只打一手，结束立即返回结果
// 可自定义双方初始筹码（默认 1000/1000）以便与外部血量联动
TexasDuelResult runTexasDuelOneHand(int playerChips = 1000, int enemyChips = 1000);

// 自博弈强化学习训练入口（命令行可直接调用以更新策略权重）
void runTexasSelfPlayTraining(int episodes = 10, int handsPerEpisode = 80);


#endif // TEXAS_H
