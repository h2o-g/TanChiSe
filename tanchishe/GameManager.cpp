#include "GameManager.h"
#include "ConsoleUtils.h"
#include "DataManager.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <algorithm>
#include <cstdlib>

// 引入 Windows API 库
#include <windows.h>
#pragma comment(lib, "imm32.lib")

GameManager::GameManager(int width, int height)
    : m_state(GameState::MENU), m_lastState(GameState::MENU), m_score(0), m_width(width), m_height(height) {
    ConsoleUtils::hideCursor();

    // 强制挂起当前控制台的输入法
    HWND hwnd = GetConsoleWindow();
    ImmAssociateContext(hwnd, NULL);
}

void GameManager::run() {
    while (m_state != GameState::EXIT) {
        processInput();
        update();
        draw();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

void GameManager::processInput() {
    if (!ConsoleUtils::isKeyPressed()) return;

    char key = ConsoleUtils::getInput();

    // 处理菜单和游戏结束界面
    if (m_state == GameState::MENU || m_state == GameState::GAME_OVER) {

        // ==允许按 1 开始/继续，如果在菜单界面按 P 也可以快捷继续
        if (key == '1' || (m_state == GameState::MENU && (key == 'p' || key == 'P'))) {

            // 只有当游戏是结束状态，或者蛇还没生成（首次开局）时，才重置进度
            if (m_state == GameState::GAME_OVER || !m_snake) {
                resetGame();
            }

            m_state = GameState::PLAYING;
        }
        else if (key == '0') {
            m_state = GameState::EXIT;
        }
    }
    // 处理游戏中状态
    else if (m_state == GameState::PLAYING && m_snake) {
        switch (key) {
        case 'w': case 'W': m_snake->setDirection(Direction::UP); break;
        case 's': case 'S': m_snake->setDirection(Direction::DOWN); break;
        case 'a': case 'A': m_snake->setDirection(Direction::LEFT); break;
        case 'd': case 'D': m_snake->setDirection(Direction::RIGHT); break;
        case 'p': case 'P': m_state = GameState::MENU; break; // 暂停回菜单
        }
    }
}

void GameManager::update() {
    if (m_state != GameState::PLAYING) return;

    m_snake->update();

    if (m_snake->checkCollision(m_width, m_height)) {
        m_snake->die();
        DataManager::saveToLeaderboard(m_score); // 死亡时保存分数
        m_state = GameState::GAME_OVER;
        return;
    }

    // 更新所有地图实体，并清理过期的奖励食物
    m_entities.erase(
        std::remove_if(m_entities.begin(), m_entities.end(),
            [](const std::unique_ptr<GameObject>& obj) {
                // 更新实体状态
                obj->update();

    
    if (auto bonus = dynamic_cast<BonusFood*>(obj.get())) {
        if (bonus->isExpired()) {
            //删除前擦除视觉残留
            ConsoleUtils::setCursorPosition(bonus->getPos().x * 2, bonus->getPos().y);
            std::cout << "  ";
            return true; // 确认删除
        }
    }
    return false;
            }
        ),
        m_entities.end()
                );

    Point head = m_snake->getPos();
    bool needSpawnFood = false; 

    for (auto it = m_entities.begin(); it != m_entities.end(); ) {
        if ((*it)->getPos() == head) {
            if (auto food = dynamic_cast<Food*>((*it).get())) {
                m_score += food->getScoreValue();
                m_snake->grow();
                it = m_entities.erase(it);
                needSpawnFood = true;
                continue;
            }
            else if (dynamic_cast<Obstacle*>((*it).get())) {
                m_snake->die();
                DataManager::saveToLeaderboard(m_score); // 死亡时保存分数
                m_state = GameState::GAME_OVER;
                return;
            }
        }
        ++it;
    }

    // 循环结束后再统一添加元素，保证迭代器安全
    if (needSpawnFood) {
        spawnFood();
        if (rand() % 5 == 0) spawnBonusFood();
    }
}

void GameManager::draw() const {
    // 仅在状态切换时执行大清屏
    if (m_state != m_lastState) {
        system("cls");
        m_lastState = m_state;
    }

    ConsoleUtils::setCursorPosition(0, 0);

    if (m_state == GameState::MENU) {
        std::cout << "=== 贪吃蛇大作战 ===\n";
        std::cout << "1. 开始/继续游戏\n";
        std::cout << "0. 退出游戏\n";
        std::cout << "====================\n";

        //图例与游戏说明，直接在控制台输出对应的颜色块
        std::cout << "\n--- 图例与说明 ---\n";
        std::cout << "\033[41m  \033[0m \033[43m  \033[0m : 玩家 (红头黄身)\n";
        std::cout << "\033[42m  \033[0m : 普通食物 (吃掉变长，+10分)\n";
        std::cout << "\033[45m  \033[0m : 奖励食物 (限时出现，+50分)\n";
        std::cout << "\033[47m  \033[0m : 障碍 (撞上立即死亡,游戏失败)\n";
        std::cout << "------------------\n";

        std::cout << "\n--- 历史排行榜 ---\n";
        std::vector<int> scores = DataManager::loadLeaderboard();
        if (scores.empty()) {
            std::cout << "暂无记录，快去创造最高分吧！\n";
        }
        else {
            for (size_t i = 0; i < scores.size(); ++i) {
                std::cout << "Top " << (i + 1) << ": " << scores[i] << " 分\n";
            }
        }
        std::cout << "------------------\n";
        std::cout << "操作说明: W/A/S/D 移动，P 暂停\n";
    }
    else if (m_state == GameState::GAME_OVER) {
        std::cout << "=== 游戏结束 ===\n";
        std::cout << "最终得分: " << m_score << "\n";
        std::cout << "1. 重新开始\n";
        std::cout << "0. 退出游戏\n";
        std::cout << "================\n";
    }
    else if (m_state == GameState::PLAYING) {
        drawBorders();

        ConsoleUtils::setCursorPosition(0, m_height + 1);
        std::cout << "Score: " << m_score << "    ";

        for (const auto& entity : m_entities) {
            entity->draw();
        }
        m_snake->draw(); // 蛇的 draw() 内部现在自带擦除残影功能
    }
}

void GameManager::resetGame() {
    m_score = 0;
    m_snake = std::make_unique<Snake>(Point{ m_width / 2, m_height / 2 });
    m_entities.clear();
    spawnFood();
    spawnObstacle();
    spawnObstacle();
}

void GameManager::spawnFood() {
    int x = rand() % (m_width - 2) + 1;
    int y = rand() % (m_height - 2) + 1;
    m_entities.push_back(std::make_unique<Food>(Point{ x, y }));
}

void GameManager::spawnBonusFood() {
    int x = rand() % (m_width - 2) + 1;
    int y = rand() % (m_height - 2) + 1;
    m_entities.push_back(std::make_unique<BonusFood>(Point{ x, y }));
}

void GameManager::spawnObstacle() {
    int x = rand() % (m_width - 2) + 1;
    int y = rand() % (m_height - 2) + 1;
    m_entities.push_back(std::make_unique<Obstacle>(Point{ x, y }));
}

void GameManager::drawBorders() const {
    // 青色背景代码 \033[46m
    for (int i = 0; i < m_width; ++i) {
        ConsoleUtils::setCursorPosition(i * 2, 0);
        std::cout << "\033[46m  \033[0m";
        ConsoleUtils::setCursorPosition(i * 2, m_height - 1);
        std::cout << "\033[46m  \033[0m";
    }
    for (int i = 0; i < m_height; ++i) {
        ConsoleUtils::setCursorPosition(0, i);
        std::cout << "\033[46m  \033[0m";
        ConsoleUtils::setCursorPosition((m_width - 1) * 2, i);
        std::cout << "\033[46m  \033[0m";
    }
}