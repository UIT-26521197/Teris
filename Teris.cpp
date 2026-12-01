#include "globals.h"

char board[H][W] = {};
int x, y, b, next_b, hold_b = -1;
bool canHold = true;
int score = 0, highScore = 0, linesCleared = 0, level = 1, combo = -1;
char currentBlock[4][4];
vector<int> bag;

int main() {
    srand(time(0));
    system("cls");
    hideCursor();
    initGame();

    int tick = 0;
    int speed = 10;

    while (true) {
        while (_kbhit()) {
            char c = tolower(_getch());
            if (c == 'q') {
                gotoXY(0, H + 1);
                return 0;
            }
        }
        draw();
        Sleep(50);
    }
    return 0;
}
