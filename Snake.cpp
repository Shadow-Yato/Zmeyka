#include <iostream>

const int WIDTH = 17;
const int HEIGHT = 10;
const int MAX_LEN_SNAKE = (WIDTH - 3) * (HEIGHT - 2);

const int UP = 0;
const int DOWN = 1;
const int LEFT = 2;
const int RIGHT = 3;

int snake_dir = DOWN;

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

char shake = 'O';   
int shake_x[MAX_LEN_SNAKE] = { 0 };
int shake_y[MAX_LEN_SNAKE] = { 0 };
int snake_len = 1;


int main()
{
	snake_x[0] = WIDTH / 2;
	snake_y[0] = HEIGHT / 2;
    
	while (isRunning) {

        if (GetKeyState('W') & 0x8000)
        {
            if (snake_dir != DOWN) {
                snake_dir = UP;
            }
        }
        if (GetKeyState('A') & 0x8000)
        {
            if (snake_dir != RIGHT) {
                snake_dir = LEFT;
            }
        }
        if (GetKeyState('S') & 0x8000)
        {
            if (snake_dir != UP) {
                snake_dir = DOWN;
            }
        }
        if (GetKeyState('D') & 0x8000)
        {
            if (snake_dir != LEFT) {
                snake_dir = RIGHT;
            }
        }
		for (int i = 0; i < snake_len; ++i) {
			map[snake_y[i] * WIDTH + snake_x[i]] = snake;
		}
		std::count << map;
	}
}

