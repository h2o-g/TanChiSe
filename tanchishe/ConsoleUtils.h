#pragma once
// ConsoleUtils.h
#pragma once

class ConsoleUtils {
public:
    // 隐藏光标，避免画面刷新时一闪一闪
    static void hideCursor();

    // 将光标移动到控制台指定位置，实现局部刷新
    static void setCursorPosition(int x, int y);

    // 非阻塞检测键盘是否有输入
    static bool isKeyPressed();

    // 获取按下的键值
    static char getInput();
};