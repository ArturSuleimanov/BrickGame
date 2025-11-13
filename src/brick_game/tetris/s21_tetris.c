#include "s21_tetris.h"

block_location TETROMINOS[NUM_TETROMINOS][NUM_ORIENTATIONS][TETRIS] = {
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

block_location get_block_location(int block_type, int block_orientation,
                                  int block_part) {
  return TETROMINOS[block_type][block_orientation][block_part];
}

/*
  Return a random tetromino type.
 */
int random_tetromino(void) { return rand() % NUM_TETROMINOS + 1; }

int get_speed(GameInfo_t *game) {
  return DEFAULT_SPEED + (SPEED_INCREASE * game->level);
}

void init_field(GameInfo_t *game) {
  game->field = (int **)malloc(FIELD_HEIGHT * sizeof(int *));
  for (int i = 0; i < FIELD_HEIGHT; i++) {
    game->field[i] = (int *)malloc(FIELD_WIDTH * sizeof(int *));
    for (int j = 0; j < FIELD_WIDTH; j++) {
      game->field[i][j] = TC_EMPTY;
    }
  }
}

void init_next(GameInfo_t *game) {
  game->next = (int **)malloc(NEXT_FIELD_W_H * sizeof(int *));
  for (int i = 0; i < NEXT_FIELD_W_H; i++) {
    game->next[i] = (int *)malloc(NEXT_FIELD_W_H * sizeof(int));
    for (int j = 0; j < NEXT_FIELD_W_H; j++) {
      game->next[i][j] = TC_EMPTY;
    }
  }
}

GameInfo_t *init_tetris_game() {
  srand(time(NULL));
  FILE *conf;
  int high_score = 0;
  int scanned = 0;
  if ((conf = fopen(CONF_FILE_NAME, "r")) == NULL) {
    printf("No high score...");
  } else {
    scanned = fscanf(conf, "%d", &high_score);
    high_score = (scanned) ? high_score : 0;
    fclose(conf);
  }
  GameInfo_t *game = malloc(sizeof(GameInfo_t));
  game->level = 1;
  game->high_score = high_score;
  game->score = 0;
  game->speed = get_speed(game);
  game->pause = 0;
  game->speed = DEFAULT_SPEED;
  init_field(game);
  init_next(game);
  return game;
}

void delete_game(GameInfo_t *game) {
  for (int i = 0; i < NEXT_FIELD_W_H; i++) {
    free(game->next[i]);
  }
  free(game->next);
  for (int i = 0; i < FIELD_HEIGHT; i++) {
    free(game->field[i]);
  }
  free(game->field);
  free(game);
}

void tg_new_falling(moving_block *moving_block) {
  moving_block->type = random_tetromino();
  moving_block->ori = 0;
  moving_block->loc.row = 0;
  moving_block->loc.col = FIELD_WIDTH - 7;
}

bool new_block(bool *updated, bool fitted, UserAction_t action,
               int *ticks_till_gravity, GameInfo_t *game) {
  bool gameIsOver = false;
  moving_block *current_block = connect_current_block(GET);
  if ((!fitted && action == Down) ||
      (!(*ticks_till_gravity) && !check_fitted(game, current_block, Down))) {
    current_block = connect_current_block(UPDATE);
    if (!check_fitted(game, current_block, Terminate)) gameIsOver = true;
    *ticks_till_gravity = TICKS_TILL_GRAVITY;
    *updated = true;
  }
  return gameIsOver;
}

void put_tetromino(GameInfo_t *game, moving_block *block) {
  int col, row;
  for (int i = 0; i < TETRIS; i++) {
    block_location cur_block_location =
        TETROMINOS[block->type - 1][block->ori][i];
    row = block->loc.row + cur_block_location.row;
    col = block->loc.col + cur_block_location.col;
    game->field[row][col] = block->type;
  }
  destroy_lines(game);
}

bool check_fitted(GameInfo_t *game, moving_block *block, UserAction_t action) {
  int col, row;
  int ori = block->ori;
  if (action == Action) {
    ori = (block->ori == TETRIS - 1) ? 0 : block->ori + 1;
  }
  bool fitted = true;
  for (int i = 0; i < TETRIS && fitted; i++) {
    block_location cur_block_location = TETROMINOS[block->type - 1][ori][i];
    row = block->loc.row + cur_block_location.row;
    col = block->loc.col + cur_block_location.col;
    switch (action) {
      case Left:
        col = block->loc.col - 1 + cur_block_location.col;
        if (col < 0 || game->field[row][col] != TC_EMPTY) fitted = false;
        break;
      case Right:
        col = block->loc.col + 1 + cur_block_location.col;
        if (col > FIELD_WIDTH - 1 || game->field[row][col] != TC_EMPTY)
          fitted = false;
        break;
      case Action:
        col = block->loc.col + cur_block_location.col;
        if (col < 0 || col > FIELD_WIDTH - 1 || row > FIELD_HEIGHT - 1 ||
            game->field[row][col] != TC_EMPTY)
          fitted = false;
        break;
      case Down:
        row += 1;
        if (row > FIELD_HEIGHT - 1 || game->field[row][col] != TC_EMPTY) {
          fitted = false;
          put_tetromino(game, block);
        };
        break;
      case Terminate:
        if (game->field[row][col] != TC_EMPTY) fitted = false;
        break;
      case Start:
        break;
      case Pause:
        break;
      case Up:
        break;
    }
  }
  return fitted;
}

void score(GameInfo_t *game, int lines_destroyed) {
  switch (lines_destroyed) {
    case 1:
      game->score += 100;
      break;
    case 2:
      game->score += 300;
      break;
    case 3:
      game->score += 700;
      break;
    case 4:
      game->score += 1500;
      break;
  }
  game->level = game->score / 600 >= 10 ? 10 : game->score / 600 + 1;
  game->speed = get_speed(game);
  if (game->score > game->high_score) {
    game->high_score = game->score;
    FILE *conf;
    if ((conf = fopen(CONF_FILE_NAME, "w")) != NULL) {
      fprintf(conf, "%d", game->high_score);
      fclose(conf);
    }
  }
}

void destroy_lines(GameInfo_t *game) {
  int lines_destroyed = 0;
  for (int i = 0; i < FIELD_HEIGHT; i++) {
    bool full_line = true;
    for (int j = 0; j < FIELD_WIDTH && full_line; j++) {
      if (game->field[i][j] == TC_EMPTY) {
        full_line = false;
      }
    }
    if (full_line) {
      lines_destroyed++;
      free(game->field[i]);
      for (int j = i; j > 0; j--) {
        game->field[j] = game->field[j - 1];
      }
      game->field[0] = (int *)malloc(FIELD_WIDTH * sizeof(int *));
      for (int j = 0; j < FIELD_WIDTH; j++) {
        game->field[0][j] = TC_EMPTY;
      }
    }
  }
  score(game, lines_destroyed);
}

void handle_gravity(int *ticks_till_gravity) {
  moving_block *current_block = connect_current_block(GET);
  if (!(*ticks_till_gravity)--) {
    current_block->loc.row++;
    *ticks_till_gravity = TICKS_TILL_GRAVITY;
  }
}

void userInput(UserAction_t action, bool hold) {
  GameInfo_t *game = connect_table(true);
  moving_block *current_block = connect_current_block(GET);
  bool fitted = check_fitted(game, current_block, action);
  if (fitted && !hold) {
    switch (action) {
      case Left:
        current_block->loc.col--;
        break;
      case Right:
        current_block->loc.col++;
        break;
      case Action:
        current_block->ori =
            (current_block->ori == TETRIS - 1) ? 0 : current_block->ori + 1;
        break;
      case Down:
        while (fitted) {
          current_block->loc.row++;
          fitted = check_fitted(game, current_block, action);
        }
        break;
      case Start:
        break;
      case Pause:
        break;
      case Terminate:
        break;
      case Up:
        break;
    }
  }
  get_or_set_fitted(UPDATE, fitted);
}

bool handle_game_condition(GameInfo_t *game, UserAction_t action,
                           bool gameIsOver) {
  if (!gameIsOver) {
    if (action == Terminate)
      gameIsOver = true;
    else if (action == Start)
      game->pause = 0;
    else if (action == Pause)
      game->pause = 1;
  }
  return gameIsOver;
}

GameInfo_t updateCurrentState() {
  GameInfo_t *foo = connect_table(true);
  return *foo;
}

GameInfo_t *connect_table(bool connected) {
  static GameInfo_t *foo;

  if (!connected) foo = init_tetris_game();

  return foo;
}

moving_block *connect_current_block(const_action action) {
  static moving_block *foo;

  switch (action) {
    case INIT:
      foo = malloc(sizeof(moving_block));
      tg_new_falling(foo);
      break;
    case UPDATE:
      free(foo);
      foo = connect_next_block(GET);
      connect_next_block(UPDATE);
      break;
    case GET:
      break;
  }

  return foo;
}

moving_block *connect_next_block(const_action action) {
  static moving_block *foo;
  if (action == UPDATE || action == INIT) {
    foo = malloc(sizeof(moving_block));
    tg_new_falling(foo);
  }
  return foo;
}

bool get_or_set_fitted(const_action action, bool fitted) {
  static bool res;
  if (action == INIT)
    res = true;
  else if (action == UPDATE)
    res = fitted;
  return res;
}

void free_blocks() {
  free(connect_current_block(GET));
  free(connect_next_block(GET));
}