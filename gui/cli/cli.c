
#include "cli.h"

int main() {
  srand(time(NULL));
  init_screen();
  GameInfo_t info;
  GameState_t *state;
  int action = -1;
  while (action != Terminate) {
    action = get_action();
    if (action != ERR) userInput((UserAction_t)action, false);
    info = updateCurrentState();
    state = getGameState();
    refresh_field(info, *state);
    napms(25);
  }
  endwin();
  return 0;
}

void init_screen() {
  initscr();
  cbreak();
  keypad(stdscr, 1);
  noecho();
  curs_set(0);
  nodelay(stdscr, 1);

  start_color();
  init_pair(0, COLOR_RED, COLOR_RED);
  init_pair(1, COLOR_RED, COLOR_RED);
  init_pair(2, COLOR_BLUE, COLOR_BLUE);
  init_pair(3, COLOR_CYAN, COLOR_CYAN);
  init_pair(4, COLOR_GREEN, COLOR_GREEN);
  init_pair(5, COLOR_MAGENTA, COLOR_MAGENTA);
  init_pair(6, COLOR_YELLOW, COLOR_YELLOW);
  init_pair(7, COLOR_WHITE, COLOR_WHITE);

  for (int y = 0; y < HEIGHT + 2; y++) {
    printw("\n");
    for (int x = 0; x < ADD_INFO_BORDER; x++) {
      printw("%c",
             (y == 0 || x == 0) || (x == WIDTH * 2 + 1 || y == HEIGHT + 1 ||
                                    x == ADD_INFO_BORDER - 1)
                 ? '#'
                 : ' ');
    }
  }
  mvprintw(8, 24, "SCORE");
  mvprintw(11, 24, "LEVEL");
  mvprintw(14, 24, "BEST");
  mvprintw(15, 24, "SCORE");
  refresh();
}

int get_action() {
  int action = -1;
  int keys[] = {S21_KEY_ENTER, KEY_BACKSPACE, KEY_ESCAPE, KEY_LEFT,
                KEY_RIGHT,     KEY_UP,        KEY_DOWN,   KEY_SPACE};
  int c = getch();
  for (int i = 0; i < 8; i++) {
    if (keys[i] == c) action = i;
  }
  return action;
}

void refresh_field(GameInfo_t info, GameState_t g_state) {
  mvprintw(9, 24, "%-6d", info.score);
  mvprintw(12, 24, "%-2d", info.level);
  mvprintw(16, 24, "%-6d", info.high_score);
  if (info.field) {
    for (int y = 0; y < HEIGHT; y++) {
      for (int x = 0; x < WIDTH; x++) {
        attron(COLOR_PAIR(info.field[y][x]));
        mvprintw(y + 2, 2 * x + 1, " ");
        mvprintw(y + 2, 2 * x + 2, " ");
        attroff(COLOR_PAIR(info.field[y][x]));
      }
    }

    draw_figure(g_state.curr_fig.x, g_state.curr_fig.y, g_state.curr_fig.r,
                g_state.curr_fig.id);
    draw_figure(11, 1, 0, g_state.next_id);
  }
  if (!info.field) {
    mvprintw(10, 1, "PRESS ENTER TO START");
  } else if (g_state.stat == GAMEOVER)
    print_end_msg();
  else if (info.pause)
    mvprintw(10, 6, "GAME PAUSED");
  refresh();
}

void print_end_msg() {
  mvprintw(9, 6, "GAMEOVER");
  mvprintw(10, 1, "PRESS ENTER TO START");
  mvprintw(11, 10, "OR");
  mvprintw(12, 6, "ESC TO LEAVE");
}

void draw_figure(int x, int y, int r, int id) {
  char tetromino[7][4][5] = TETROMINO;
  for (int px = 0; px < 4; px++) {
    for (int py = 0; py < 4; py++) {
      int pi = rotate(py, px, r);
      if (tetromino[id][pi / 4][pi % 4] == 'X') {
        attron(COLOR_PAIR(id + 1));
        mvprintw(y + py + 2, (x + px) * 2 + 1, " ");
        mvprintw(y + py + 2, (x + px) * 2 + 2, " ");
        attroff(COLOR_PAIR(id + 1));
      }
    }
  }
}