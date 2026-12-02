#ifndef GLOBALS_H
#define GLOBALS_H

#include <iostream>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <fcntl.h>
#include <termios.h>
#include <unistd.h>
#endif
#include <vector>
#include <algorithm>

using namespace std;
#define H 20
#define W 15
char board[H][W] = {};

int x, y, b;
char currentBlock[4][4];
extern char blocks[][4][4];

#ifndef _WIN32
static int kbhit()
{
    termios oldSettings, newSettings;
    int oldFlags = fcntl(STDIN_FILENO, F_GETFL, 0);

    tcgetattr(STDIN_FILENO, &oldSettings);
    newSettings = oldSettings;
    newSettings.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newSettings);
    fcntl(STDIN_FILENO, F_SETFL, oldFlags | O_NONBLOCK);

    char c;
    int result = read(STDIN_FILENO, &c, 1);

    tcsetattr(STDIN_FILENO, TCSANOW, &oldSettings);
    fcntl(STDIN_FILENO, F_SETFL, oldFlags);
    return result > 0;
}

static char getch()
{
    termios oldSettings, newSettings;
    char c;

    tcgetattr(STDIN_FILENO, &oldSettings);
    newSettings = oldSettings;
    newSettings.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newSettings);
    read(STDIN_FILENO, &c, 1);
    tcsetattr(STDIN_FILENO, TCSANOW, &oldSettings);
    return c;
}
#endif

static void sleepMillis(int milliseconds)
{
    this_thread::sleep_for(chrono::milliseconds(milliseconds));
}

static void copyCurrentBlock()
{
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            currentBlock[i][j] = blocks[b][i][j];
}

char blocks[][4][4] = {
    {{' ', 'I', ' ', ' '},
     {' ', 'I', ' ', ' '},
     {' ', 'I', ' ', ' '},
     {' ', 'I', ' ', ' '}},
    {{' ', 'I', ' ', ' '},
     {' ', 'I', ' ', ' '},
     {' ', 'I', ' ', ' '},
     {' ', 'I', ' ', ' '}},
    {{' ', ' ', ' ', ' '},
     {' ', 'O', 'O', ' '},
     {' ', 'O', 'O', ' '},
     {' ', ' ', ' ', ' '}},
    {{' ', ' ', ' ', ' '},
     {' ', 'O', 'O', ' '},
     {' ', 'O', 'O', ' '},
     {' ', ' ', ' ', ' '}},
    {{' ', ' ', ' ', ' '},
     {' ', 'O', 'O', ' '},
     {' ', 'O', 'O', ' '},
     {' ', ' ', ' ', ' '}},
    {{' ', ' ', ' ', ' '},
     {' ', 'O', 'O', ' '},
     {' ', 'O', 'O', ' '},
     {' ', ' ', ' ', ' '}},
    {{' ', ' ', ' ', ' '},
     {' ', 'O', 'O', ' '},
     {' ', 'O', 'O', ' '},
     {' ', ' ', ' ', ' '}},
    {{' ', ' ', ' ', ' '},
     {' ', 'O', 'O', ' '},
     {' ', 'O', 'O', ' '},
     {' ', ' ', ' ', ' '}},
    {{' ', ' ', ' ', ' '},
     {' ', 'O', 'O', ' '},
     {' ', 'O', 'O', ' '},
     {' ', ' ', ' ', ' '}},
    {{' ', ' ', ' ', ' '},
     {'I', 'I', 'I', 'I'},
     {' ', ' ', ' ', ' '},
     {' ', ' ', ' ', ' '}},
    {{' ', ' ', ' ', ' '},
     {' ', 'O', 'O', ' '},
     {' ', 'O', 'O', ' '},
     {' ', ' ', ' ', ' '}},
    {{' ', ' ', ' ', ' '},
     {' ', 'T', ' ', ' '},
     {'T', 'T', 'T', ' '},
     {' ', ' ', ' ', ' '}},
    {{' ', ' ', ' ', ' '},
     {' ', 'S', 'S', ' '},
     {'S', 'S', ' ', ' '},
     {' ', ' ', ' ', ' '}},
    {{' ', ' ', ' ', ' '},
     {'Z', 'Z', ' ', ' '},
     {' ', 'Z', 'Z', ' '},
     {' ', ' ', ' ', ' '}},
    {{' ', ' ', ' ', ' '},
     {'J', ' ', ' ', ' '},
     {'J', 'J', 'J', ' '},
     {' ', ' ', ' ', ' '}},
    {{' ', ' ', ' ', ' '},
     {' ', ' ', 'L', ' '},
     {'L', 'L', 'L', ' '},
     {' ', ' ', ' ', ' '}}};

vector<int> bag;
int next_b = -1;
int hold_b = -1;
bool canHold = true;

const char SHAPES[7][4][4] = {
    {{' ','I',' ',' '}, {' ','I',' ',' '}, {' ','I',' ',' '}, {' ','I',' ',' '}},
    {{' ',' ',' ',' '}, {' ','O','O',' '}, {' ','O','O',' '}, {' ',' ',' ',' '}},
    {{' ',' ',' ',' '}, {' ','T',' ',' '}, {'T','T','T',' '}, {' ',' ',' ',' '}},
    {{' ',' ',' ',' '}, {' ','S','S',' '}, {'S','S',' ',' '}, {' ',' ',' ',' '}},
    {{' ',' ',' ',' '}, {'Z','Z',' ',' '}, {' ','Z','Z',' '}, {' ',' ',' ',' '}},
    {{' ',' ',' ',' '}, {'J',' ',' ',' '}, {'J','J','J',' '}, {' ',' ',' ',' '}},
    {{' ',' ',' ',' '}, {' ',' ','L',' '}, {'L','L','L',' '}, {' ',' ',' ',' '}}
};

