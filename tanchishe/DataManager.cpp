// DataManager.cpp
#include "DataManager.h"
#include <fstream>
#include <algorithm> // 包含 std::sort

const std::string DataManager::LEADERBOARD_FILE = "leaderboard.txt";

std::vector<int> DataManager::loadLeaderboard() {
    std::vector<int> scores;

    std::ifstream file(LEADERBOARD_FILE);
    if (!file.is_open()) {
        return scores; // 如果文件不存在（首次运行），直接返回空容器
    }

    int score;
    while (file >> score) {
        scores.push_back(score);
    }


    std::sort(scores.begin(), scores.end(), [](int a, int b) {
        return a > b;
        });

    // 只保留前 5 名
    if (scores.size() > 5) {
        scores.resize(5);
    }

    return scores;
}

void DataManager::saveToLeaderboard(int score) {
    if (score <= 0) return; // 0分不具有记录价值

    // 先读取现有榜单
    std::vector<int> scores = loadLeaderboard();

    //加入新分数
    scores.push_back(score);

    // 再次排序
    std::sort(scores.begin(), scores.end(), std::greater<int>());

    // 截断保留前 5
    if (scores.size() > 5) {
        scores.resize(5);
    }

    //覆写回文件
    std::ofstream file(LEADERBOARD_FILE, std::ios::trunc);
    for (const auto& s : scores) {
        file << s << "\n";
    }
}