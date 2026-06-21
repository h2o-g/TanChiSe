#pragma once


enum class Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT,
    NONE
};

// 坐标结构体
struct Point {
    int x;
    int y;

    // 重载 == 运算符，方便后续判断蛇头是否撞到身体或食物
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};