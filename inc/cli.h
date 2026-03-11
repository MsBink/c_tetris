#ifndef _S21_CLI_H_
#define _S21_CLI_H_
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#include "cli.h"
#include "defs.h"

/**
 * @ingroup front
    Выполняет все функции по подготовке игрового поля
    Отрисовывает границы, инициализирует экран для ncurses
    И задает настройки
*/
void init_screen();

/**
 * @ingroup front
    Производит мапинг для нажатой кнопки и действия в перечисляемом типе
   UserAction_t
*/
int get_action();

/**
 * @ingroup front
    Обновляет отрисовку поля
*/
void refresh_field(GameInfo_t info, GameState_t g_state);

/**
 * @ingroup front
    Очищает ресурсы
*/
void free_data();

/**
 * @ingroup front
    Выводит сообщение о проигрыше
*/
void print_end_msg();

/**
 * @ingroup front
    @brief Отрисовывает фигуру
    @param x х-координата
    @param y y-координата
    @param р Положение фигуры
    @param id id фигуры
*/
void draw_figure(int x, int y, int r, int id);

/**
 * @ingroup front
    Функция для доступа к статической переменной типа GameState_t
*/
GameState_t *getGameState();

/**
 * @ingroup front
    @brief Функция пользовательского ввода
    @param action тип действия
    @param hold удержание(не используется)
*/
void userInput(UserAction_t action, bool hold);

/**
 * @ingroup front
    Обновляет состояние поля и производит тик
*/
GameInfo_t updateCurrentState();

/**
 * @ingroup front
    @brief Производит смену положения фигуры
    @param fig_x х-координата в рамках представления фигуры 4x4
    @param fig_y y-координата в рамках представления фигуры 4x4
    @param fig_r необходимое положение
*/
int rotate(int fig_y, int fig_x, int fig_r);

#endif