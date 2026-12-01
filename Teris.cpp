#include "globals.h"

char board[H][W] = {};
int x, y, b, next_b, hold_b = -1;
bool canHold = true;
int score = 0, highScore = 0, linesCleared = 0, level = 1, combo = -1;
char currentBlock[4][4];
vector<int> bag;

bool isBomb = false;
bool nextIsBomb = false;
int spawnCounter = 0;

bool showAIHint = true;
int aiBestX = 0, aiBestY = 0, aiBestRot = 0;
char aiBestBlock[4][4];

int main() {
    srand(time(0));
    system("cls");
    hideCursor();
    initGame();

    int tick = 0;
    int speed = 10;
    bool isPaused = false;

    while (true) {
        while (_kbhit()) {
            char c = tolower(_getch());
            if (c == 'q') {
                gotoXY(0, H + 1);
                return 0;
            }
            if (c == 'r') {
                system("cls");
                initGame();
                isPaused = false;
                break;
            }
            if (c == 'p') {
                isPaused = !isPaused;
                draw(isPaused);
            }
            if (c == 'h') {
                showAIHint = !showAIHint;
                draw(isPaused);
            }

            if (!isPaused) {
                if (c == 'a' && canMove(-1, 0)) x--;
                else if (c == 'd' && canMove(1, 0)) x++;
                else if ((c == 's' || c == 'x') && canMove(0, 1)) { y++; score += 1; }
                else if (c == 'w') rotateBlock();
                else if (c == 'c') holdBlock();
                else if (c == ' ') {
                    while (canMove(0, 1)) { y++; score += 2; }
                    tick = speed;
                }
                else if (c == 'g') {
                    for (int i = 0; i < 4; i++)
                        for (int j = 0; j < 4; j++)
                            currentBlock[i][j] = aiBestBlock[i][j];
                    x = aiBestX;
                    y = aiBestY;
                    score += 5;
                    tick = speed;
                }
                if (score > highScore) highScore = score;
                draw();
            }
        }

        if (isPaused) {
            Sleep(50);
            continue;
        }

        tick++;
        speed = max(2, 11 - level);

        if (tick >= speed) {
            tick = 0;
            if (canMove(0, 1)) {
                y++;
            } else {
                block2Board();
                removeLine();
                spawnBlock();
                if (!canMove(0, 0)) {
                    draw();
                    if (showGameOverPrompt()) {
                        system("cls");
                        initGame();
                    } else {
                        gotoXY(0, H + 1);
                        break;
                    }
                }
            }
        }

        draw();
        Sleep(50);
    }
    return 0;
}
