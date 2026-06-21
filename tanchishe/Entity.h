#pragma once
// Entity.h
#pragma once
#include "GameObject.h"
#include <chrono>


//普通食物类
class Food : public GameObject {
protected:
    int m_scoreValue; // 吃掉这个食物获得的分数

public:
    Food(Point pos);
    virtual ~Food() = default;

    void draw() const override;
    void update() override;

    int getScoreValue() const { return m_scoreValue; }
};


// 奖励食物类（继承自普通食物）
class BonusFood : public Food {
private:
    //：使用 <chrono> 库代替 C 风格的 time()
    std::chrono::steady_clock::time_point m_spawnTime;
    int m_lifeTimeSeconds; // 存活时间（秒）
    bool m_expired;        // 是否已过期

public:
    BonusFood(Point pos, int lifeTime = 5);

    void draw() const override;
    void update() override;

    bool isExpired() const { return m_expired; }
};

// 障碍物类（继承自基类）
class Obstacle : public GameObject {
public:
    Obstacle(Point pos);

    void draw() const override;
    void update() override;
};