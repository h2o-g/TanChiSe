#pragma once
#include "GameObject.h"
#include <vector>

class Snake : public GameObject {
private:
    std::vector<Point> m_body;
    Direction m_dir;
    bool m_alive;
    Point m_lastTail; // 记录上一帧的尾巴位置，用于局部擦除

public:
    Snake(Point startPos);

    void draw() const override;
    void update() override;

    void setDirection(Direction dir);
    void grow();
    bool isAlive() const;
    void die();
    bool checkCollision(int mapWidth, int mapHeight) const;

    const std::vector<Point>& getBody() const;
};