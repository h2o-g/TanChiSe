# 🐍 贪吃蛇 (TanChiShe)

一个使用 C++ 编写的经典贪吃蛇控制台游戏。

## 游戏介绍

经典贪吃蛇游戏，玩家通过方向键控制蛇的移动，吃到食物（🔴）增加分数和蛇的长度。撞墙或撞到自己则游戏结束。

## 控制方式

- `W` / `↑` — 向上移动
- `S` / `↓` — 向下移动
- `A` / `←` — 向左移动
- `D` / `→` — 向右移动
- `P` — 暂停 / 继续
- `Q` / `ESC` — 退出游戏

## 编译运行

使用 Visual Studio 2022 打开 `tanchishe.sln`，选择 Debug 或 Release 配置，编译运行即可。

支持 32 位 (x86) 和 64 位 (x64) 平台。

或者使用 MSBuild 命令行：

```bash
msbuild tanchishe.sln /p:Configuration=Debug /p:Platform=x64
```

## 项目结构

```
├── tanchishe.sln              # Visual Studio 解决方案
├── tanchishe/
│   ├── main.cpp               # 程序入口
│   ├── Common.h               # 公共定义（坐标、方向、颜色）
│   ├── ConsoleUtils.cpp/h     # 控制台工具（光标、颜色、绘制）
│   ├── GameObject.cpp/h       # 游戏对象基类
│   ├── Entity.cpp/h           # 实体类（食物）
│   ├── Snake.cpp/h            # 蛇类
│   ├── DataManager.cpp/h      # 数据管理（排行榜）
│   ├── GameManager.cpp/h      # 游戏管理器（状态机、主循环）
│   └── ...
└── .gitignore
```

## 游戏特性

- 🎮 经典贪吃蛇玩法
- 📊 排行榜系统（保存最高分）
- ⏸️ 暂停功能
- 🎨 彩色控制台渲染
- 📐 40×20 游戏地图
