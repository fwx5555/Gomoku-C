#include "game.h"

// 初始化棋盘
void Board_Init(int board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}
void Board_Print(int board[BOARD_SIZE][BOARD_SIZE], int last_row, int last_col) {
    system("cls"); // Windows清屏

    // 打印棋盘
    for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        printf("%2d ", i + 1);

        for (int j = 0; j < BOARD_SIZE; j++) {
            if (i == last_row && j == last_col) {
                if (board[i][j] == BLACK) {
                    printf("▲ "); // 黑棋最后一步
                }
                else if (board[i][j] == WHITE) {
                    printf("△ "); // 白棋最后一步
                }
                else {
                    printf("＋ ");
                }
            }
            else if (board[i][j] == BLACK) {
                printf("● ");
            }
            else if (board[i][j] == WHITE) {
                printf("○ ");
            }
            else {
                if (i == BOARD_SIZE - 1 && j == 0)      printf("┌  ");
                else if (i == BOARD_SIZE - 1 && j == BOARD_SIZE - 1) printf("┐  ");
                else if (i == 0 && j == 0)              printf("└  ");
                else if (i == 0 && j == BOARD_SIZE - 1) printf("┘  ");
                else if (i == BOARD_SIZE - 1)           printf("┬  ");
                else if (i == 0)                        printf("┴  ");
                else if (j == 0)                        printf("├  ");
                else if (j == BOARD_SIZE - 1)           printf("┤  ");
                else                                    printf("┼  "); 
            }
        }
        printf("\n"); // 换行
    }

    printf("    "); 
    for (int j = 0; j < BOARD_SIZE; j++) {
        printf("%c  ", 'A' + j);
    }
    printf("\n");
}
