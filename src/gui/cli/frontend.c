#include "frontend.h"

void render(GameInfo_t current_state) {
  if (has_colors() == FALSE) {
    endwin();
    printf("Your terminal does not support color\n");
    exit(1);
  }
  start_color();
  use_default_colors();

  init_pair(1, COLOR_RED, -1);
  init_pair(2, COLOR_GREEN, -1);
  init_pair(3, COLOR_YELLOW, -1);
  init_pair(4, COLOR_BLUE, -1);
  init_pair(5, COLOR_MAGENTA, -1);
  init_pair(6, COLOR_CYAN, -1);
  init_pair(7, COLOR_WHITE, -1);
  WINDOW *win =
      newwin(HEIGHT + FIELD_BOUNDARIES, WIDTH * SCALE + FIELD_BOUNDARIES, 0, 0);

  WINDOW *info =
      newwin(HEIGHT + FIELD_BOUNDARIES, WIDTH * SCALE + FIELD_BOUNDARIES, 0,
             WIDTH * SCALE + FIELD_BOUNDARIES);

  game_win(current_state, win);
  info_win(current_state, info);
  wrefresh(win);
  wrefresh(info);
  delwin(win);
  delwin(info);
}

void game_win(GameInfo_t current_state, WINDOW *win) {
  box(win, 0, 0);
  static int start = 0;
  start++;
  if (start == 1) {
    char *press_enter = "Please, press ENTER";
    mvwprintw(win, (HEIGHT + FIELD_BOUNDARIES) / 2,
              (WIDTH * SCALE + FIELD_BOUNDARIES - strlen(press_enter)) / 2,
              "%s", press_enter);
  } else if (current_state.pause == 2) {
    char *game_over = "GAME OVER";
    wattron(win, COLOR_PAIR(1) | A_STANDOUT);
    mvwprintw(win, (HEIGHT + FIELD_BOUNDARIES) / 2,
              (WIDTH * SCALE + FIELD_BOUNDARIES - strlen(game_over)) / 2, "%s",
              game_over);
  } else {
    for (int y = 1; y < HEIGHT + 1; y++) {
      for (int win_x = 1, fx = 1; win_x < WIDTH * SCALE + 1 && fx < WIDTH + 1;
           fx++, win_x += SCALE) {
        wattron(win, COLOR_PAIR(current_state.field[y][fx]));
        if (current_state.field[y][fx] != 0)
          // #ifdef __MACH__
          mvwprintw(win, y, win_x, "%ls", FILLED_CELL);
        // #endif
        // #ifdef __unix__
        //         mvwprintw(win, y, win_x, "%s", FILLED_CELL);
        // #endif
        wattroff(win, COLOR_PAIR(current_state.field[y][fx]));
      }
    }
  }
}

void info_win(GameInfo_t current_state, WINDOW *info) {
  mvwprintw(info, 1, 3, "NEXT");
  for (int y = 0; y < SIZE_FIGURE_SQUARE; y++) {
    for (int win_x = 2, x = 0;
         win_x < WIDTH * SCALE + 1 && x < SIZE_FIGURE_SQUARE;
         x++, win_x += SCALE) {
      wattron(info, COLOR_PAIR(current_state.next[y][x]));
      if (current_state.next[y][x] != 0)
        // #ifdef __MACH__
        mvwprintw(info, y + SCALE, win_x, "%ls", FILLED_CELL);
      // #endif
      // #ifdef __unix__
      //       mvwprintw(info, y + SCALE, win_x, "%s", FILLED_CELL);
      // #endif
      wattroff(info, COLOR_PAIR(current_state.next[y][x]));
    }
  }

  mvwprintw(info, 9, 3, "SCORE %d", current_state.score);
  mvwprintw(info, 11, 3, "HIGH SCORE %d", current_state.high_score);
  mvwprintw(info, 13, 3, "SPEED %d", current_state.speed);
  mvwprintw(info, 15, 3, "LEVEl %d", current_state.level);
  box(info, 0, 0);
  if (current_state.pause == 1) {
    wattron(info, COLOR_PAIR(1));
    mvwprintw(info, 7, 3, "PAUSE");
  }
}

UserAction_t get_action(int user_input) {
  UserAction_t rc = Up;  // notaction
  if (user_input == KEY_DOWN)
    rc = Down;
  else if (user_input == KEY_LEFT)
    rc = Left;
  else if (user_input == KEY_RIGHT)
    rc = Right;
  else if (user_input == ESCAPE)
    rc = Terminate;
  else if (user_input == ENTER)
    rc = Start;
  else if (user_input == SPACE)
    rc = Action;
  else if (user_input == PAUSE)
    rc = Pause;
  return rc;
}
