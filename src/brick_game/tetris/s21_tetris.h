#ifndef S21_TETRIS_H_
#define S21_TETRIS_H_

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DEFAULT_SPEED 0
#define DEFAULT_DELAY 300000
#define SPEED_INCREASE 25000
#define TICKS_TILL_GRAVITY 3

/*
    Board sizes
*/
#define FIELD_WIDTH 10
#define FIELD_HEIGHT 20
#define NEXT_FIELD_W_H 7
#define SCORE_FIELD_W_H 6

/*
  How many cells in a tetromino?
 */
#define TETRIS 4
/*
  How many tetrominos?
 */
#define NUM_TETROMINOS 7
/*
  How many orientations of a tetromino?
 */
#define NUM_ORIENTATIONS 4

// https://www.mankier.com/3/curs_memleaks.3x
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

typedef struct {
  int **field;
  int **next;
  int score;
  int high_score;
  int level;
  int speed;
  int pause;
} GameInfo_t;

typedef struct {
  int row;
  int col;
} block_location;

typedef enum { INIT, UPDATE, GET } const_action;

typedef enum {
  TC_EMPTY,
  TC_CELLI,
  TC_CELLJ,
  TC_CELLL,
  TC_CELLO,
  TC_CELLS,
  TC_CELLT,
  TC_CELLZ
} tetris_cell;

typedef enum { FIELD, NEXT } Board_t;

/*
  A "block" is a struct that contains information about a tetromino.
  Specifically, what type it is, what orientation it has, and where it is.
 */
typedef struct {
  tetris_cell type;
  int ori;
  block_location loc;
} moving_block;

void userInput(UserAction_t action, bool hold);

GameInfo_t updateCurrentState();

int random_tetromino(void);

GameInfo_t *init_tetris_game();

void init_next(GameInfo_t *game);

void init_field(GameInfo_t *game);

void delete_game(GameInfo_t *game);

int get_speed(GameInfo_t *game);

void tg_new_falling(moving_block *moving_block);

bool check_fitted(GameInfo_t *game, moving_block *block, UserAction_t action);

void put_tetromino(GameInfo_t *game, moving_block *block);

void destroy_lines(GameInfo_t *game);

void handle_gravity(int *ticks_till_gravity);

void score(GameInfo_t *game, int lines_destroyed);

block_location get_block_location(int block_type, int block_orientation,
                                  int block_part);

bool new_block(bool *updated, bool fitted, UserAction_t action,
               int *ticks_till_gravity, GameInfo_t *game);

bool handle_game_condition(GameInfo_t *game, UserAction_t action,
                           bool gameIsOver);

GameInfo_t *connect_table(bool connected);

GameInfo_t updateCurrentState();

moving_block *connect_current_block(const_action action);

moving_block *connect_next_block(const_action action);

bool get_or_set_fitted(const_action action, bool fitted);

void free_blocks();

#endif  // S21_TETRIS_H_
