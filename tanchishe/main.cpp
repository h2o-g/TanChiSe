// main.cpp
#include "GameManager.h"
#include <ctime>
#include <cstdlib>

int main() {
    // 初始化随机数种子
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    // 实例化游戏引擎，传入地图宽 40，高 20
    GameManager game(40, 20);

    // 启动游戏主循环
    game.run();

    return 0;
}