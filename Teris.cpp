#include <iostream>
#include <conio.h>
#include <globals.h>

using namespace std;
#define H 20
#define W 15
char board[H][W] = {};

int x, y, b;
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
                int xt = x + j + dx;
                int yt = y + i + dy;
                if (xt < 1 || xt >= W - 1 || yt >= H - 1)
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
    system("cls");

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
            _sleep(200);
        }
    }
}
void gotoXY(int cx, int cy)
{
    COORD coord = {(SHORT)cx, (SHORT)cy};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}
void hideCursor()
{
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
void renderCell(char c) {
    setBlockColor(c);
    if (c == ' ') cout << "  ";
    else if (c == '#') cout << "##";
    else if (c == '.') cout << "::";
    else cout << "[]";
}
void draw(bool isPaused) {
    gotoXY(0, 0);

    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            renderCell(board[i][j]);
        }
        cout << "\n";
    }
    setColor(7);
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
                if (currentBlock[i][j] != ' ' && gy + i > 0 && displayBoard[gy + i][x + j] == ' ')
                    displayBoard[gy + i][x + j] = '.';

        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                if (currentBlock[i][j] != ' ' && y + i > 0)
                    displayBoard[y + i][x + j] = currentBlock[i][j];
    }

    for (int i = 0; i < H; i++) {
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



int main()
{
    hideCursor();
    srand(time(0));
    x = 5;
    y = 0;
    b = rand() % 7;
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
            b = rand() % 7;
        }
        block2Board();
        draw(false);
        _sleep(500);
    }
    return 0;
}
