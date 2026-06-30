#include <iostream>
#include <windows.h>
#include <conio.h>
using namespace std;
//system files
void gotoxy(int x, int y);
char getCharAtxy(short int x, short int y);
bool isWalkable(int x, int y);
//player functions
void erasePlayer();
void printPlayer();
void moveplayer(int dx, int dy);
//first enemy functions
void printEnemy();
void eraseEnemy();
void moveEnemy();
//second enemy functions
void printEnemyi();
void moveEnemyi();
void eraseEnemyi();
//third enemy functions
void printEnemyj();
void moveEnemyj();
void eraseEnemyj();
//menus and tables
void drawScoreTable();
void printMaze();
void showStartupMenu();
//global variables
const int HEIGHT = 29;
const int WIDTH = 79;
int pX = 1, pY = 1;
int lives = 3;
int score = 0;
int eX = 40, eY = 13;
int eXi = 2, eYi = 7;
int eXj = 68, eYj = 21;
int enemyDirection = 1;
int enemydiri = 1;
int enemydirj = -1;
int enemyStep = 0;
int maxSteps = 15;
int enemyStepi = 0;
int maxStepsi = 12;
int enemyStepj = 0;
int maxStepsj = 7;
bool gameOver = false;
//global array
string maze[HEIGHT] =
    {
        "###############################################################################",
        "#   * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *     #",
        "#   ##################################### ########### #####################   #",
        "#   #   #   * * * * * * * * * * * * *   #   * * *   #   * * * * * * * *   #   #",
        "#       ### ##### ################### ##### ##### ### ##### ########### ##### #",
        "#   #           #                   #     #     #     #         #             #",
        "#   ########### # ################# ####### ### ####### ######### # ###########",
        "#   #           # #   * * * * *   #   * * * #   #   * * *   #   #   # #        #",
        "#   # ### # ##### # ##### ##### ##### ######### ### ##### ### # ### # # ##### #",
        "#   # #   #       #     #     #       #         #   #         # #     #     # #",
        "#   # # ########### ##### ### ######### ######### ### ######### ##### ##### # #",
        "#   # #           #       #   * * * * * * * * *   #     #         #     #     #",
        "#   # ########### ######### ####### ########### ######### ######### ### ##### #",
        "#   #       #   #         #                   #         #       #   #         #",
        "######### ### # ######### ################### ########### ##### # ### #########",
        "#         #   #           #   * * * * * * *   #       #         #   #          #",
        "# ######### ### ######### # ####################### # ######### ### ######### #",
        "#     #           #       #     #       #       #     #         #       #      #",
        "# ### ########### # ##### #### ## ##### # ##### # ########### ########### ######",
        "# #   * * * * * * * *   #       #     #   #   #   #   * * * * * * *   #     #  #",
        "# # ########### ######### ##### ####### ### ### ##### ################# ### # #",
        "# #           #         #     #         #     #     #           #         # # #",
        "# ########### ######### ##### ######### ####### ### # ########### ##### ##### #",
        "#           #           #     #       #         #   #         #       #     # #",
        "##################################### ################################### ######",
        "#   * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * X#",
        "###############################################################################"};
int main()
{
    showStartupMenu();
    system("cls");
    system("color 09");   //color changes to blue
    printMaze();
    printEnemy();
    printEnemyi();
    printEnemyj();
    printPlayer();
    while (!gameOver)
    {
        if (lives <= 0)   // when lives end
        {
            system("cls");
            cout << "GAME OVER!" << endl
                 << "Score: " << score;
            gameOver = true;
        }
        if (GetAsyncKeyState(VK_LEFT))   //left movement
        {
            moveplayer(-1, 0);
        }
        if (GetAsyncKeyState(VK_RIGHT))   //rignt movement
        {
            moveplayer(1, 0);
        }
        if (GetAsyncKeyState(VK_UP))    //upward movement
        {
            moveplayer(0, -1);
        }
        if (GetAsyncKeyState(VK_DOWN))    //downward movement
        {
            moveplayer(0, 1);
        }
        if (!gameOver)    //when game is not over
        {
            moveEnemy();
            moveEnemyi();
            moveEnemyj();
            drawScoreTable();
        }
        Sleep(50);    //new character prints after this time
    }
    return 0;
}
void showStartupMenu()
{
    system("cls");
    system("color 06");
    cout << endl
         << endl
         << endl;
    cout << "        :::::   ::     ::::::::   :::::::::    :::::  ::    ::" << endl;
    cout << "       ::       ::        ::         ::      ::       ::    ::" << endl;
    cout << "       ::  :::  ::        ::         ::      ::       ::::::::" << endl;
    cout << "       ::   ::  ::        ::         ::      ::       ::    ::" << endl;
    cout << "        :::::   :::::: ::::::::      ::       ::::::  ::    ::" << endl
         << endl;
    cout << "    ::::     ::::   :::::   :::::::  ::::::::    ::::::::  ::     ::  :::::::" << endl;
    cout << "    :: ::   :: ::  ::   ::      ::   ::          ::         ::   ::   ::     " << endl;
    cout << "    ::  :: ::  ::  :::::::     ::    :::::::: :: ::::::::     ::      :::::::" << endl;
    cout << "    ::   :::   ::  ::   ::    ::     ::          ::          :: ::    ::     " << endl;
    cout << "    ::   :::   ::  ::   ::  :::::::  ::::::::    ::::::::   ::   ::   :::::::" << endl<<endl<<endl;
    cout<<"   Press any key to start the game..."<<endl;
    getch();
}
void erasePlayer()
{
    gotoxy(pX, pY);
    cout << " ";
}
void printPlayer()
{
    gotoxy(pX, pY);
    cout << "P";
}
void moveplayer(int dx, int dy)
{
    int nx = pX + dx;
    int ny = pY + dy;
    char next = maze[ny][nx];
    if (next == '#')
    {
        return;
    }
    erasePlayer();
    pX = nx;
    pY = ny;
    if (next == '*')
    {
        score += 10;
        maze[ny][nx] = ' ';
    }
    if (next == 'X')
    {
        if (score == 1380)    //condition to collect all the coins
        {
            system("cls");
            cout << "Press any key to continue" << endl;
            getch();
            cout << "YOU WIN! " << endl
                 << "Score: " << score;
            gameOver = true;
            return;
        }
        else
        {
            gotoxy(0, HEIGHT + 1);   //if score is not 1380
            return;
        }
    }
    printPlayer();
    return;
}
void printEnemy()
{
    gotoxy(eX, eY);
    cout << "E";
}
void eraseEnemy()
{
    gotoxy(eX, eY);
    cout << " ";
}

