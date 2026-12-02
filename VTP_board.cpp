// File: VTP_board.cpp
#include "globals.h"

void initGame() {
    for (int i = 0; i < H; i++)
        for (int j = 0; j < W; j++)
            if (i == 0 || i == H - 1 || j == 0 || j == W - 1) board[i][j] = '#';
            else board[i][j] = ' ';

    score = 0;
    linesCleared = 0;
    level = 1;
    combo = -1;
    hold_b = -1;

    bag.clear();
    next_b = getNextFromBag();
    spawnBlock();
}

void block2Board() {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (currentBlock[i][j] != ' ' && y + i > 0)
                board[y + i][x + j] = currentBlock[i][j];
}