#include "Snake.h"
#include "ConsoleUtils.h"
#include <iostream>

Snake::Snake(Point startPos)
    : GameObject(startPos, "O"), m_dir(Direction::RIGHT), m_alive(true), m_lastTail({ -1, -1 }) {

    m_body.push_back(startPos);
    m_body.push_back({ startPos.x - 1, startPos.y });
    m_body.push_back({ startPos.x - 2, startPos.y });
}

void Snake::draw() const {
    // 只擦除上一帧的尾巴位置
    if (m_lastTail.x != -1 && m_lastTail.y != -1) {
        ConsoleUtils::setCursorPosition(m_lastTail.x * 2, m_lastTail.y);
        std::cout << "  ";
    }

    bool isHead = true;
    for (const auto& segment : m_body) {
        ConsoleUtils::setCursorPosition(segment.x * 2, segment.y);
        if (isHead) {
            // 红底双空格代表蛇头 (\033[41m)
            std::cout << "\033[41m  \033[0m";
            isHead = false;
        }
        else {
            // 黄底双空格代表蛇身 (\033[43m)
            std::cout << "\033[43m  \033[0m";
        }
    }
}

void Snake::update() {
    if (!m_alive || m_dir == Direction::NONE) return;

    Point newHead = m_body.front();

    switch (m_dir) {
    case Direction::UP:    newHead.y -= 1; break;
    case Direction::DOWN:  newHead.y += 1; break;
    case Direction::LEFT:  newHead.x -= 1; break;
    case Direction::RIGHT: newHead.x += 1; break;
    default: break;
    }

    // 在移动身体之前，记录下当前的尾巴位置
    m_lastTail = m_body.back();

    m_body.insert(m_body.begin(), newHead);
    m_body.pop_back();

    m_pos = m_body.front();
}

void Snake::setDirection(Direction dir) {
    if ((m_dir == Direction::UP && dir == Direction::DOWN) ||
        (m_dir == Direction::DOWN && dir == Direction::UP) ||
        (m_dir == Direction::LEFT && dir == Direction::RIGHT) ||
        (m_dir == Direction::RIGHT && dir == Direction::LEFT)) {
        return;
    }
    m_dir = dir;
}

void Snake::grow() {
    m_body.push_back(m_body.back());
}

bool Snake::isAlive() const {
    return m_alive;
}

void Snake::die() {
    m_alive = false;
}

bool Snake::checkCollision(int mapWidth, int mapHeight) const {
    const Point& head = m_body.front();

    if (head.x <= 0 || head.x >= mapWidth - 1 || head.y <= 0 || head.y >= mapHeight - 1) {
        return true;
    }

    for (size_t i = 1; i < m_body.size(); ++i) {
        if (head == m_body[i]) {
            return true;
        }
    }

    return false;
}

const std::vector<Point>& Snake::getBody() const {
    return m_body;
}