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

void removeLine() {
    int linesThisTurn = 0;
    for (int i = H - 2; i > 0; i--) {
        bool full = true;
        for (int j = 1; j < W - 1; j++) {
            if (board[i][j] == ' ') { full = false; break; }
        }
        if (full) {
            linesThisTurn++;
            
            // Hiệu ứng nháy sáng hàng vừa ăn điểm
            gotoXY(2, i);
            setColor(15);
            for (int j = 1; j < W - 1; j++) cout << "==";
            Sleep(70);

            for (int ii = i; ii > 1; ii--)
                for (int jj = 1; jj < W - 1; jj++)
                    board[ii][jj] = board[ii - 1][jj];
            for (int jj = 1; jj < W - 1; jj++)
                board[1][jj] = ' ';
            i++;
        }
    }
    if (linesThisTurn > 0) {
        combo++;
        int points[] = {0, 100, 300, 500, 800}; // Standards Tetris Points
        score += points[linesThisTurn] * level + (combo > 0 ? 50 * combo * level : 0);
        if (score > highScore) highScore = score;
        linesCleared += linesThisTurn;
        level = 1 + (linesCleared / 10);
        Beep(750, 80); // Âm báo ăn điểm
        draw();
    } else {
        combo = -1;
    }
}
// Hộp thoại YOU LOSE với tùy chọn Restart hoặc Quit
bool showGameOverPrompt() {
    Beep(300, 250);
    Beep(200, 400);
    int boxY = H / 2 - 3;
    gotoXY(2, boxY);     setColor(12); cout << "==============================";
    gotoXY(2, boxY + 1); setColor(12); cout << "          YOU LOSE!           ";
    gotoXY(2, boxY + 2); setColor(14); cout << "     Final Score: " << score << "        ";
    gotoXY(2, boxY + 3); setColor(10); cout << "    Press [R] to Restart      ";
    gotoXY(2, boxY + 4); setColor(7);  cout << "    Press [Q] to Quit Game    ";
    gotoXY(2, boxY + 5); setColor(12); cout << "==============================";
    setColor(7);
    while (true) {
        char c = tolower(_getch());
        if (c == 'r') return true;
        if (c == 'q') return false;
    }
}