int getNextFromBag() {
    if (bag.empty()) {
        bag = {0, 1, 2, 3, 4, 5, 6};
        for (int i = 6; i > 0; i--) {
            int j = rand() % (i + 1);
            swap(bag[i], bag[j]);
        }
    }
    int res = bag.back();
    bag.pop_back();
    return res;
}

void loadShape(int type) {
    x = W / 2 - 2;
    y = 0;
    b = type;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            currentBlock[i][j] = SHAPES[b][i][j];
}

void spawnBlock() {
    loadShape(next_b);
    next_b = getNextFromBag();
    canHold = true;
}

void holdBlock() {
    if (!canHold) return;
    if (hold_b == -1) {
        hold_b = b;
        spawnBlock();
    } else {
        int temp = b;
        loadShape(hold_b);
        hold_b = temp;
    }
    canHold = false;
}

bool checkCollision(int nx, int ny, const char block[4][4]) {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (block[i][j] != ' ') {
                int xt = nx + j;
                int yt = ny + i;
                if (xt < 1 || xt >= W - 1 || yt >= H - 1) return false;
                if (yt >= 1 && board[yt][xt] != ' ') return false;
            }
    return true;
}

bool canMove(int dx, int dy) {
    return checkCollision(x + dx, y + dy, currentBlock);
}

void rotateBlock() {
    if (b == 1) return;
    char temp[4][4];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            temp[j][3 - i] = currentBlock[i][j];

    int kicks[] = {0, -1, 1, -2, 2};
    for (int k : kicks) {
        if (checkCollision(x + k, y, temp)) {
            x += k;
            for (int i = 0; i < 4; i++)
                for (int j = 0; j < 4; j++)
                    currentBlock[i][j] = temp[i][j];
            return;
        }
    }
}

int getGhostY() {
    int gy = y;
    while (checkCollision(x, gy + 1, currentBlock)) gy++;
    return gy;
}

void boardDelBlock() {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (currentBlock[i][j] != ' ')
                board[y + i][x + j] = ' ';
}

void initBoard()
{
    for (int i = 0; i < H; i++)
        for (int j = 0; j < W; j++)
            if (i == 0 || i == H - 1 || j == 0 || j == W - 1)
                board[i][j] = '#';
            else
                board[i][j] = ' ';
}

void draw()
{
#ifdef _WIN32
    system("cls");
#else
    cout << "\033[2J\033[H";
#endif

    for (int i = 0; i < H; i++, cout << endl)
        for (int j = 0; j < W; j++)
            cout << board[i][j];
}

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

void gotoXY(int cx, int cy)
{
#ifdef _WIN32
    COORD coord = {(SHORT)cx, (SHORT)cy};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
#else
    cout << "\033[" << cy + 1 << ";" << cx + 1 << "H";
#endif
}

void hideCursor()
{
#ifdef _WIN32
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
#else
    cout << "\033[?25l";
#endif
}

void setColor(int color) {
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
#else
    cout << "\033[" << (30 + (color % 8)) << "m";
#endif
}

void setBlockColor(char c) {
    switch (c) {
        case 'I': setColor(11); break; // Xanh lơ
        case 'O': setColor(14); break; // Vàng
        case 'T': setColor(13); break; // Tím
        case 'S': setColor(10); break; // Xanh lá
        case 'Z': setColor(12); break; // Đỏ
        case 'J': setColor(9);  break; // Xanh dương
        case 'L': setColor(6);  break; // Cam
        case '#': setColor(8);  break; // Tường xám
        case '.': setColor(8);  break; // Bóng Ghost Piece
        default:  setColor(7);  break;
    }
}

void renderCell(char c) {
    setBlockColor(c);
    if (c == ' ') cout << "  ";
    else if (c == '#') cout << "##";
    else if (c == '.') cout << "::";
    else cout << "[]";
}

void draw(bool isPaused) {
    gotoXY(0, 0);
    int gy = getGhostY();

    char displayBoard[H][W];
    for (int i = 0; i < H; i++)
        for (int j = 0; j < W; j++)
            displayBoard[i][j] = board[i][j];

    if (!isPaused) {
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                if (gy + i > 0 && gy + i < H &&
                    x + j >= 0 && x + j < W &&
                    currentBlock[i][j] != ' ' &&
                    displayBoard[gy + i][x + j] == ' ')
                    displayBoard[gy + i][x + j] = '.';
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                if (y + i > 0 && y + i < H &&
                    x + j >= 0 && x + j < W &&
                    currentBlock[i][j] != ' ')
                    displayBoard[y + i][x + j] = currentBlock[i][j];
    }

    for (int i = 0; i < H; i++) {
        // --- vẽ bàn chơi ---
        for (int j = 0; j < W; j++) {
            if (isPaused && i > 0 && i < H - 1 && j > 0 && j < W - 1) {
                if (i == H / 2 && j == W / 2 - 3) {
                    setColor(14);
                    cout << "=== PAUSED ===";
                    j += 6;
                } else cout << "  ";
            } else renderCell(displayBoard[i][j]);
        }
        // --- bảng thông tin bên phải ---
        setColor(7);
        // ... (phần i == 1 ... i == 23 như bạn đã có)
        cout << "\n";
    }
    setColor(7);
}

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
