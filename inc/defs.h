#ifndef _S21_DEFS_H_
#define _S21_DEFS_H_

#define WIDTH 10
#define HEIGHT 20
#define INIT_SPEED 30
#define ADD_INFO_BORDER 32

#define KEY_ESCAPE 27
#define KEY_SPACE 32
#define S21_KEY_ENTER 10
#define TETROMINO                                                      \
  {{".X..", ".X..", ".X..", ".X.."}, {"..X.", ".XX.", ".X..", "...."}, \
   {".X..", ".XX.", "..X.", "...."}, {".XX.", ".XX.", "....", "...."}, \
   {"..X.", ".XX.", "..X.", "...."}, {".XX.", "..X.", "..X.", "...."}, \
   {".XX.", ".X..", ".X..", "...."}}

#define INIT 0
#define SPAWN 1
#define MOVING 2
#define SHIFTING 3
#define ATTACHING 4
#define GAMEOVER 5

typedef enum {
  Start,
  Pause,
  Terminate,
  Left,
  Right,
  Up,
  Down,
  Action
} UserAction_t;

/**
    @brief Вспомогательная структура для хранения данных о фигуре
    @param x x-координата
    @param y y-координата
    @param r положение фигуры
    @param id id текущ. фигуры
*/
typedef struct {
  int x;
  int y;
  int r;
  int id;
} FigInfo_t;

/**
    @brief Вспомогательная структура для действий с полем
    @param time кол-во тиков в данный момент времени
    @param curr_fig хар-ки фигуры, которой управляет игрок
    @param next_id id следующ. фигуры
    @param stat Состояние игры
*/
typedef struct {
  int time;
  FigInfo_t curr_fig;
  int next_id;
  int stat;
} GameState_t;

typedef struct {
  int **field;
  int **next;
  int score;
  int high_score;
  int level;
  int speed;
  int pause;
} GameInfo_t;

#endif