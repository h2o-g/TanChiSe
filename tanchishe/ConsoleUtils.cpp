// ConsoleUtils.cpp
#include "ConsoleUtils.h"
#include <windows.h>
#include <conio.h>

void ConsoleUtils::hideCursor() {
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);

    // 隐藏光标
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(consoleHandle, &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(consoleHandle, &cursorInfo);

    // 开启虚拟终端处理，以支持 ANSI 彩色背景代码
    DWORD dwMode = 0;
    GetConsoleMode(consoleHandle, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(consoleHandle, dwMode);
}

void ConsoleUtils::setCursorPosition(int x, int y) {
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD coord;
    
    coord.X = static_cast<short>(x);
    coord.Y = static_cast<short>(y);
    SetConsoleCursorPosition(consoleHandle, coord);
}

bool ConsoleUtils::isKeyPressed() {
    return _kbhit() != 0;
}

char ConsoleUtils::getInput() {
    return static_cast<char>(_getch());
}