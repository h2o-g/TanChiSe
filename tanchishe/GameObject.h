#pragma once
// GameObject.h
#pragma once
#include "Common.h"
#include <string>

class GameObject {
protected:
    Point m_pos;            // 物体坐标
    std::string m_symbol;   // 显示符号

public:
    // 构造函数：利用初始化列表进行赋值
    GameObject(Point pos, std::string symbol) : m_pos(pos), m_symbol(symbol) {}

    // 虚析构函数使用 = default
    virtual ~GameObject() = default;

    // 纯虚函数，要求所有派生类必须重写
    virtual void draw() const = 0;  // const 表示绘制操作不应改变对象状态
    virtual void update() = 0;

    // Getter 方法
    Point getPos() const { return m_pos; }
};