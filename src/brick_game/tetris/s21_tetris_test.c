#include "s21_tetris.h"

#include <check.h>
#include <stdio.h>

START_TEST(test_get_block_location) {
  block_location actual = get_block_location(0, 0, 0);
  ck_assert_int_eq(actual.col, 0);
  ck_assert_int_eq(actual.col, 0);
}
END_TEST

START_TEST(test_random_tetromino) {
  int actual = random_tetromino();
  ck_assert_int_gt(actual, -1);
  ck_assert_int_lt(actual, 8);
}
END_TEST

START_TEST(test_get_speed) {
  GameInfo_t game;
  game.level = 5;
  int actual = get_speed(&game);
  ck_assert_int_eq(actual, 125000);
}
END_TEST

START_TEST(test_init_field) {
  GameInfo_t *game = malloc(sizeof(GameInfo_t));
  init_field(game);
  for (int i = 0; i < FIELD_HEIGHT; i++) {
    for (int j = 0; j < FIELD_WIDTH; j++) {
      ck_assert_int_eq(game->field[i][j], TC_EMPTY);
    }
  }
  for (int i = 0; i < FIELD_HEIGHT; i++) {
    free(game->field[i]);
  }
  free(game->field);
  free(game);
}
END_TEST

START_TEST(test_init_next) {
  GameInfo_t *game = malloc(sizeof(GameInfo_t));
  init_next(game);
  for (int i = 0; i < NEXT_FIELD_W_H; i++) {
    for (int j = 0; j < NEXT_FIELD_W_H; j++) {
      ck_assert_int_eq(game->next[i][j], TC_EMPTY);
    }
  }
  for (int i = 0; i < NEXT_FIELD_W_H; i++) {
    free(game->next[i]);
  }
  free(game->next);
  free(game);
}
END_TEST

START_TEST(test_init_tetris_game) {
  GameInfo_t *game = init_tetris_game();

  ck_assert_int_eq(game->level, 1);
  ck_assert_int_eq(game->high_score, 0);
  ck_assert_int_eq(game->score, 0);
  ck_assert_int_eq(game->pause, 0);
  ck_assert_int_eq(game->speed, DEFAULT_SPEED);

  delete_game(game);
}
END_TEST

START_TEST(test_tg_new_falling) {
  moving_block moving_block;
  tg_new_falling(&moving_block);

  ck_assert_int_gt(moving_block.type, -1);
  ck_assert_int_lt(moving_block.type, 8);

  ck_assert_int_eq(moving_block.ori, 0);
  ck_assert_int_eq(moving_block.loc.col, FIELD_WIDTH - 7);
  ck_assert_int_eq(moving_block.loc.row, 0);
}
END_TEST

START_TEST(test_get_or_set_fitted) {
  bool fitted = get_or_set_fitted(INIT, true);
  ck_assert_int_eq(fitted, true);

  fitted = get_or_set_fitted(UPDATE, false);
  ck_assert_int_eq(fitted, false);

  fitted = get_or_set_fitted(GET, false);
  ck_assert_int_eq(fitted, false);
}
END_TEST

START_TEST(test_connect_next_block) {
  moving_block *block = connect_next_block(INIT);

  ck_assert_int_eq(block->ori, 0);
  block->ori = 1;
  block = connect_next_block(GET);
  ck_assert_int_eq(block->ori, 1);
  free(block);

  block = connect_next_block(INIT);
  ck_assert_int_eq(block->ori, 0);

  free(block);
}
END_TEST

START_TEST(test_connect_current_block) {
  moving_block *block = connect_current_block(INIT);
  ck_assert_int_gt(block->type, -1);
  ck_assert_int_lt(block->type, 8);
  ck_assert_int_eq(block->ori, 0);
  ck_assert_int_eq(block->loc.col, FIELD_WIDTH - 7);
  ck_assert_int_eq(block->loc.row, 0);
  block->ori = 1;
  block = connect_current_block(GET);
  ck_assert_int_gt(block->type, -1);
  ck_assert_int_lt(block->type, 8);
  ck_assert_int_eq(block->ori, 1);
  ck_assert_int_eq(block->loc.col, FIELD_WIDTH - 7);
  ck_assert_int_eq(block->loc.row, 0);

  connect_next_block(INIT);
  block = connect_current_block(UPDATE);
  ck_assert_int_gt(block->type, -1);
  ck_assert_int_lt(block->type, 8);
  ck_assert_int_eq(block->ori, 0);
  ck_assert_int_eq(block->loc.col, FIELD_WIDTH - 7);
  ck_assert_int_eq(block->loc.row, 0);
  free_blocks();
}
END_TEST

