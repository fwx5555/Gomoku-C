#include "game.h"

// 辅助函数：获取指定位置棋子（越界返回空）
static int get_piece(int board[BOARD_SIZE][BOARD_SIZE], int row, int col) {
    if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE) {
        return EMPTY;
    }
    return board[row][col];
}

// 辅助函数：统计某方向连续同色棋子数
static int count_continuous(int board[BOARD_SIZE][BOARD_SIZE], int row, int col, int p, int dr, int dc) {
    int count = 0;
    // 正向
    int r = row + dr;
    int c = col + dc;
    while (get_piece(board, r, c) == p) {
        count++;
        r += dr;
        c += dc;
    }
    // 反向
    r = row - dr;
    c = col - dc;
    while (get_piece(board, r, c) == p) {
        count++;
        r -= dr;
        c -= dc;
    }
    return count;
}

// 检查五子连珠（获胜条件）
bool Judge_IsFive(int board[BOARD_SIZE][BOARD_SIZE], int row, int col, int p) {
    int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} }; // 横、竖、斜1、斜2
    for (int d = 0; d < 4; d++) {
        int cnt = count_continuous(board, row, col, p, dirs[d][0], dirs[d][1]);
        if (cnt + 1 >= 5) { // 自身+两边连续数 >=5
            return true;
        }
    }
    return false;
}

// 检查长连禁手（黑棋6子及以上连续）
bool Judge_IsLong(int board[BOARD_SIZE][BOARD_SIZE], int row, int col, int p) {
    int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };
    for (int d = 0; d < 4; d++) {
        int cnt = count_continuous(board, row, col, p, dirs[d][0], dirs[d][1]);
        if (cnt + 1 >= 6) { // 自身+两边连续数 >=6
            return true;
        }
    }
    return false;
}

// 检查活三（简化版：仅判断连活三，两端为空）
static bool is_live_three(int board[BOARD_SIZE][BOARD_SIZE], int row, int col, int p, int dr, int dc) {
    int left = 0, right = 0;
    // 正向统计同色棋子
    int r = row + dr;
    int c = col + dc;
    while (get_piece(board, r, c) == p) {
        right++;
        r += dr;
        c += dc;
    }
    // 反向统计同色棋子
    r = row - dr;
    c = col - dc;
    while (get_piece(board, r, c) == p) {
        left++;
        r -= dr;
        c -= dc;
    }
    // 活三：总长度=3，且两端为空
    if (left + right + 1 != 3) return false;
    // 检查两端是否为空（不越界）
    int end1_r = row - dr * (left + 1);
    int end1_c = col - dc * (left + 1);
    int end2_r = row + dr * (right + 1);
    int end2_c = col + dc * (right + 1);
    if (end1_r < 0 || end1_r >= BOARD_SIZE || end1_c < 0 || end1_c >= BOARD_SIZE) return false;
    if (end2_r < 0 || end2_r >= BOARD_SIZE || end2_c < 0 || end2_c >= BOARD_SIZE) return false;
    if (get_piece(board, end1_r, end1_c) != EMPTY || get_piece(board, end2_r, end2_c) != EMPTY) return false;
    return true;
}

// 统计活三数量（仅连活三）
int Judge_CountLiveThree(int board[BOARD_SIZE][BOARD_SIZE], int row, int col, int p) {
    int count = 0;
    int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };
    bool counted[4] = { false }; // 避免重复统计（如横和竖方向不重复）
    for (int d = 0; d < 4; d++) {
        if (counted[d]) continue;
        if (is_live_three(board, row, col, p, dirs[d][0], dirs[d][1])) {
            count++;
            counted[d] = true;
        }
    }
    return count;
}

// 检查四（活四/冲四，简化版：总长度=4）
static bool is_four(int board[BOARD_SIZE][BOARD_SIZE], int row, int col, int p, int dr, int dc) {
    int left = 0, right = 0;
    // 正向统计同色棋子
    int r = row + dr;
    int c = col + dc;
    while (get_piece(board, r, c) == p) {
        right++;
        r += dr;
        c += dc;
    }
    // 反向统计同色棋子
    r = row - dr;
    c = col - dc;
    while (get_piece(board, r, c) == p) {
        left++;
        r -= dr;
        c -= dc;
    }
    // 四：总长度=4
    return (left + right + 1 == 4);
}

// 统计四的数量（活四+冲四）
int Judge_CountFour(int board[BOARD_SIZE][BOARD_SIZE], int row, int col, int p) {
    int count = 0;
    int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };
    for (int d = 0; d < 4; d++) {
        if (is_four(board, row, col, p, dirs[d][0], dirs[d][1])) {
            count++;
        }
    }
    return count;
}

// 检查棋盘是否下满
bool IsBoardFull(int board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == EMPTY) {
                return false;
            }
        }
    }
    return true;
}

// 总裁判函数（仅基础禁手）
 JudgeResult Judge_Check(int board[BOARD_SIZE][BOARD_SIZE], int row, int col, int p) {
    // 黑棋先检查禁手（包括长连），再检查是否五子胜
    if (p == BLACK) {
        // 1. 长连禁手（落子后形成6个及以上连续）
        if (Judge_IsLong(board, row, col, p)) {
            printf("黑棋长连禁手！\n");
            return BLACK_FOUL;
        }

        // 2. 三三禁手
        int live_three = Judge_CountLiveThree(board, row, col, p);
        if (live_three >= 2) {
            printf("黑棋禁手：三三禁手，活三数量%d\n", live_three);
            return BLACK_FOUL;
        }

        // 3. 四四禁手
        int four = Judge_CountFour(board, row, col, p);
        if (four >= 2) {
            printf("黑棋禁手：四四禁手，冲四数量%d\n", four);
            return BLACK_FOUL;
        }

        // 黑棋禁手检查完毕后，再判断是否五子胜
        if (Judge_IsFive(board, row, col, p)) {
            return BLACK_WIN;
        }
    }
    // 白棋逻辑（无禁手，长连直接胜）
    else {
        if (Judge_IsLong(board, row, col, p)) {
            return WHITE_WIN;
        }
        if (Judge_IsFive(board, row, col, p)) {
            return WHITE_WIN;
        }
    }

    // 平局判断
    if (IsBoardFull(board)) {
        return GAME_DRAW;
    }

    return GAME_CONTINUE;
}