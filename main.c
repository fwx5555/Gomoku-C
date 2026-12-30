#include "game.h"

int main() {
    int board[BOARD_SIZE][BOARD_SIZE];
    char input[20];
    int row = INVALID, col = INVALID;
    int current_player = BLACK;
    JudgeResult res = GAME_CONTINUE;
    int last_row = -1, last_col = -1;

    Board_Init(board);
    printf("操作：输入坐标（如A8），输入quit退出\n");
    Board_Print(board, last_row, last_col);

    while (1) {
        printf("\n%s方落子（示例：A8）：", (current_player == BLACK) ? "黑" : "白");
        fgets(input, sizeof(input), stdin);
        rm_nl(input);

        // 退出游戏
        if (strcmp(input, "quit") == 0) {
            printf("游戏退出！\n");
            break;
        }

        // coord
        if (!Coord_InputToIdx(input, &row, &col)) {
            continue;
        }

        // move
        if (!Move_Do(board, current_player, row, col)) {
            continue;
        }

        // 最后一步
        last_row = row;
        last_col = col;

        // print棋盘
        Board_Print(board, last_row, last_col);

        // judge
        res = Judge_Check(board, row, col, current_player);
        switch (res) {
        case BLACK_WIN:
            printf("恭喜黑方获胜！\n");
            goto game_end;
        case WHITE_WIN:
            printf("恭喜白方获胜！\n");
            goto game_end;
        case BLACK_FOUL:
            printf("白方获胜！\n");
            goto game_end;
        case GAME_DRAW:
            printf("棋盘下满，和局！\n");
            goto game_end;
        case GAME_CONTINUE:
            current_player = (current_player == BLACK) ? WHITE : BLACK;
            break;
        default:
            break;
        }
    }

game_end:
    printf("游戏结束！\n");
    system("pause");
    return 0;
}