#include "backend.h"

static GameState_t game_state = {0, {0, 0, 0, 0}, 0, 0};
static GameInfo_t game_info = {NULL, NULL, 0, 0, 1, INIT_SPEED, 0};

GameState_t *getGameState() { return &game_state; }

GameInfo_t *getInfo() { return &game_info; }

GameInfo_t updateCurrentState() { return handler_update(); }

void userInput(UserAction_t action, bool hold) {
  hold ^= 1;
  handler(action);
}

void handler(int action) {
  switch (game_state.stat) {
    case MOVING:
      handle_moving(action);
      break;
    case GAMEOVER:
      handle_over(action);
      break;
    case INIT:
      handle_start(action);
      break;
  }
  if (action == Terminate) {
    if (game_info.score > game_info.high_score) {
      set_score();
    }
    free_data();
    game_state.stat = GAMEOVER;
  }
}

GameInfo_t handler_update() {
  if (game_state.time % game_info.speed == 0) {
    bool stay = game_state.stat != INIT && game_state.stat != GAMEOVER;

    while (stay) {
      if (game_state.stat == MOVING) game_state.stat = SHIFTING;
      switch (game_state.stat) {
        case SPAWN:
          handle_spawn(&stay);
          break;
        case SHIFTING:
          handle_shifting(&stay);
          break;
        case ATTACHING:
          handle_attaching();
          break;
      }
    }
  }
  if ((!game_info.pause && game_state.stat != INIT) ||
      (game_state.time % game_info.speed == 0 && game_state.stat == MOVING))
    game_state.time++;
  return game_info;
}

void handle_start(int action) {
  if (action == Start) {
    game_info.field =
        calloc(1, sizeof(int *) * HEIGHT + sizeof(int) * WIDTH * HEIGHT);
    int *ptr = (int *)(game_info.field + HEIGHT);
    for (int i = 0; i < HEIGHT; i++) game_info.field[i] = ptr + WIDTH * i;
    game_info.next = calloc(1, sizeof(int *) * 4 + 4 * 4 * sizeof(int));
    ptr = (int *)(game_info.next + 4);
    for (int i = 0; i < 4; i++) game_info.next[i] = ptr + 4 * i;
    game_state.stat = SPAWN;
    game_state.next_id = rand() % 7;
    game_info.high_score = get_score();
  }
}

void handle_spawn(bool *stay) {
  game_state.curr_fig.id = game_state.next_id;
  game_state.next_id = rand() % 7;
  game_state.curr_fig.x = WIDTH / 2 - 1;
  game_state.curr_fig.y = 0;
  game_state.curr_fig.r = 0;
  game_state.stat = MOVING;
  *stay = false;
  for (int px = 0; px < 4; px++) {
    for (int py = 0; py < 4; py++) {
      mvprintw(py + 3, (px + 11) * 2 + 1, "%c", ' ');
      mvprintw(py + 3, (px + 11) * 2 + 2, "%c", ' ');
    }
  }
  if (!(is_fit(game_state.curr_fig.id, 0, game_state.curr_fig.x, 0)))
    game_state.stat = GAMEOVER;
}

void handle_moving(int action) {
  if (action == Pause || game_info.pause) {
    game_info.pause ^= action == Pause;
  } else {
    if (action == Down) {
      int flag = is_fit(game_state.curr_fig.id, game_state.curr_fig.r,
                        game_state.curr_fig.x, game_state.curr_fig.y + 1);
      game_state.curr_fig.y += flag;
      if (!flag) game_state.stat = ATTACHING;
      game_state.time = 1;
    }
    if (action == Left)
      game_state.curr_fig.x -=
          is_fit(game_state.curr_fig.id, game_state.curr_fig.r,
                 game_state.curr_fig.x - 1, game_state.curr_fig.y);

    if (action == Right)
      game_state.curr_fig.x +=
          is_fit(game_state.curr_fig.id, game_state.curr_fig.r,
                 game_state.curr_fig.x + 1, game_state.curr_fig.y);

    if (action == Action && game_state.curr_fig.id != 3)
      game_state.curr_fig.r +=
          is_fit(game_state.curr_fig.id, game_state.curr_fig.r + 1,
                 game_state.curr_fig.x, game_state.curr_fig.y);
  }
}

