#include "gui/cli/ui.h"

void tetris(void) {
  GameInfo_t *game = connect_table(false);
  WINDOW *board, *next, *score_and_level;
  init_lncurses();
  board = newwin(FIELD_HEIGHT, FIELD_WIDTH * CELL_WIDTH, 0, 0);
  next = newwin(NEXT_FIELD_W_H, NEXT_FIELD_W_H * CELL_WIDTH, SCORE_FIELD_W_H,
                CELL_WIDTH * FIELD_WIDTH + 2);
  score_and_level = newwin(SCORE_FIELD_W_H, SCORE_FIELD_W_H * CELL_WIDTH, 0,
                           CELL_WIDTH * FIELD_WIDTH + 2);
  connect_next_block(INIT);
  connect_current_block(INIT);
  int ticks_till_gravity = 3;
  UserAction_t action = Start;
  bool fitted = true;
  bool gameIsOver = false;
  while (!gameIsOver) {
    display_field(board);
    display_next(next);
    display_score(score_and_level);
    doupdate();
    if (!game->pause) {
      bool is_new_block = false;
      userInput(action, false);
      fitted = get_or_set_fitted(GET, fitted);
      gameIsOver =
          new_block(&is_new_block, fitted, action, &ticks_till_gravity, game);
      if (gameIsOver) continue;
      handle_gravity(&ticks_till_gravity);
      if (is_new_block) wclear(next);
    }
    action = handle_key();
    gameIsOver = handle_game_condition(game, action, gameIsOver);
    timeout(game->pause * -1);
    usleep(DEFAULT_DELAY - game->speed);
  }
  free_blocks();
  delete_game(game);
  endwin();
}

int main(void) {
  bool game_play = true;
  while (game_play) {
    printf("Choose a game to play:\n");
    printf("t - tetris\n");
    printf("q - exit\n");
    char game_sign = getchar();
    if (game_sign == 't') {
      tetris();
    } else if (game_sign == 'q') {
      game_play = false;
    }
  }

  return 0;
}