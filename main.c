#include <curses.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define DELAY 100 // delay input polling 

// Direction constants
#define UP    0
#define RIGHT 1
#define DOWN  2
#define LEFT  3

// Game board dimensions (walls included)
#define WIDTH  40
#define HEIGHT 20

// Maximum snake length (limited by game logic)
#define MAX_SNAKE 256

int snake_x[MAX_SNAKE];  // X positions of snake segment
int snake_y[MAX_SNAKE];  // Y positions of snake segment
int snake_length;
int food_x, food_y;
int direction;
int score;


void place_food() {
  // random position avoding walls, floor, ceiling
  food_x = rand() % (WIDTH - 2) + 1;
  food_y = rand() % (HEIGHT - 2) + 1;

  // doesn't overlap snake
  for (int i = 0; i < snake_length; i++) {
    if (snake_x[i] == food_x && snake_y[i] == food_y) {
      place_food();  // Try again recursively
      return;
    }
  }
}

void init_game() {
  snake_length = 3;
  score = 0;
  direction = RIGHT;

  snake_x[0] = WIDTH / 2;
  snake_y[0] = HEIGHT / 2;

  // Initialise body segments to the left of the head
  for (int i = 1; i < snake_length; i++) {
    snake_x[i] = snake_x[i - 1] - 1;
    snake_y[i] = snake_y[i - 1];
  }

  place_food();
}

void draw() {
  clear();

  for (int x = 0; x < WIDTH; x++) {
    mvaddch(0, x, '-'); // top
    mvaddch(HEIGHT - 1, x, '-'); // bottom
  }

  for (int y = 0; y < HEIGHT; y++) {
    mvaddch(y, 0, '|'); // left
    mvaddch(y, WIDTH - 1, '|'); // right
  }

  mvaddch(snake_y[0], snake_x[0], 'O');

  for (int i = 1; i < snake_length; i++) {
    mvaddch(snake_y[i], snake_x[i], 'o');
  }

  mvaddch(food_y, food_x, '*');

  mvprintw(HEIGHT, 0, "Score: %d", score);
  
  refresh();
}

int check_collision() {
  // check within bounds
  if (snake_x[0] <= 0 || snake_x[0] >= WIDTH - 1 ||
      snake_y[0] <= 0 || snake_y[0] >= HEIGHT - 1) {
    return 1;
  }

  // self collision
  for (int i = 1; i < snake_length; i++) {
    if (snake_x[0] == snake_x[i] && snake_y[0] == snake_y[i]) {
      return 1;
    }
  }

  return 0;  // No collision
}

void move_snake() {
  // Shift segments to the right (tail) and move the head
  for (int i = snake_length - 1; i > 0; i--) {
    snake_x[i] = snake_x[i - 1];
    snake_y[i] = snake_y[i - 1];
  }

  switch (direction) {
    case UP:    snake_y[0]--; break;
    case DOWN:  snake_y[0]++; break;
    case LEFT:  snake_x[0]--; break;
    case RIGHT: snake_x[0]++; break;
  }

  // if the snake eats food
  if (snake_x[0] == food_x && snake_y[0] == food_y) {
    snake_length++;
    score += 10;
    place_food();
  }
}

int game_loop() {
  int ch = getch();

  // quit
  if (ch == 'q') {
    return 1;
  }

  switch (ch) {
  case KEY_UP:
    if (direction != DOWN) direction = UP;
    break;
  case KEY_DOWN:
    if (direction != UP) direction = DOWN;
    break;
  case KEY_LEFT:
    if (direction != RIGHT) direction = LEFT;
    break;
  case KEY_RIGHT:
    if (direction != LEFT) direction = RIGHT;
    break;
  }

  move_snake();

  // check for collisions
  if (check_collision()) {
    mvprintw(HEIGHT + 1, 0, "Game Over! Score: %d. Press 'r' to play again, or 'q' to quit.", score);
    refresh();

    while (1) {
      int key = getch();
      if (key != ERR) {
	if (key == 'q') {
	  return 1;
        }
        if (key == 'r') {
	  init_game();
	  return 0;
	}
      }
    }
  }

  // update state
  draw();
  return 0;
}

int main() {
  // random seed for food placement
  srand(time(NULL));

  initscr();
  noecho(); // hide text key presses
  curs_set(0); // hide the cursor
  keypad(stdscr, TRUE); // enable arrow keys and special keys
  timeout(DELAY); // game speed and set getch() to non-blocking

  init_game();

  while (1) {
    if (game_loop() == 1) {
      break;
    }

  }

  // clean up
  endwin();
  return 0;
}
