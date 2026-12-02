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
#include <ctime>
#include <cstdlib>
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

static int getGhostY()
{
    int ghostY = y;
    while (true)
    {
        bool canFall = true;
        for (int i = 0; i < 4 && canFall; i++)
            for (int j = 0; j < 4; j++)
                if (blocks[b][i][j] != ' ')
                {
                    int xt = x + j;
                    int yt = ghostY + i + 1;
                    if (xt < 1 || xt >= W - 1 || yt >= H - 1 ||
                        board[yt][xt] != ' ')
                    {
                        canFall = false;
                        break;
                    }
                }
        if (!canFall)
            break;
        ghostY++;
    }
    return ghostY;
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
bool canMove(int dx, int dy)
{
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (blocks[b][i][j] != ' ')
            {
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
bool canMove(int dx, int dy){
    for (int i = 0; i < 4; i++ )
        for (int j = 0; j < 4; j++ )
            if (blocks[b][i][j] != ' ') {
                int xt = x + j + dx;
                int yt = y + i + dy;
                if (xt < 1 || xt >= W - 1 || yt < 0 || yt >= H - 1)
                    return false;
                if (board[yt][xt] != ' ')
                    return false;
            }
    return true;
}
void block2Board()
{
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (blocks[b][i][j] != ' ')
                board[y + i][x + j] = blocks[b][i][j];
}
void boardDelBlock()
{
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (blocks[b][i][j] != ' ')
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
void removeLine()
{
    int i, j;
    for (i = H - 2; i > 0; i--)
    {
        for (j = 0; j < W; j++)
            if (board[i][j] == ' ')
                break;
        if (j == W)
        {
            for (int ii = i; ii > 0; ii--)
                for (int jj = 0; jj < W; jj++)
                    board[ii][jj] = board[ii - 1][jj];
            i++;
            draw();
            sleepMillis(200);
        }
    }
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



int main()
{
    hideCursor();
    srand(time(0));
    x = 5;
    y = 0;
    b = rand() % 16;
    copyCurrentBlock();
    initBoard();
    while (1)
    {
        boardDelBlock();
        if (kbhit())
        {
            char c = getch();
            if (c == 'a' && canMove(-1, 0))
                x--;
            if (c == 'd' && canMove(1, 0))
                x++;
            if (c == 'x' && canMove(0, 1))
                y++;
            if (c == 'q')
                break;
        }
        if (canMove(0, 1))
            y++;
        else
        {
            block2Board();
            removeLine();
            x = 5;
            y = 0;
            b = rand() % 16;
            copyCurrentBlock();
        }
        block2Board();
        draw(false);
        sleepMillis(500);
    }
    return 0;
}
