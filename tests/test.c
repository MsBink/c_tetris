#include <check.h>
#include "cli.h"
#include "defs.h"
#include "backend.h"

START_TEST(TEST_01) {
    GameState_t *state = getGameState();
    userInput(Start, false);
    GameInfo_t info = updateCurrentState();
    int pause_cpy = info.pause;
    userInput(Pause, false);
    info = updateCurrentState();
    ck_assert_int_ne(info.pause, pause_cpy);
    ck_assert_int_eq(state->stat, MOVING);
    ck_assert_ptr_nonnull(info.field);
    ck_assert_ptr_nonnull(info.next);
    userInput(Terminate, false);
}

START_TEST(TEST_02) {
    GameState_t *state = getGameState();
    userInput(Start, false);
    updateCurrentState();
    int x_cpy = state->curr_fig.x;
    userInput(Left, false);
    ck_assert_int_eq(state->curr_fig.x, x_cpy - 1);
    x_cpy = state->curr_fig.x;
    userInput(Right, false);
    ck_assert_int_eq(state->curr_fig.x, x_cpy + 1);
    int y_cpy = state->curr_fig.y;
    userInput(Down, false);
    ck_assert_int_eq(state->curr_fig.y, y_cpy + 1);
    int r_cpy = state->curr_fig.r;
    userInput(Action, false);
    ck_assert_int_eq(state->curr_fig.r, r_cpy + 1);
    userInput(Terminate, false);
}

START_TEST(TEST_03) {
    GameState_t *state = getGameState();
    userInput(Start, false);
    updateCurrentState();
    int r_cpy = state->curr_fig.r;
    userInput(Action, false);
    ck_assert_int_eq(state->curr_fig.r, r_cpy + 1);
    r_cpy = state->curr_fig.r;
    userInput(Action, false);
    ck_assert_int_eq(state->curr_fig.r, r_cpy + 1);
    r_cpy = state->curr_fig.r;
    userInput(Action, false);
    ck_assert_int_eq(state->curr_fig.r, r_cpy + 1);
    r_cpy = state->curr_fig.r;
    userInput(Action, false);
    ck_assert_int_eq(state->curr_fig.r, r_cpy + 1);
    userInput(Terminate, false);
}

START_TEST(TEST_04) {
    userInput(Start, false);
    updateCurrentState();
    ck_assert_int_eq(is_fit(0, 0, 5, 0), true);
    ck_assert_int_eq(is_fit(0, 0, -2, 0), false);
    userInput(Terminate, false);
}

START_TEST(TEST_05) {
    GameState_t *state = getGameState();
    userInput(Start, false);
    state->next_id = 0;
    GameInfo_t *info = getInfo();
    for(int i = 0; i < WIDTH; i++) {
        info->field[2][i] = 1;    
    }
    updateCurrentState();
    ck_assert_int_eq(state->stat, GAMEOVER);
    userInput(Start, false);
    ck_assert_int_eq(state->stat, INIT);
    ck_assert_ptr_null(info->field);
    userInput(Terminate, false);
}

START_TEST(TEST_06) {
    GameState_t *state = getGameState();
    userInput(Start, false);
    state->next_id = 0;
    GameInfo_t *info = getInfo();
    for(int i = 1; i < WIDTH; i++) {
        info->field[19][i] = 1;    
    }
    updateCurrentState();
    ck_assert_int_eq(state->stat, MOVING);
    state->curr_fig.x = -1;
    state->curr_fig.y = 15;
    userInput(Down, false);
    state->time = INIT_SPEED;
    updateCurrentState();
    ck_assert_int_eq(info->field[19][0] != 0, true);
    ck_assert_int_eq(state->stat, MOVING);
    userInput(Terminate, false);
}

START_TEST(TEST_07) {
    GameState_t *state = getGameState();
    userInput(Start, false);
    state->next_id = 0;
    updateCurrentState();
    int y_cpy = state->curr_fig.y;
    state->time = INIT_SPEED;
    updateCurrentState();
    ck_assert_int_ne(state->curr_fig.y, y_cpy);
    userInput(Terminate, false);
}

START_TEST(TEST_08) {
    GameState_t *state = getGameState();
    userInput(Start, false);
    state->next_id = 0;
    GameInfo_t *info = getInfo();
    for(int i = 1; i < WIDTH; i++) {
        info->field[2][i] = 1;    
    }
    updateCurrentState();
    info->score = 200;
    ck_assert_int_eq(state->stat, GAMEOVER);
    int score_cpy = info->high_score;
    userInput(Start, false);
    userInput(Start, false);
    updateCurrentState();
    ck_assert_int_eq(state->stat, MOVING);
    
    ck_assert_int_ne(score_cpy, info->high_score);
    userInput(Terminate, false);
}

int main() {
    Suite *s21_suite = suite_create("s21_test");
    TCase *s21_tcase = tcase_create("s21_test");

    tcase_add_test(s21_tcase, TEST_01);
    tcase_add_test(s21_tcase, TEST_02);
    tcase_add_test(s21_tcase, TEST_03);
    tcase_add_test(s21_tcase, TEST_04);
    tcase_add_test(s21_tcase, TEST_05);
    tcase_add_test(s21_tcase, TEST_06);
    tcase_add_test(s21_tcase, TEST_07);
    tcase_add_test(s21_tcase, TEST_08);
    suite_add_tcase(s21_suite, s21_tcase);

    SRunner *s21_sr = srunner_create(s21_suite);

    srunner_run_all(s21_sr, CK_NORMAL);

    int failed = srunner_ntests_failed(s21_sr);

    srunner_free(s21_sr);

    return (failed) ? 1 : 0;

}