void handle_shifting(bool *stay) {
  if (is_fit(game_state.curr_fig.id, game_state.curr_fig.r,
             game_state.curr_fig.x, game_state.curr_fig.y + 1)) {
    game_state.curr_fig.y++;
    game_state.stat = MOVING;
    *stay = false;
  } else
    game_state.stat = ATTACHING;
}

void handle_attaching() {
  char tetromino[7][4][5] = TETROMINO;
  game_state.stat = SPAWN;
  int *lines = calloc(1, sizeof(int) * 4), top = -1;
  for (int px = 0; px < 4; px++) {
    for (int py = 0; py < 4; py++) {
      int pi = rotate(py, px, game_state.curr_fig.r);
      if (tetromino[game_state.curr_fig.id][pi / 4][pi % 4] == 'X') {
        game_info
            .field[game_state.curr_fig.y + py][game_state.curr_fig.x + px] =
            game_state.curr_fig.id + 1;
      }
    }
  }
  for (int py = 0; py < 4 && (py + game_state.curr_fig.y) < HEIGHT; py++) {
    bool full = 1;
    for (int px = 0; px < WIDTH; px++) {
      full &= game_info.field[game_state.curr_fig.y + py][px] != 0;
    }
    if (full) lines[++top] = game_state.curr_fig.y + py;
  }
  for (int i = 0; i <= top; i++) {
    for (int px = 0; px < WIDTH; px++) {
      for (int py = lines[i]; py > 0; py--) {
        game_info.field[py][px] = game_info.field[py - 1][px];
      }
      game_info.field[0][px] = 0;
    }
  }
  if (top != -1) {
    game_info.score += (2 << top) * 100 - 100;
    game_info.level = game_info.score > 5400 ? 10 : game_info.score / 600 + 1;
    game_info.speed = INIT_SPEED - ((game_info.level - 1) * 2);
  }
  free(lines);
}

void handle_over(int action) {
  if (action == Start) {
    free_data();
    game_state.stat = INIT;
    game_info.level = 1;
    if (game_info.score > game_info.high_score) {
      set_score();
    }
    game_info.score = 0;
    game_state.stat = INIT;
    game_info.pause = 0;
    game_state.time = 0;
    ungetch('\n');
  }
}

void set_score() {
  FILE *file = fopen("./score.txt", "w");
  if (file) {
    fprintf(file, "%d", game_info.score);
    fclose(file);
  }
}

int get_score() {
  FILE *file = fopen("./score.txt", "r");
  int score = 0;
  if (file) {
    fscanf(file, "%d", &score);
    fclose(file);
  }
  return score;
}

void free_data() {
  if (game_info.field) {
    free(game_info.field);
    game_info.field = NULL;
    free(game_info.next);
    game_info.next = NULL;
  }
}

bool is_fit(int nTetromino, int nRotation, int nPosX, int nPosY) {
  bool res = 1;
  char tetromino[7][4][5] = TETROMINO;
  for (int py = 0; py < 4 && res; py++) {
    for (int px = 0; px < 4 && res; px++) {
      int pi = rotate(py, px, nRotation);
      int fieldIndex = nPosX + px + (nPosY + py) * WIDTH;

      if ((nPosX + px >= WIDTH || nPosY + py >= HEIGHT || nPosX + px < 0) &&
          tetromino[nTetromino][pi / 4][pi % 4] == 'X') {
        res = 0;
      } else if ((tetromino[nTetromino][pi / 4][pi % 4] == 'X') &&
                 (game_info.field[fieldIndex / WIDTH][fieldIndex % WIDTH] !=
                  0)) {
        res = 0;
      }
    }
  }
  return res;
}

int rotate(int fig_y, int fig_x, int fig_r) {
  int val = 0;
  switch (fig_r % 4) {
    case 0:
      val = fig_y * 4 + fig_x;
      break;
    case 1:
      val = 12 + fig_y - (fig_x * 4);
      break;
    case 2:
      val = 15 - fig_x - (fig_y * 4);
      break;
    case 3:
      val = 3 - fig_y + (fig_x * 4);
      break;
  }
  return val;
}