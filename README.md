# 控制台五子棋

中国科学院大学（UCAS） · 2024 级 · 2024–2025 学年（大一） · C 语言课程中期项目

[原始项目说明（PDF）](README.pdf)

两名玩家在 15×15 的棋盘上轮流落子，黑先白后。程序显示最近一次落子的位置，并对胜负、平局及黑方长连、双三、双四等禁手进行判定。

## 编译与运行

在 Windows PowerShell 中使用 GCC，源码以 UTF-8 保存。

```powershell
chcp 65001
gcc -std=c11 main.c board.c coord.c move.c judge.c -o gobang.exe
./gobang.exe
```

每回合输入一个坐标，例如 A8，按回车确认。列从 A 到 O，行从 1 到 15。输入 quit 退出。

试一局：依次输入 A1、B1、A2、B2、A3、B3、A4、B4、A5，黑方在 A 列连成五子。

## 源码

[main.c](main.c) 管理对局流程，[board.c](board.c) 绘制棋盘，[coord.c](coord.c) 解析坐标，[move.c](move.c) 处理落子，[judge.c](judge.c) 判定结果。[game.h](game.h) 集中定义棋盘常量和函数接口。
