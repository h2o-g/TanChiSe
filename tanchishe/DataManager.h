// DataManager.h
#pragma once
#include <vector>
#include <string>

class DataManager {
private:
    // 使用 const std::string 代替 #define 宏定义文件路径，更安全
    static const std::string LEADERBOARD_FILE;

public:
    // 读取排行榜（返回前 5 名的分数）
    static std::vector<int> loadLeaderboard();

    // 保存新分数到排行榜
    static void saveToLeaderboard(int score);
};