#ifndef UI_H_
#define UI_H_

#define _DEFAULT_SOURCE

#include <ncurses.h>
#include <unistd.h>

#include "../../brick_game/tetris/s21_tetris.h"

#define CELL_WIDTH 2

#define ADD_BLOCK(w, x)                         \
  waddch((w), ' ' | A_REVERSE | COLOR_PAIR(x)); \
  waddch((w), ' ' | A_REVERSE | COLOR_PAIR(x))
#define ADD_EMPTY(w) \
  waddch((w), ' ');  \
  waddch((w), ' ')

void init_tetris_colors(void);

void display_score(WINDOW *score_and_level);

void init_lncurses();

void tetris(void);

void display_tetris_block(moving_block *block, WINDOW *window, Board_t board_t);

void display_field(WINDOW *board);

void display_next(WINDOW *next);

UserAction_t handle_key();

#endif  // UI_H_