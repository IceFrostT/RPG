#include "src/Occupation/warrior.h"
#include "Enemy.h"
#include "Battle.h"
#include <windows.h>

int main() {
    SetConsoleOutputCP(CP_UTF8);   // 设置输出为 UTF-8
    SetConsoleCP(CP_UTF8);         // 设置输入为 UTF-8（可选）
    Warrior w("Arthas", 100);
    Enemy e;

    Battle battle(w, e);
    battle.start();

    return 0;
}
