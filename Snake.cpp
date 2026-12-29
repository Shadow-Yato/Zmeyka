
#include <iostream>
#include <Windows.h>
#include <ctime>
#include <cstdlib>
#include <chrono>
#include <thread>

using namespace std;

/******************************
* Автор: [Фамилия Имя]
* Задание: Змейка в консоли
* Практика: №1
******************************/

void gotoxy(int x, int y) {
    COORD pos = { (SHORT)x, (SHORT)y };
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleCursorPosition(output, pos);
}

const int WIDTH = 17;
const int HEIGHT = 10;
const int maxSnakeLength = (WIDTH - 3) * (HEIGHT - 2);

const int UP = 0;
const int DOWN = 1;
const int LEFT = 2;
const int RIGHT = 3;

int snakeDir = DOWN;

bool isRunning = true;

char map[] =
"################\n"
"#              #\n"
"#              #\n"
"#              #\n"
"#              #\n"
"#              #\n"
"#              #\n"
"#              #\n"
"#              #\n"
"################\n";

char snake = 'O';
int snakeX[maxSnakeLength] = { 0 };
int snakeY[maxSnakeLength] = { 0 };
int snakeLength = 1;

int foodX = 0;
int foodY = 0;
char food = '*';

// Проверяем, занята ли клетка змейкой.
bool isSnakeCell(int x, int y) {
    for (int segmentIndex = 0; segmentIndex < snakeLength; ++segmentIndex) {
        if (snakeX[segmentIndex] == x && snakeY[segmentIndex] == y) {
            return true;
        }
    }

    return false;
}

// Размещаем еду в свободной клетке.
bool placeFood() {
    int freeCellCount = 0;

    for (int y = 1; y < HEIGHT - 1; ++y) {
        for (int x = 1; x < WIDTH - 2; ++x) {
            if (!isSnakeCell(x, y)) {
                ++freeCellCount;
            }
        }
    }

    if (freeCellCount == 0) {
        return false;
    }

    int targetCell = rand() % freeCellCount;

    for (int y = 1; y < HEIGHT - 1; ++y) {
        for (int x = 1; x < WIDTH - 2; ++x) {
            if (!isSnakeCell(x, y)) {
                if (targetCell == 0) {
                    foodX = x;
                    foodY = y;
                    return true;
                }

                --targetCell;
            }
        }
    }

    return false;
}

// Очищаем внутреннюю часть игрового поля.
void clearMap() {
    for (int y = 1; y < HEIGHT - 1; ++y) {
        for (int x = 1; x < WIDTH - 2; ++x) {
            map[y * WIDTH + x] = ' ';
        }
    }
}

// Выводим игровое поле.
void drawMap() {
    clearMap();

    map[foodY * WIDTH + foodX] = food;

    for (int segmentIndex = 0; segmentIndex < snakeLength; ++segmentIndex) {
        map[snakeY[segmentIndex] * WIDTH + snakeX[segmentIndex]] = snake;
    }

    gotoxy(0, 0);
    cout << "Length: " << snakeLength << endl;
    cout << map;
}

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));

    snakeX[0] = WIDTH / 2;
    snakeY[0] = HEIGHT / 2;

    placeFood();

    auto lastMoveTime = chrono::steady_clock::now();

    while (isRunning) {

        // Управление змейкой.
        if (GetKeyState('W') & 0x8000) {
            if (snakeDir != DOWN) {
                snakeDir = UP;
            }
        }

        if (GetKeyState('A') & 0x8000) {
            if (snakeDir != RIGHT) {
                snakeDir = LEFT;
            }
        }

        if (GetKeyState('S') & 0x8000) {
            if (snakeDir != UP) {
                snakeDir = DOWN;
            }
        }

        if (GetKeyState('D') & 0x8000) {
            if (snakeDir != LEFT) {
                snakeDir = RIGHT;
            }
        }

        auto currentTime = chrono::steady_clock::now();

        if (currentTime - lastMoveTime >= chrono::milliseconds(300)) {
            lastMoveTime = currentTime;

            // Проверяем, съела ли змейка еду.
            if (snakeX[0] == foodX && snakeY[0] == foodY) {
                if (snakeLength < maxSnakeLength) {
                    ++snakeLength;

                    if (!placeFood()) {
                        isRunning = false;
                    }
                }
            }

            // Перемещаем тело змейки.
            for (int segmentIndex = snakeLength - 2; segmentIndex >= 0; --segmentIndex) {
                snakeX[segmentIndex + 1] = snakeX[segmentIndex];
                snakeY[segmentIndex + 1] = snakeY[segmentIndex];
            }

            // Перемещаем голову змейки.
            if (snakeDir == UP) {
                --snakeY[0];
            }

            if (snakeDir == DOWN) {
                ++snakeY[0];
            }

            if (snakeDir == RIGHT) {
                ++snakeX[0];
            }

            if (snakeDir == LEFT) {
                --snakeX[0];
            }

            // Проверяем столкновение со стенами.
            if (snakeX[0] == 0 || snakeY[0] == 0 ||
                snakeX[0] == WIDTH - 2 || snakeY[0] == HEIGHT - 1) {
                isRunning = false;
            }

            // Проверяем столкновение с собственным телом.
            for (int segmentIndex = 1; segmentIndex < snakeLength; ++segmentIndex) {
                if (snakeX[0] == snakeX[segmentIndex] &&
                    snakeY[0] == snakeY[segmentIndex]) {
                    isRunning = false;
                    break;
                }
            }

            drawMap();
        }

        this_thread::sleep_for(chrono::milliseconds(1));
    }

    gotoxy(1, HEIGHT / 2);
    cout << "YOUR SCORE IS " << snakeLength;

    gotoxy(0, HEIGHT + 1);

    return 0;
}