START_TEST(test_connect_table) {
  GameInfo_t *game = connect_table(false);
  for (int i = 0; i < FIELD_HEIGHT; i++) {
    for (int j = 0; j < FIELD_WIDTH; j++) {
      ck_assert_int_eq(game->field[i][j], TC_EMPTY);
    }
  }
  game->high_score = 400;
  game = connect_table(true);
  ck_assert_int_eq(game->high_score, 400);

  delete_game(game);
}
END_TEST

START_TEST(test_updateCurrentState) {
  GameInfo_t *game = connect_table(false);

  GameInfo_t current_game = updateCurrentState();
  for (int i = 0; i < FIELD_HEIGHT; i++) {
    for (int j = 0; j < FIELD_WIDTH; j++) {
      ck_assert_int_eq(current_game.field[i][j], TC_EMPTY);
    }
  }

  delete_game(game);
}
END_TEST

START_TEST(test_handle_game_condition) {
  GameInfo_t game;
  game.pause = 0;
  bool gameIsOver = handle_game_condition(&game, Terminate, false);
  ck_assert_int_eq(gameIsOver, true);

  gameIsOver = handle_game_condition(&game, Terminate, true);
  ck_assert_int_eq(gameIsOver, true);

  handle_game_condition(&game, Pause, false);
  ck_assert_int_eq(game.pause, 1);

  handle_game_condition(&game, Start, false);
  ck_assert_int_eq(game.pause, 0);
}
END_TEST

START_TEST(test_handle_gravity) {
  moving_block *block = connect_current_block(INIT);
  int ticks_till_gravity = 1;
  handle_gravity(&ticks_till_gravity);

  ck_assert_int_eq(ticks_till_gravity, 0);
  handle_gravity(&ticks_till_gravity);
  ck_assert_int_eq(ticks_till_gravity, TICKS_TILL_GRAVITY);
  ck_assert_int_eq(block->loc.row, 1);

  free(block);
}
END_TEST

START_TEST(test_score) {
  GameInfo_t *game = connect_table(false);

  score(game, 1);

  ck_assert_int_eq(game->score, 100);
  ck_assert_int_eq(game->high_score, game->score);
  score(game, 2);
  ck_assert_int_eq(game->score, 400);
  ck_assert_int_eq(game->high_score, game->score);
  score(game, 3);
  ck_assert_int_eq(game->score, 1100);
  ck_assert_int_eq(game->high_score, game->score);
  score(game, 4);
  ck_assert_int_eq(game->score, 2600);
  ck_assert_int_eq(game->high_score, game->score);
  ck_assert_int_eq(game->level, 5);
  ck_assert_int_eq(game->speed, 125000);
  game->score = 100000;
  score(game, 4);
  ck_assert_int_eq(game->level, 10);
  delete_game(game);
}
END_TEST

START_TEST(test_destroy_lines) {
  GameInfo_t *game = connect_table(false);
  destroy_lines(game);
  ck_assert_int_eq(game->score, 0);
  for (int i = FIELD_HEIGHT - 4; i < FIELD_HEIGHT; i++) {
    for (int j = 0; j < FIELD_WIDTH; j++) {
      game->field[i][j] = TC_CELLI;
    }
  }
  destroy_lines(game);
  for (int i = FIELD_HEIGHT - 4; i < FIELD_HEIGHT; i++) {
    for (int j = 0; j < FIELD_WIDTH; j++) {
      ck_assert_int_eq(game->field[i][j], TC_EMPTY);
    }
  }
  ck_assert_int_eq(game->score, 1500);

  delete_game(game);
}
END_TEST

