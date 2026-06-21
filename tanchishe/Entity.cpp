#include "Entity.h"
#include "ConsoleUtils.h"
#include <iostream>

// 普通食物实现
Food::Food(Point pos)
    : GameObject(pos, "*"), m_scoreValue(10) {}

void Food::draw() const {
    ConsoleUtils::setCursorPosition(m_pos.x * 2, m_pos.y);
    // 绿底双空格代表普通食物 (\033[42m)
    std::cout << "\033[42m  \033[0m";
}

void Food::update() {
    // 普通食物静止不动，无需更新逻辑
}

// 奖励食物实现
BonusFood::BonusFood(Point pos, int lifeTime)
    : Food(pos), m_lifeTimeSeconds(lifeTime), m_expired(false) {
    m_symbol = "$";
    m_scoreValue = 50; // 奖励分数更高
    // 记录生成时的时间点
    m_spawnTime = std::chrono::steady_clock::now();
}

void BonusFood::draw() const {
    if (m_expired) return;
    ConsoleUtils::setCursorPosition(m_pos.x * 2, m_pos.y);
    // 紫底双空格且闪烁代表奖励食物 (\033[45;5m)
    std::cout << "\033[45;5m  \033[0m";
}

void BonusFood::update() {
    if (m_expired) return;

    // 获取当前时间点
    auto now = std::chrono::steady_clock::now();
    // 计算时间差
    auto duration = std::chrono::duration_cast<std::chrono::seconds>(now - m_spawnTime).count();

    // 如果存活时间超过设定值，标记为过期
    if (duration >= m_lifeTimeSeconds) {
        m_expired = true;
    }
}

// 障碍物实现
Obstacle::Obstacle(Point pos)
    : GameObject(pos, "X") {}

void Obstacle::draw() const {
    ConsoleUtils::setCursorPosition(m_pos.x * 2, m_pos.y);
    // 白底/灰底双空格代表障碍物 (\033[47m)
    std::cout << "\033[47m  \033[0m";
}

void Obstacle::update() {
    // 障碍物静止不动，无需更新
}