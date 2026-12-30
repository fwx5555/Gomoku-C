#ifndef GAME_H
#define GAME_H
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#define BOARD_SIZE 15  // 15×15棋盘
#define EMPTY 0        // 空位置
#define WHITE -1       // 白子
#define BLACK 2        // 黑子
#define INVALID -2     // 无效坐标标记

// 裁判结果
typedef enum {
    GAME_CONTINUE,    // 游戏继续
    BLACK_WIN,        // 黑方赢
    WHITE_WIN,        // 白方赢
    BLACK_FOUL,       // 黑方犯规
    GAME_DRAW,        // 和局
    GAME_QUIT         // 玩家退出
} JudgeResult;

// board模块
void Board_Init(int board[BOARD_SIZE][BOARD_SIZE]);
void Board_Print(int board[BOARD_SIZE][BOARD_SIZE], int last_row, int last_col);

// coord
void rm_nl(char* str);
bool Coord_InputToIdx(char input[], int* row, int* col);
void Coord_IdxToStr(int row, int col, char output[]);

// move,落子
bool Move_Do(int board[BOARD_SIZE][BOARD_SIZE], int p, int row, int col);

//judge
JudgeResult Judge_Check(int board[BOARD_SIZE][BOARD_SIZE], int row, int col, int p);
bool Judge_IsFive(int board[BOARD_SIZE][BOARD_SIZE], int row, int col, int p);
bool Judge_IsLong(int board[BOARD_SIZE][BOARD_SIZE], int row, int col, int p);
int Judge_CountLiveThree(int board[BOARD_SIZE][BOARD_SIZE], int row, int col, int p);
int Judge_CountFour(int board[BOARD_SIZE][BOARD_SIZE], int row, int col, int p);
bool IsBoardFull(int board[BOARD_SIZE][BOARD_SIZE]);
#endif