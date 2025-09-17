//
// Created by lspic on 2025/9/10.
//

#ifndef RPG_UTILS_H
#define RPG_UTILS_H

#include <random>

class Utils {
public:
    // 获取范围内的随机整数 [min, max]
    static int randInt(int min, int max);

    // 获取范围内的随机浮点数 [min, max)
    static double randDouble(double min, double max);

    // 返回概率事件是否触发，prob为0~1
    static bool chance(double prob);

    // 等级升级经验需求
    static int levelUp_amount(int level);
};

#endif //RPG_UTILS_H
