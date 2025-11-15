#include "specification.h"

#include "backend.h"

void userInput(UserAction_t action, bool hold) {
  Extended_Game_info *game = extendedGame();
  (void)hold;
  if (action == Pause) {
    game->pause ^= 1;
  } else if (action == Terminate) {
    game->state = EXIT_STATE;
  } else if (game->pause == 0) {
    switch (game->state) {
      case START:
        on_start_state(action);
        break;
      case SPAWN:
        on_spawn_state();
        break;
      case MOVING:
        on_moving_state(action);
        break;
      case SHIFTING:
        on_shifting_state();
        break;
      case ATTACHING:
        on_attaching_state();
        break;
      default:
        break;
    }
  }
}

GameInfo_t updateCurrentState(void) {
  Extended_Game_info *game = extendedGame();
  GameInfo_t *basic_game = Game();
  for (int y = 0; y < HEIGHT + FIELD_BOUNDARIES; y++) {
    for (int x = 0; x < WIDTH + FIELD_BOUNDARIES; x++) {
      basic_game->field[y][x] = game->field[y][x];
    }
  }
  for (int y = 0; y < SIZE_FIGURE_SQUARE; y++) {
    for (int x = 0; x < SIZE_FIGURE_SQUARE; x++) {
      basic_game->next[y][x] = game->next[y][x];
      int fx = game->current_x + x;
      int fy = game->current_y + y;
      if (game->current[y][x] != 0)
        basic_game->field[fy][fx] = game->current[y][x];
    }
  }
  basic_game->score = game->score;
  basic_game->high_score = game->high_score;
  basic_game->level = game->level;
  basic_game->speed = game->speed;
  basic_game->pause = game->pause;
  return *basic_game;
}