block_location TEST_TETROMINOS[NUM_TETROMINOS][NUM_ORIENTATIONS][TETRIS] = {
    // I
    {{{1, 0}, {1, 1}, {1, 2}, {1, 3}},
     {{0, 2}, {1, 2}, {2, 2}, {3, 2}},
     {{3, 0}, {3, 1}, {3, 2}, {3, 3}},
     {{0, 1}, {1, 1}, {2, 1}, {3, 1}}},
    // J
    {{{0, 0}, {1, 0}, {1, 1}, {1, 2}},
     {{0, 1}, {0, 2}, {1, 1}, {2, 1}},
     {{1, 0}, {1, 1}, {1, 2}, {2, 2}},
     {{0, 1}, {1, 1}, {2, 0}, {2, 1}}},
    // L
    {{{0, 2}, {1, 0}, {1, 1}, {1, 2}},
     {{0, 1}, {1, 1}, {2, 1}, {2, 2}},
     {{1, 0}, {1, 1}, {1, 2}, {2, 0}},
     {{0, 0}, {0, 1}, {1, 1}, {2, 1}}},
    // O
    {{{0, 1}, {0, 2}, {1, 1}, {1, 2}},
     {{0, 1}, {0, 2}, {1, 1}, {1, 2}},
     {{0, 1}, {0, 2}, {1, 1}, {1, 2}},
     {{0, 1}, {0, 2}, {1, 1}, {1, 2}}},
    // S
    {{{0, 1}, {0, 2}, {1, 0}, {1, 1}},
     {{0, 1}, {1, 1}, {1, 2}, {2, 2}},
     {{1, 1}, {1, 2}, {2, 0}, {2, 1}},
     {{0, 0}, {1, 0}, {1, 1}, {2, 1}}},
    // T
    {{{0, 1}, {1, 0}, {1, 1}, {1, 2}},
     {{0, 1}, {1, 1}, {1, 2}, {2, 1}},
     {{1, 0}, {1, 1}, {1, 2}, {2, 1}},
     {{0, 1}, {1, 0}, {1, 1}, {2, 1}}},
    // Z
    {{{0, 0}, {0, 1}, {1, 1}, {1, 2}},
     {{0, 2}, {1, 1}, {1, 2}, {2, 1}},
     {{1, 0}, {1, 1}, {2, 1}, {2, 2}},
     {{0, 1}, {1, 0}, {1, 1}, {2, 0}}},
};

START_TEST(test_put_tetromino) {
  GameInfo_t *game = connect_table(false);
  moving_block *block = connect_current_block(INIT);

  put_tetromino(game, block);

  int col, row;
  for (int i = 0; i < TETRIS; i++) {
    block_location cur_block_location =
        TEST_TETROMINOS[block->type - 1][block->ori][i];
    row = block->loc.row + cur_block_location.row;
    col = block->loc.col + cur_block_location.col;
    ck_assert_int_eq(game->field[row][col], block->type);
  }

  delete_game(game);
  free(block);
}
END_TEST

START_TEST(test_check_fitted) {
  GameInfo_t *game = connect_table(false);
  moving_block *block = connect_current_block(INIT);

  bool fitted = check_fitted(game, block, Action);
  ck_assert_int_eq(fitted, true);

  fitted = check_fitted(game, block, Left);
  ck_assert_int_eq(fitted, true);

  fitted = check_fitted(game, block, Right);
  ck_assert_int_eq(fitted, true);

  fitted = check_fitted(game, block, Terminate);
  ck_assert_int_eq(fitted, true);

  fitted = check_fitted(game, block, Start);
  ck_assert_int_eq(fitted, true);

  fitted = check_fitted(game, block, Pause);
  ck_assert_int_eq(fitted, true);

  fitted = check_fitted(game, block, Up);
  ck_assert_int_eq(fitted, true);

  fitted = check_fitted(game, block, Down);
  ck_assert_int_eq(fitted, true);

  delete_game(game);
  free(block);
}
END_TEST

START_TEST(test_userInput) {
  GameInfo_t *game = connect_table(false);
  moving_block *block = connect_current_block(INIT);

  userInput(Left, false);
  ck_assert_int_eq(get_or_set_fitted(GET, true), true);

  userInput(Right, false);
  ck_assert_int_eq(get_or_set_fitted(GET, true), true);

  userInput(Action, false);
  ck_assert_int_eq(get_or_set_fitted(GET, true), true);

  userInput(Start, false);
  ck_assert_int_eq(get_or_set_fitted(GET, true), true);

  userInput(Pause, false);
  ck_assert_int_eq(get_or_set_fitted(GET, true), true);

  userInput(Terminate, false);
  ck_assert_int_eq(get_or_set_fitted(GET, true), true);

  userInput(Up, false);
  ck_assert_int_eq(get_or_set_fitted(GET, true), true);

  userInput(Down, false);
  ck_assert_int_eq(get_or_set_fitted(GET, true), false);

  delete_game(game);
  free(block);
}
END_TEST

START_TEST(test_new_block) {
  GameInfo_t *game = connect_table(false);
  moving_block *next_block = connect_next_block(INIT);
  moving_block *current_block = connect_current_block(INIT);
  bool updated = false;
  int ticks_till_gravity = 0;

  ck_assert_int_eq(new_block(&updated, false, Down, &ticks_till_gravity, game),
                   false);
  ck_assert_int_eq(updated, true);
  ck_assert_int_eq(ticks_till_gravity, TICKS_TILL_GRAVITY);

  free_blocks();
  delete_game(game);
}
END_TEST

