#define WIDTH 4
#define HEIGHT 4
#define TRUE 1
#define PADDING 4
#define MAX_NUMBER_SIZE 12

#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

_Bool is_lose();
int random_number(int min, int max);
void add_number();
void draw();

void reverse_rows();
void transpose();
void move_up();
void move_down();
void move_left();
void move_right();

int map[HEIGHT][WIDTH];

int main() {
  initscr();
  noecho();
  cbreak();
  keypad(stdscr, TRUE);
  srand(time(NULL));

  int ch;
  do {
    draw();
    refresh();
    if (ch == KEY_UP) {
      move_up();
    } else if (ch == KEY_DOWN) {
      move_down();
    } else if (ch == KEY_LEFT) {
      move_left();
    } else if (ch == KEY_RIGHT) {
      move_right();
    }
    add_number();
    if (is_lose()) {
      break;
    }
  } while ((ch = getch()) != KEY_F(1));

  clear();
  printw("You lost.");
  refresh();
  getch();
  endwin();
}

void draw() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      char buffer[MAX_NUMBER_SIZE];
      snprintf(buffer, sizeof(buffer), "%d", map[i][j]);
      mvprintw(PADDING * i / 2, PADDING * j, "%s", buffer);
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

void move_up() {
  transpose();
  reverse_rows();
  move_right();
  reverse_rows();
  transpose();
};

void move_down() {
  transpose();
  move_right();
  transpose();
};

void move_left() {
  reverse_rows();
  move_right();
  reverse_rows();
};

// TODO: rewrite move function
void move_right() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = WIDTH - 2; j >= 0; j--) {
      for (int k = j; k < WIDTH - 1; k++) {
        int curr = map[i][k];
        int next = map[i][k + 1];
        if (!curr) {
          continue;
        }
        if (!next) {
          map[i][k + 1] = curr;
          map[i][k] = 0;
        } else if (curr == next) {
          map[i][k + 1] *= 2;
          map[i][k] = 0;
        } else {
          break;
        }
      }
    }
  }
};

void add_number() {
  int x, y;
  while (map[(y = random_number(0, HEIGHT - 1))][x = random_number(0, WIDTH - 1)]) {
  }
  map[y][x] = 2;
}

_Bool is_lose() {
  _Bool ans = true;
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (!map[i][j]) {
        ans = false;
      }
    }
  }
  return ans;
}

int random_number(int min, int max) { return rand() % (max - min + 1) + min; }
