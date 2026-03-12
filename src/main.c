#include <math.h>
#include <ncurses.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 4
#define HEIGHT 4
#define PADDING 4
#define MAX_NUMBER_SIZE 12
#define ESCAPE 27

int ch;
int score = 0;
int map[HEIGHT][WIDTH];

// Utility
void configure_colors();
void draw();
bool is_lose();
int random_number(int min, int max);
void add_number();
int get_number_color(int num);

// Move functions
void slide_left(int *row);
void reverse_rows();
void transpose();
void move_map();
void move_up();
void move_down();
void move_right();
void move_left();

int main() {
  initscr();
  configure_colors();
  noecho();
  cbreak();
  keypad(stdscr, TRUE);
  srand(time(NULL));

  draw();
  refresh();

  while ((ch = getch()) != ESCAPE) {
    if (ch == KEY_UP) {
      move_up();
    } else if (ch == KEY_DOWN) {
      move_down();
    } else if (ch == KEY_LEFT) {
      move_left();
    } else if (ch == KEY_RIGHT) {
      move_right();
    }
    if (is_lose()) {
      break;
    }
    add_number();
    draw();
    refresh();
  };

  clear();
  printw("You lost. Score: %d\n", score);
  refresh();
  getch();

  endwin();
}

int get_number_color(int num) {
  if (num == 0) {
    return 0;
  }
  return (int)log2(num) % 6;
};

void configure_colors() {
  if (has_colors() == FALSE) {
    endwin();
    printf("Your terminal does not support color\n");
    exit(1);
  }
  start_color();
  init_pair(0, COLOR_RED, COLOR_BLACK);
  init_pair(1, COLOR_YELLOW, COLOR_BLACK);
  init_pair(2, COLOR_GREEN, COLOR_BLACK);
  init_pair(3, COLOR_BLUE, COLOR_BLACK);
  init_pair(4, COLOR_CYAN, COLOR_BLACK);
  init_pair(5, COLOR_WHITE, COLOR_BLACK);
}

void draw() {
  clear();
  printw("Score: %d\n", score);
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int num = map[i][j];
      int color = get_number_color(num);
      int x = PADDING * j;
      int y = PADDING * (i + 1) / 2;
      char buffer[MAX_NUMBER_SIZE];
      snprintf(buffer, sizeof(buffer), "%d", num);
      attron(COLOR_PAIR(color));
      mvprintw(y, x, "%s", buffer);
      attroff(COLOR_PAIR(color));
    }
  }
}

void transpose() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = i + 1; j < WIDTH; j++) {
      int temp = map[i][j];
      map[i][j] = map[j][i];
      map[j][i] = temp;
    }
  }
}

void reverse_rows() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH / 2; j++) {
      int temp = map[i][j];
      map[i][j] = map[i][WIDTH - j - 1];
      map[i][WIDTH - j - 1] = temp;
    }
  }
}

void slide_left(int *row) {
  int temp[WIDTH] = {0};
  int j = 0;
  for (int i = 0; i < WIDTH; i++) {
    if (row[i]) {
      temp[j++] = row[i];
    }
  }
  for (int i = 0; i < j - 1; i++) {
    if (temp[i] == temp[i + 1] && temp[i] != 0) {
      temp[i] *= 2;
      temp[i + 1] = 0;
      score += temp[i];
      i++;
    }
  }
  int write = 0;
  for (int i = 0; i < j; i++) {
    if (temp[i]) {
      row[write++] = temp[i];
    }
  }
  for (; write < WIDTH; write++) {
    row[write] = 0;
  }
}

void move_left() {
  for (int i = 0; i < HEIGHT; i++) {
    slide_left(map[i]);
  }
};

void move_up() {
  transpose();
  move_left();
  transpose();
};

void move_down() {
  transpose();
  reverse_rows();
  move_left();
  reverse_rows();
  transpose();
};

void move_right() {
  reverse_rows();
  move_left();
  reverse_rows();
};

void add_number() {
  int x, y;
  while (map[(y = random_number(0, HEIGHT - 1))][x = random_number(0, WIDTH - 1)]) {
  }
  map[y][x] = 2;
}

bool is_lose() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (!map[i][j]) {
        return false;
      }
    }
  }
  return true;
}

int random_number(int min, int max) { return rand() % (max - min + 1) + min; }
