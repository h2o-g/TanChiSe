#pragma once
#include "Common.h"
#include "Snake.h"
#include "Entity.h"
#include <vector>
#include <memory>

enum class GameState {
    MENU,
    PLAYING,
    GAME_OVER,
    EXIT
};

class GameManager {
private:
    GameState m_state;
    mutable GameState m_lastState; // 使用 mutable，允许在 const 函数中修改，用于清屏判断
    int m_score;
    int m_width;
    int m_height;

    std::unique_ptr<Snake> m_snake;
    std::vector<std::unique_ptr<GameObject>> m_entities;

public:
    GameManager(int width = 40, int height = 20);
    void run();

private:
    void processInput();
    void update();
    void draw() const;

    void resetGame();
    void spawnFood();
    void spawnBonusFood();
    void spawnObstacle();
    void drawBorders() const;
};