//
// Created by lspic on 2025/9/10.
//

#include "Utils.h"
#include <cmath>

int Utils::levelUp_amount(int level) {
    return static_cast<int>(100*std::pow(level,2));
}