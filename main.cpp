#include <iostream>
#include <windows.h>
#include <conio.h>
#include <cstdlib>
using namespace std;

const int ROWS = 12;
const int COLS = 20;
const int BOXES = 4;

const int BOARD_X = 6;
const int BOARD_Y = 4;

const int WHITE = 7;
const int GREY = 8;
const int GREEN = 10;
const int CYAN = 11;
const int RED = 12;
const int YELLOW = 14;
const int BRIGHT = 15;

char level[ROWS][COLS + 1] = {
    "   ###############  ",
    "   #       #     #  ",
    "####       # . . ###",
    "#       ##       . #",
    "# ####  ##     ##  #",
    "#            ###   #",
    "#  ##    ##    #  .#",
    "#  ##    ##  #     #",
    "#            ###   #",
    "####   ##### ####  #",
    "   #           #####",
    "   #############    "};

int playerX, playerY;
int boxX[BOXES];
int boxY[BOXES];
int moves = 0;

void setColor(int color)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void gotoXY(int x, int y)
{
    COORD pos;
    pos.X = x;
    pos.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

void hideCursor()
{
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
}

void showTitle()
{
    setColor(YELLOW);
    cout << "\n";
    cout << "    ____   ___  _  _____  ____    _    _   _ \n";
    cout << "   / ___| / _ \\| |/ / _ \\| __ )  / \\  | \\ | |\n";
    cout << "   \\___ \\| | | | ' / | | |  _ \\ / _ \\ |  \\| |\n";
    cout << "    ___) | |_| | . \\ |_| | |_) / ___ \\| |\\  |\n";
    cout << "   |____/ \\___/|_|\\_\\___/|____/_/   \\_\\_| \\_|\n";
    setColor(CYAN);
    cout << "\n            ~  T H E   B O X   P U S H E R  ~\n";
    setColor(WHITE);
}

void showMenu()
{
    system("cls");
    showTitle();
    setColor(BRIGHT);
    cout << "\n   Welcome, warehouse worker! Push every box onto a target.\n\n";
    setColor(GREEN);
    cout << "      [1]  Start Game\n";
    setColor(CYAN);
    cout << "      [2]  Instructions\n";
    setColor(RED);
    cout << "      [3]  Exit\n";
    setColor(GREY);
    cout << "\n   Press 1, 2 or 3 : ";
}

void showInstructions()
{
    system("cls");
    setColor(YELLOW);
    cout << "\n   ================  HOW TO PLAY  ================\n\n";
    setColor(WHITE);
    cout << "   GOAL : push every box onto a target spot.\n\n";

    cout << "   SYMBOLS\n";
    cout << "      ";
    setColor(CYAN);
    cout << "P ";
    setColor(WHITE);
    cout << " you (the worker)\n";
    cout << "      ";
    setColor(YELLOW);
    cout << "[]";
    setColor(WHITE);
    cout << " a box\n";
    cout << "      ";
    setColor(RED);
    cout << ". ";
    setColor(WHITE);
    cout << " a target spot\n";
    cout << "      ";
    setColor(GREEN);
    cout << "[]";
    setColor(WHITE);
    cout << " a box that is on a target\n";
    cout << "      ";
    setColor(GREY);
    cout << "##";
    setColor(WHITE);
    cout << " a wall\n\n";

    cout << "   CONTROLS\n";
    cout << "      W / A / S / D    move up / left / down / right\n";
    cout << "      Arrow keys       work too\n";
    cout << "      R                restart the level\n";
    cout << "      Q                quit to the main menu\n\n";

    cout << "   RULES\n";
    cout << "      - You can only PUSH a box, never pull it.\n";
    cout << "      - You can push only ONE box at a time.\n";
    cout << "      - A box cannot go into a wall or another box.\n";
    cout << "      - Try to finish in as few moves as possible.\n";
    setColor(GREY);
    cout << "\n   Press any key to continue...";
    _getch();
}

void resetGame()
{
    playerX = 14;
    playerY = 4;

    boxX[0] = 8;
    boxY[0] = 5;
    boxX[1] = 14;
    boxY[1] = 3;
    boxX[2] = 15;
    boxY[2] = 7;
    boxX[3] = 17;
    boxY[3] = 5;

    moves = 0;
}

void drawBoard()
{
    int done = 0;
    for (int i = 0; i < BOXES; i++)
    {
        if (level[boxY[i]][boxX[i]] == '.')
        {
            done++;
        }
    }

    gotoXY(BOARD_X, 1);
    setColor(YELLOW);
    cout << "SOKOBAN";

    gotoXY(BOARD_X, 2);
    setColor(CYAN);
    cout << "Moves: " << moves << "   ";
    setColor(GREEN);
    cout << "Boxes: " << done << "/" << BOXES << "     ";

    for (int row = 0; row < ROWS; row++)
    {
        gotoXY(BOARD_X, BOARD_Y + row);

        for (int col = 0; col < COLS; col++)
        {
            int boxIndex = -1;
            for (int i = 0; i < BOXES; i++)
            {
                if (boxX[i] == col && boxY[i] == row)
                {
                    boxIndex = i;
                    break;
                }
            }

            if (col == playerX && row == playerY)
            {
                setColor(CYAN);
                cout << "P ";
            }
            else if (boxIndex != -1)
            {
                if (level[row][col] == '.')
                {
                    setColor(GREEN);
                }
                else
                {
                    setColor(YELLOW);
                }
                cout << "[]";
            }
            else if (level[row][col] == '#')
            {
                setColor(GREY);
                cout << "##";
            }
            else if (level[row][col] == '.')
            {
                setColor(RED);
                cout << ". ";
            }
            else
            {
                cout << "  ";
            }
        }
    }

    gotoXY(BOARD_X, BOARD_Y + ROWS + 1);
    setColor(GREY);
    cout << "W A S D / Arrows = move   R = restart   Q = menu";
    setColor(WHITE);
}

void movePlayer(int dx, int dy)
{
    int newX = playerX + dx;
    int newY = playerY + dy;

    if (newX < 0 || newX >= COLS || newY < 0 || newY >= ROWS)
    {
        return;
    }
    if (level[newY][newX] == '#')
    {
        return;
    }

    int boxIndex = -1;
    for (int i = 0; i < BOXES; i++)
    {
        if (boxX[i] == newX && boxY[i] == newY)
        {
            boxIndex = i;
            break;
        }
    }

    if (boxIndex != -1)
    {
        int nextX = newX + dx;
        int nextY = newY + dy;

        if (nextX < 0 || nextX >= COLS || nextY < 0 || nextY >= ROWS)
        {
            return;
        }
        if (level[nextY][nextX] == '#')
        {
            return;
        }

        for (int i = 0; i < BOXES; i++)
        {
            if (boxX[i] == nextX && boxY[i] == nextY)
            {
                return;
            }
        }

        boxX[boxIndex] = nextX;
        boxY[boxIndex] = nextY;

        if (level[nextY][nextX] == '.')
        {
            Beep(600, 70);
            Beep(900, 90);
        }
    }

    playerX = newX;
    playerY = newY;
    moves++;
}

void playGame()
{
    resetGame();
    system("cls");

    while (true)
    {
        drawBoard();

        int done = 0;
        for (int i = 0; i < BOXES; i++)
        {
            if (level[boxY[i]][boxX[i]] == '.')
            {
                done++;
            }
        }

        if (done == BOXES)
        {
            gotoXY(BOARD_X, BOARD_Y + ROWS + 3);
            setColor(GREEN);
            cout << "*** YOU WIN! ***   Finished in " << moves << " moves!";
            Beep(523, 100);
            Beep(659, 100);
            Beep(784, 100);
            Beep(1046, 250);
            gotoXY(BOARD_X, BOARD_Y + ROWS + 4);
            setColor(GREY);
            cout << "Press any key...";
            _getch();
            return;
        }

        int key = _getch();

        if (key == 224)
        {
            key = _getch();
            if (key == 72)
                key = 'w';
            else if (key == 80)
                key = 's';
            else if (key == 75)
                key = 'a';
            else if (key == 77)
                key = 'd';
        }

        switch (key)
        {
        case 'w':
        case 'W':
            movePlayer(0, -1);
            break;
        case 's':
        case 'S':
            movePlayer(0, 1);
            break;
        case 'a':
        case 'A':
            movePlayer(-1, 0);
            break;
        case 'd':
        case 'D':
            movePlayer(1, 0);
            break;
        case 'r':
        case 'R':
            Beep(400, 80);
            Beep(300, 100);
            resetGame();
            break;
        case 'q':
        case 'Q':
            return;
        }
    }
}

int main()
{
    hideCursor();
    char choice;

    do
    {
        showMenu();
        choice = _getch();

        switch (choice)
        {
        case '1':
            playGame();
            break;
        case '2':
            showInstructions();
            break;
        }
    } while (choice != '3');

    system("cls");
    setColor(CYAN);
    cout << "\n   Thanks for playing Sokoban!\n\n";
    setColor(WHITE);
    return 0;
}
