// File: member4_ui.cpp
#include <iostream>
using namespace std;

const int H = 20;
const int W = 15;

char board[H][W];

// Di chuyển con trỏ về đầu màn hình
void gotoXY(int x, int y) {
    cout << "\033[" << y + 1 << ";" << x + 1 << "H";
}

// Đổi màu chữ bằng ANSI
void setColor(int color) {
    cout << "\033[" << color << "m";
}

// Vẽ từng ô
void renderCell(char c) {
    if (c == '#') {
        setColor(90);
        cout << "##";
    }
    else if (c == ' ') {
        setColor(0);
        cout << "  ";
    }
    else {
        setColor(37);
        cout << "[]";
    }
}

// Khởi tạo board
void initBoard() {
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            if (i == H - 1 || j == 0 || j == W - 1)
                board[i][j] = '#';
            else
                board[i][j] = ' ';
        }
    }
}

// Vẽ giao diện
void draw() {
    gotoXY(0, 0);

    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            renderCell(board[i][j]);
        }

        setColor(37);

        if (i == 1)
            cout << "    ===== TETRIS =====";

        if (i == 3)
            cout << "    Score : 0";

        if (i == 4)
            cout << "    Lines : 0";

        if (i == 5)
            cout << "    Level : 1";

        if (i == 8)
            cout << "    Basic UI";

        cout << "\n";
    }

    setColor(0);
}

int main() {
    initBoard();
    draw();
    return 0;
}