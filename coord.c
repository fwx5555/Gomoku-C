#include "game.h"

void rm_nl(char* str) {
    size_t len = strlen(str); //编译有安全警告，所以用size_t接收strlen的返回值
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

// 支持字母+数字
bool Coord_InputToIdx(char input[], int* row, int* col) {
    *row = INVALID;
    *col = INVALID;
    rm_nl(input);

    if (strlen(input) == 0) {
        printf("错误：输入不能为空！\n");
        return false;
    }

    // 格式报错
    if (!isalpha(input[0])) {
        printf("错误：必须字母开头（如A8），不支持数字开头！\n");
        return false;
    }
    for (int i = 1; i < strlen(input); i++) {
        if (!isdigit(input[i])) {
            printf("错误：格式无效！只能是字母+数字（如A8）\n");
            return false;
        }
    }

    // 分离字母数字
    char col_char = toupper(input[0]);
    int row_num = atoi(input + 1);

    // 字母范围报错
    if (col_char < 'A' || col_char > 'O') {
        printf("错误：字母只能是A~O！\n");
        return false;
    }
    if (row_num < 1 || row_num > BOARD_SIZE) {
        printf("错误：数字只能是1~%d！\n", BOARD_SIZE);
        return false;
    }

    // 转换为下标
    *row = row_num - 1;
    *col = col_char - 'A';
    return true;
}

// 下标转字符串
void Coord_IdxToStr(int row, int col, char output[]) {
    if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE) {
        strcpy_s(output, 20 , "无效坐标");
        return;
    }
    sprintf_s(output, 20 ,"%c%d", 'A' + col, row + 1);//防止安全警告，而且这里数值要较大，10的时候会报错
}