#include <iostream>
#include <conio.h>
#include <windows.h>
#include <ctime>
#include <cstdlib>
#include <vector>
#include <algorithm>
using namespace std;
#define H 24
#define W 16
char board[H][W] = {};
int x, y, b, next_b, hold_b = -1;
bool canHold = true;
int score = 0, highScore = 0, linesCleared = 0, level = 1, combo = -1;
const char SHAPES[7][4][4] = {

    {{' ','I',' ',' '}, {' ','I',' ',' '}, {' ','I',' ',' '}, {' ','I',' ',' '}},

    {{' ',' ',' ',' '}, {' ','O','O',' '}, {' ','O','O',' '}, {' ',' ',' ',' '}},

    {{' ',' ',' ',' '}, {' ','T',' ',' '}, {'T','T','T',' '}, {' ',' ',' ',' '}},

    {{' ',' ',' ',' '}, {' ','S','S',' '}, {'S','S',' ',' '}, {' ',' ',' ',' '}},

    {{' ',' ',' ',' '}, {'Z','Z',' ',' '}, {' ','Z','Z',' '}, {' ',' ',' ',' '}},

    {{' ',' ',' ',' '}, {'J',' ',' ',' '}, {'J','J','J',' '}, {' ',' ',' ',' '}},

    {{' ',' ',' ',' '}, {' ',' ','L',' '}, {'L','L','L',' '}, {' ',' ',' ',' '}}

};

char currentBlock[4][4];

vector<int> bag;



void gotoXY(int cx, int cy) {

    COORD coord = {(SHORT)cx, (SHORT)cy};

    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);

}



void hideCursor() {

    CONSOLE_CURSOR_INFO cursorInfo;

    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);

    cursorInfo.bVisible = false;

    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);

}



void setColor(int color) {

    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);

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



void block2Board() {

    for (int i = 0; i < 4; i++)

        for (int j = 0; j < 4; j++)

            if (currentBlock[i][j] != ' ' && y + i > 0)

                board[y + i][x + j] = currentBlock[i][j];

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




void renderCell(char c) {

    setBlockColor(c);

    if (c == ' ') cout << "  ";

    else if (c == '#') cout << "##";

    else if (c == '.') cout << "::";

    else cout << "[]";

}



void draw(bool isPaused = false) {

    gotoXY(0, 0);

    int gy = getGhostY();



    char displayBoard[H][W];

    for (int i = 0; i < H; i++)

        for (int j = 0; j < W; j++)

            displayBoard[i][j] = board[i][j];



    if (!isPaused) {

        for (int i = 0; i < 4; i++)

            for (int j = 0; j < 4; j++)

                if (currentBlock[i][j] != ' ' && gy + i > 0 && displayBoard[gy + i][x + j] == ' ')

                    displayBoard[gy + i][x + j] = '.';



        for (int i = 0; i < 4; i++)

            for (int j = 0; j < 4; j++)

                if (currentBlock[i][j] != ' ' && y + i > 0)

                    displayBoard[y + i][x + j] = currentBlock[i][j];

    }



    for (int i = 0; i < H; i++) {

        for (int j = 0; j < W; j++) {

            if (isPaused && i > 0 && i < H - 1 && j > 0 && j < W - 1) {

                if (i == H / 2 && j == W / 2 - 3) {

                    setColor(14);

                    cout << "=== PAUSED ===";

                    j += 6;

                } else {

                    cout << "  ";

                }

            } else {

                renderCell(displayBoard[i][j]);

            }

        }




        setColor(7);

        if (i == 1)  { setColor(11); cout << "   ====== TETRIS DELUXE ======"; }

        if (i == 3)  cout << "   High Score : " << highScore << "          ";

        if (i == 4)  cout << "   Score      : " << score << "          ";

        if (i == 5)  cout << "   Lines      : " << linesCleared << "          ";

        if (i == 6)  cout << "   Level      : " << level << "          ";

        if (i == 7)  {

            setColor(14);

            if (combo > 0) cout << "   Combo      : x" << combo << " !        ";

            else           cout << "                          ";

        }



        if (i == 9)  cout << "   [ NEXT ]        [ HOLD (C) ]";

        if (i >= 10 && i <= 13) {

            cout << "   ";

            for (int nj = 0; nj < 4; nj++) renderCell(SHAPES[next_b][i - 10][nj]);

            cout << "        ";

            for (int hj = 0; hj < 4; hj++) {

                if (hold_b != -1) renderCell(SHAPES[hold_b][i - 10][hj]);

                else cout << "  ";

            }

        }



        if (i == 16) { setColor(10); cout << "   --- CONTROLS ---"; }

        if (i == 17) cout << "   A / D  : Move Left / Right";

        if (i == 18) cout << "   W      : Rotate (Wall Kick)";

        if (i == 19) cout << "   S      : Soft Drop";

        if (i == 20) cout << "   Space  : Hard Drop";

        if (i == 21) cout << "   C      : Hold Block";

        if (i == 22) cout << "   P      : Pause / Resume";

        if (i == 23) cout << "   R / Q  : Restart / Quit";

        cout << "\n";

    }

    setColor(7);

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

        int points[] = {0, 100, 300, 500, 800};

        score += points[linesThisTurn] * level + (combo > 0 ? 50 * combo * level : 0);

        if (score > highScore) highScore = score;

        linesCleared += linesThisTurn;

        level = 1 + (linesCleared / 10);

        Beep(750, 80); 

        draw();

    } else {

        combo = -1;

    }

}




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



int main() {

    srand(time(0));

    system("cls");

    hideCursor();

    initGame();



    int tick = 0;

    int speed = 10;

    bool isPaused = false;



    while (true) {
if (!isPaused) {
            if (GetAsyncKeyState(VK_LEFT) & 0x8000) {
                if (canMove(-1, 0)) x--;
                draw();
            }
            if (GetAsyncKeyState(VK_RIGHT) & 0x8000) {
                if (canMove(1, 0)) x++;
                draw();
            }
            if (GetAsyncKeyState(VK_DOWN) & 0x8000) {
                if (canMove(0, 1)) { y++; score += 1; }
                draw();
            }
            if (GetAsyncKeyState(VK_UP) & 0x0001) {
                rotateBlock();
                draw();
            }
            if (score > highScore) highScore = score;
        }
while (_kbhit()) {
            int key = _getch();

            if (key == 0 || key == 224) {
                int arrow = _getch();
                if (!isPaused) {
                    if (arrow == 75 && canMove(-1, 0)) x--;                     // Trái
                    else if (arrow == 77 && canMove(1, 0)) x++;                 // Phải
                    else if (arrow == 80 && canMove(0, 1)) { y++; score += 1; } // Xuống
                    else if (arrow == 72) rotateBlock();                        // Lên (Xoay)

                    if (score > highScore) highScore = score;
                    draw();
                }
                continue;
            }

            if (key == 27 && _kbhit()) {
                if (_getch() == 91 && _kbhit()) {
                    int arrow = _getch();
                    if (!isPaused) {
                        if (arrow == 'D' && canMove(-1, 0)) x--;                     // Trái
                        else if (arrow == 'C' && canMove(1, 0)) x++;                 // Phải
                        else if (arrow == 'B' && canMove(0, 1)) { y++; score += 1; } // Xuống
                        else if (arrow == 'A') rotateBlock();                        // Lên (Xoay)

                        if (score > highScore) highScore = score;
                        draw();
                    }
                    continue;
                }
            }

            char c = tolower(key);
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
