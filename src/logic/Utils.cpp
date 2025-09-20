//
// Created by lspic on 2025/9/10.
//

#include "Utils.h"
#include <cmath>

// 静态随机引擎
static std::random_device rd;
static std::mt19937 gen(rd());

int Utils::randInt(int min, int max) {
    std::uniform_int_distribution<> dis(min, max);
    return dis(gen);
}

double Utils::randDouble(double min, double max) {
    std::uniform_real_distribution<> dis(min, max);
    return dis(gen);
}

bool Utils::chance(double prob) {
    std::uniform_real_distribution<> dis(0.0, 1.0);
    return dis(gen) < prob;
}
int Utils::levelUpAmount(int level) {
    return static_cast<int>(100*std::pow(level,2)+150);
}