Suite *tetris_suite() {
  Suite *s = suite_create("tetris_test");

  TCase *tc_get_block_location = tcase_create("test_get_block_location");
  suite_add_tcase(s, tc_get_block_location);
  tcase_add_test(tc_get_block_location, test_get_block_location);

  TCase *tc_random_tetromino = tcase_create("test_random_tetromino");
  suite_add_tcase(s, tc_random_tetromino);
  tcase_add_test(tc_random_tetromino, test_random_tetromino);

  TCase *tc_get_speed = tcase_create("test_get_speed");
  suite_add_tcase(s, tc_get_speed);
  tcase_add_test(tc_get_speed, test_get_speed);

  TCase *tc_init_field = tcase_create("test_init_field");
  suite_add_tcase(s, tc_init_field);
  tcase_add_test(tc_init_field, test_init_field);

  TCase *tc_init_next = tcase_create("test_init_next");
  suite_add_tcase(s, tc_init_next);
  tcase_add_test(tc_init_next, test_init_next);

  TCase *tc_init_tetris_game = tcase_create("test_init_tetris_game");
  suite_add_tcase(s, tc_init_tetris_game);
  tcase_add_test(tc_init_tetris_game, test_init_tetris_game);

  TCase *tc_tg_new_falling = tcase_create("test_tg_new_falling");
  suite_add_tcase(s, tc_tg_new_falling);
  tcase_add_test(tc_tg_new_falling, test_tg_new_falling);

  TCase *tc_get_or_set_fitted = tcase_create("test_get_or_set_fitted");
  suite_add_tcase(s, tc_get_or_set_fitted);
  tcase_add_test(tc_get_or_set_fitted, test_get_or_set_fitted);

  TCase *tc_connect_next_block = tcase_create("test_connect_next_block");
  suite_add_tcase(s, tc_connect_next_block);
  tcase_add_test(tc_connect_next_block, test_connect_next_block);

  TCase *tc_connect_current_block = tcase_create("test_connect_current_block");
  suite_add_tcase(s, tc_connect_current_block);
  tcase_add_test(tc_connect_current_block, test_connect_current_block);

  TCase *tc_connect_table = tcase_create("test_connect_table");
  suite_add_tcase(s, tc_connect_table);
  tcase_add_test(tc_connect_table, test_connect_table);

  TCase *tc_updateCurrentState = tcase_create("test_updateCurrentState");
  suite_add_tcase(s, tc_updateCurrentState);
  tcase_add_test(tc_updateCurrentState, test_updateCurrentState);

  TCase *tc_handle_game_condition = tcase_create("test_handle_game_condition");
  suite_add_tcase(s, tc_handle_game_condition);
  tcase_add_test(tc_handle_game_condition, test_handle_game_condition);

  TCase *tc_handle_gravity = tcase_create("test_handle_gravity");
  suite_add_tcase(s, tc_handle_gravity);
  tcase_add_test(tc_handle_gravity, test_handle_gravity);

  TCase *tc_score = tcase_create("test_score");
  suite_add_tcase(s, tc_score);
  tcase_add_test(tc_score, test_score);

  TCase *tc_destroy_lines = tcase_create("test_destroy_lines");
  suite_add_tcase(s, tc_destroy_lines);
  tcase_add_test(tc_destroy_lines, test_destroy_lines);

  TCase *tc_put_tetromino = tcase_create("test_put_tetromino");
  suite_add_tcase(s, tc_put_tetromino);
  tcase_add_test(tc_put_tetromino, test_put_tetromino);

  TCase *tc_check_fitted = tcase_create("test_check_fitted");
  suite_add_tcase(s, tc_check_fitted);
  tcase_add_test(tc_check_fitted, test_check_fitted);

  TCase *tc_userInput = tcase_create("test_userInput");
  suite_add_tcase(s, tc_userInput);
  tcase_add_test(tc_userInput, test_userInput);

  TCase *tc_new_block = tcase_create("test_new_block");
  suite_add_tcase(s, tc_new_block);
  tcase_add_test(tc_new_block, test_new_block);

  return s;
}

int main() {
  int no_failed = 0;

  Suite *s = tetris_suite();

  SRunner *runner = srunner_create(s);

  srunner_run_all(runner, CK_NORMAL);
  no_failed = srunner_ntests_failed(runner);
  srunner_free(runner);

  return (no_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
