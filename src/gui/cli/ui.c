#include "ui.h"

void init_tetris_colors(void) {
  start_color();
  init_pair(TC_CELLI, COLOR_RED, COLOR_BLACK);
  init_pair(TC_CELLJ, COLOR_MAGENTA, COLOR_BLACK);
  init_pair(TC_CELLL, COLOR_YELLOW, COLOR_BLACK);
  init_pair(TC_CELLO, 8, COLOR_BLACK);
  init_pair(TC_CELLS, COLOR_GREEN, COLOR_BLACK);
  init_pair(TC_CELLT, COLOR_BLUE, COLOR_BLACK);
  init_pair(TC_CELLZ, COLOR_CYAN, COLOR_BLACK);
}

void display_score(WINDOW *score_and_level) {
  GameInfo_t game = updateCurrentState();
  wclear(score_and_level);
  wprintw(score_and_level, "High score:\n%d\n", game.high_score);
  wprintw(score_and_level, "Score:\n%d\n", game.score);
  wprintw(score_and_level, "Level:\n%d\n", game.level);
  wnoutrefresh(score_and_level);
}

void init_lncurses() {
  initscr();  // initialize curses
  cbreak();   // pass key presses to program, but not signals
  nodelay(stdscr, TRUE);
  noecho();              // don't echo key presses to screen
  keypad(stdscr, TRUE);  // allow arrow keys
  timeout(0);            // no blocking on getch()
  curs_set(0);           // set the cursor to invisible
  init_tetris_colors();
  endwin();
}

void display_tetris_block(moving_block *block, WINDOW *window,
                          Board_t board_t) {
  int row, col;
  for (int i = 0; i < TETRIS; i++) {
    block_location cur_block_location =
        get_block_location(block->type - 1, block->ori, i);
    switch (board_t) {
      case FIELD:
        row = block->loc.row + cur_block_location.row;
        col = block->loc.col * CELL_WIDTH + cur_block_location.col * CELL_WIDTH;
        break;
      case NEXT:
        row = 3 + cur_block_location.row;
        col = 4 + cur_block_location.col * CELL_WIDTH;
        break;
    }

    wmove(window, row, col);
    ADD_BLOCK(window, block->type);
  }
}

void display_field(WINDOW *board) {
  GameInfo_t game = updateCurrentState();
  for (int i = 0; i < FIELD_HEIGHT; i++) {
    for (int j = 0; j < FIELD_WIDTH * 2; j += 2) {
      wmove(board, i, j);
      ADD_BLOCK(board, game.field[i][j / 2]);
    }
  }
  moving_block *current_block = connect_current_block(GET);
  display_tetris_block(current_block, board, FIELD);
  wnoutrefresh(board);
}

void display_next(WINDOW *next) {
  moving_block *next_block = connect_next_block(GET);
  display_tetris_block(next_block, next, NEXT);
  box(next, 0, 0);
  wnoutrefresh(next);
}

UserAction_t handle_key() {
  UserAction_t action = Start;
  switch (getch()) {
    case 's':
      action = Start;
      break;
    case 'q':
      action = Terminate;
      break;
    case 'p':
      action = Pause;
      break;
    case 'r':
      action = Action;
      break;
    case KEY_LEFT:
      action = Left;
      break;
    case KEY_RIGHT:
      action = Right;
      break;
    case KEY_DOWN:
      action = Down;
      break;
  }
  return action;
}
