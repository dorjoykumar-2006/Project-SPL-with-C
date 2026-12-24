
#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 20
#define MAX 600

int snakeX[MAX], snakeY[MAX];
int length;
int foodX, foodY;
int score;

HANDLE console;

void hideCursor()
{
    CONSOLE_CURSOR_INFO cursor;
    cursor.dwSize = 100;
    cursor.bVisible = FALSE;

    SetConsoleCursorInfo(console, &cursor);
}

void setCursor(int x, int y)
{
    COORD pos;
    pos.X = x;
    pos.Y = y;

    SetConsoleCursorPosition(console, pos);
}

int spawnFood()
{
    int start = rand() % (WIDTH * HEIGHT);

    for (int i = 0; i < WIDTH * HEIGHT; i++)
    {
        int pos = (start + i) % (WIDTH * HEIGHT);

        int fx = pos % WIDTH;
        int fy = pos / WIDTH;

        int occupied = 0;

        for (int j = 0; j < length; j++)
        {
            if (snakeX[j] == fx && snakeY[j] == fy)
            {
                occupied = 1;
                break;
            }
        }

        if (!occupied)
        {
            foodX = fx;
            foodY = fy;
            return 1;
        }
    }

    return 0;
}

void drawGame()
{
    setCursor(0, 0);

    for (int y = -1; y <= HEIGHT; y++)
    {
        for (int x = -1; x <= WIDTH; x++)
        {
            if (x == -1 || x == WIDTH ||
                y == -1 || y == HEIGHT)
            {
                printf("#");
            }
            else if (x == snakeX[0] && y == snakeY[0])
            {
                printf("O");
            }
            else
            {
                int found = 0;

                for (int i = 1; i < length; i++)
                {
                    if (snakeX[i] == x && snakeY[i] == y)
                    {
                        printf("o");
                        found = 1;
                        break;
                    }
                }

                if (found)
                    continue;

                if (x == foodX && y == foodY)
                    printf("*");
                else
                    printf(" ");
            }
        }

        printf("\n");
    }

    printf("\nScore: %d\n", score);
    printf("Controls: Arrow Keys / W A S D\n");
    printf("Eat * to grow!\n");
}

void playGame()
{
    int dx = 1, dy = 0;
    int gameOver = 0;
    int won = 0;

    length = 3;
    score = 0;

    snakeX[0] = WIDTH / 2;
    snakeY[0] = HEIGHT / 2;

    snakeX[1] = snakeX[0] - 1;
    snakeY[1] = snakeY[0];

    snakeX[2] = snakeX[0] - 2;
    snakeY[2] = snakeY[0];

    spawnFood();

    while (!gameOver)
    {
        if (_kbhit())
        {
            int key = _getch();

            if (key == 0 || key == 224)
            {
                key = _getch();

                if (key == 72 && dy != 1)
                {
                    dx = 0;
                    dy = -1;
                }
                else if (key == 80 && dy != -1)
                {
                    dx = 0;
                    dy = 1;
                }
                else if (key == 75 && dx != 1)
                {
                    dx = -1;
                    dy = 0;
                }
                else if (key == 77 && dx != -1)
                {
                    dx = 1;
                    dy = 0;
                }
            }
            else
            {
                if ((key == 'w' || key == 'W') && dy != 1)
                {
                    dx = 0;
                    dy = -1;
                }
                else if ((key == 's' || key == 'S') && dy != -1)
                {
                    dx = 0;
                    dy = 1;
                }
                else if ((key == 'a' || key == 'A') && dx != 1)
                {
                    dx = -1;
                    dy = 0;
                }
                else if ((key == 'd' || key == 'D') && dx != -1)
                {
                    dx = 1;
                    dy = 0;
                }
            }
        }

        Sleep(110);

        int newX = snakeX[0] + dx;
        int newY = snakeY[0] + dy;

        int eating = (newX == foodX && newY == foodY);

        // Wall collision
        if (newX < 0 || newX >= WIDTH ||
            newY < 0 || newY >= HEIGHT)
        {
            gameOver = 1;
            break;
        }

        // Body collision
        for (int i = 0; i < length; i++)
        {
            // Tail moves away if not eating
            if (!eating && i == length - 1)
                continue;

            if (newX == snakeX[i] && newY == snakeY[i])
            {
                gameOver = 1;
                break;
            }
        }

        if (gameOver)
            break;

        // Increase length
        if (eating)
        {
            length++;
            score += 10;
        }

        // Move snake body
        for (int i = length - 1; i > 0; i--)
        {
            snakeX[i] = snakeX[i - 1];
            snakeY[i] = snakeY[i - 1];
        }

        // Move head
        snakeX[0] = newX;
        snakeY[0] = newY;

        // Generate new food
        if (eating)
        {
            if (!spawnFood())
            {
                won = 1;
                break;
            }
        }

        drawGame();
    }

    setCursor(0, HEIGHT + 5);

    if (won)
        printf("\nYOU WIN! Final Score: %d\n", score);
    else
        printf("\nGAME OVER! Final Score: %d\n", score);

    printf("\nPress any key to continue...");
    _getch();
}

int main()
{
    console = GetStdHandle(STD_OUTPUT_HANDLE);

    srand((unsigned int)time(NULL));

    hideCursor();

    int again;

    do
    {
        system("cls");

        printf("================================\n");
        printf("         SNAKE GAME             \n");
        printf("================================\n");
        printf("\nControls: Arrow Keys / W A S D");
        printf("\nPress any key to START...");

        _getch();

        system("cls");

        playGame();

        setCursor(0, HEIGHT + 8);

        printf("\nPlay Again? (1 = Yes, 0 = No): ");
        scanf("%d", &again);

    } while (again == 1);

    system("cls");
    printf("Thanks for playing Snake Game!\n");

    return 0;
}