void moveEnemy()
{
    eraseEnemy();
    if (maze[eY][eX + enemyDirection] == ' ')   //horizontal movement
    {
        eX = eX + enemyDirection;
        enemyStep++;
    }
    else
    {
        enemyDirection *= -1;
        enemyStep = 0;
    }
    if (enemyStep == maxSteps)
    {
        enemyDirection *= -1;
        enemyStep = 0;
    }
    if (eX == pX && eY == pY)
    {
        lives--;
        pX = 1;
        pY = 1;
    }
    printEnemy();
}
void printEnemyi()
{
    gotoxy(eXi, eYi);
    cout << "E";
}
void eraseEnemyi()
{
    gotoxy(eXi, eYi);
    cout << " ";
}
void moveEnemyi()
{
    eraseEnemyi();
    if (maze[eYi + enemydiri][eXi] == ' ')   //vertical movement
    {
        eYi += enemydiri;
        enemyStepi++;
    }
    else
    {
        enemydiri *= -1;
        enemyStepi = 0;
    }
    if (enemyStepi >= maxStepsi)
    {
        enemydiri *= -1;
        enemyStepi = 0;
    }
    if (eXi == pX && eYi == pY)
    {
        lives--;
        pX = 1;
        pY = 1;
    }
    printEnemyi();
}
void printEnemyj()
{
    gotoxy(eXj, eYj);
    cout << "E";
}
void eraseEnemyj()
{
    gotoxy(eXj, eYj);
    cout << " ";
}
void moveEnemyj()
{
    eraseEnemyj();
    if (maze[eYj][eXj + enemydirj] == ' ')    //horizontal movement
    {
        eXj += enemydirj;
        enemyStepj++;
    }
    else
    {
        enemydirj *= -1;
        enemyStepj = 0;
    }
    if (enemyStepj >= maxStepsj)
    {
        enemydirj *= -1;
        enemyStepj = 0;
    }
    if (eXj == pX && eYj == pY)
    {
        lives--;
        pX = 1;
        pY = 1;
    }
    printEnemyj();
}
void drawScoreTable()    //the score and lives displayer
{ 
    gotoxy(0, HEIGHT + 1);
    cout <<endl<<endl<<endl<<endl<<endl<<endl<< "\t \t Lives: " << lives << " Score: " << score << "     ";
}
void printMaze()     //maze printer
{
    for (int i = 0; i < HEIGHT; i++)
    {
        cout << maze[i] << endl;
    }
}
char getCharAtxy(short int x, short int y)     //system function
{
    CHAR_INFO ci = {};
    COORD xy = {0, 0};
    SMALL_RECT rect = {x, y, x, y};
    COORD coordBufSize;
    coordBufSize.X = 1;
    coordBufSize.Y = 1;
    return ReadConsoleOutput(GetStdHandle(STD_OUTPUT_HANDLE), &ci, coordBufSize, xy, &rect) ? ci.Char.AsciiChar : ' ';
}
void gotoxy(int eX, int eY)     //system funtion
{
    COORD coordinates;
    coordinates.X = eX;
    coordinates.Y = eY;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coordinates);
}
bool isWalkable(int x, int y)      //system function
{
    char c = maze[y][x];
    return c == ' ' || c == '*' || c == 'X';
}
