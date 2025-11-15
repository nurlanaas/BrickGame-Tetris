#include "main.h"

/**
 * @file main.h
 * @brief Starts the game
 */
int main(void) { game_loop(); }

void game_loop(void) {
  setlocale(LC_ALL, "");
  GUI_INIT(100);
  bool break_flag = TRUE;
  int key = 0;
  bool hold = 0;  // useless
  init_game();
  while (break_flag) {
    Extended_Game_info *game = extendedGame();
    if (game->state == GAMEOVER || game->state == EXIT_STATE)
      break_flag = FALSE;
    userInput(get_action(key), hold);
    render(updateCurrentState());
    if (game->state == MOVING) key = GET_USER_INPUT;
    if (game->state == GAMEOVER || game->state == START) {
      while (key != ENTER && key != ESCAPE) {
        key = GET_USER_INPUT;
      }
    }
  }
  clear_game();
  endwin();
}
