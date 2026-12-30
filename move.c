#include "game.h"

// 执行落子
bool Move_Do(int board[BOARD_SIZE][BOARD_SIZE], int p, int row, int col) {
    // 越界
    if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE) {
        printf("错误：坐标超出棋盘范围！\n");
        return false;
    }

    // 重复落子
    if (board[row][col] != EMPTY) {
        char coord[20];
        Coord_IdxToStr(row, col, coord);
        printf("错误：%s位置已有棋子！\n", coord);
        return false;
    }

    board[row][col] = p;
    return true;
}