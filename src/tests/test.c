#include "test.h"

#include <sys/time.h>

void fill_matrix(int **matrix, int rows, int cols, int value) {
  for (int i = 0; i < rows; i++)
    for (int j = 0; j < cols; j++) matrix[i][j] = value;
}

START_TEST(init_game_test) {
  init_game();
  Extended_Game_info *game = extendedGame();
  GameInfo_t *basic = Game();

  ck_assert_ptr_nonnull(game->field);
  ck_assert_ptr_nonnull(game->current);
  ck_assert_ptr_nonnull(game->next);
  ck_assert_ptr_nonnull(basic->field);
  ck_assert_ptr_nonnull(basic->next);

  for (int x = 0; x < WIDTH + FIELD_BOUNDARIES; x++) {
    ck_assert_int_eq(game->field[0][x], 1);
    ck_assert_int_eq(game->field[HEIGHT + 1][x], 1);
  }
  for (int y = 0; y < HEIGHT + FIELD_BOUNDARIES; y++) {
    ck_assert_int_eq(game->field[y][0], 1);
    ck_assert_int_eq(game->field[y][WIDTH + 1], 1);
  }

  ck_assert_int_eq(game->field[1][1], 0);
  ck_assert_int_eq(game->field[HEIGHT][WIDTH], 0);

  ck_assert_int_eq(game->state, START);
  clear_game();
}
END_TEST

START_TEST(create_remove_matrix_test) {
  int **matrix = create_matrix(3, 4);
  ck_assert_ptr_nonnull(matrix);
  for (int i = 0; i < 3; i++) {
    ck_assert_ptr_nonnull(matrix[i]);
    for (int j = 0; j < 4; j++) {
      ck_assert_int_eq(matrix[i][j], 0);
    }
  }

  remove_matrix(3, matrix);

  remove_matrix(3, NULL);
}
END_TEST

START_TEST(copy_to_next_test) {
  init_game();
  Extended_Game_info *game = extendedGame();

  copy_to_next(game);
  int first[SIZE_FIGURE_SQUARE][SIZE_FIGURE_SQUARE];
  for (int y = 0; y < SIZE_FIGURE_SQUARE; y++)
    for (int x = 0; x < SIZE_FIGURE_SQUARE; x++) first[y][x] = game->next[y][x];

  int all_zero = 1;
  for (int y = 0; y < SIZE_FIGURE_SQUARE; y++)
    for (int x = 0; x < SIZE_FIGURE_SQUARE; x++)
      if (first[y][x] != 0) all_zero = 0;
  ck_assert_int_eq(all_zero, 0);

  for (int y = 0; y < SIZE_FIGURE_SQUARE; y++) {
    for (int x = 0; x < SIZE_FIGURE_SQUARE; x++) {
      if (first[y][x] != 0) ck_assert_int_ge(first[y][x], 1);
      if (first[y][x] != 0) ck_assert_int_le(first[y][x], 7);
    }
  }

  clear_game();
}
END_TEST

START_TEST(drop_new_figure_test) {
  init_game();
  Extended_Game_info *game = extendedGame();

  int saved_next[SIZE_FIGURE_SQUARE][SIZE_FIGURE_SQUARE];
  for (int y = 0; y < SIZE_FIGURE_SQUARE; y++)
    for (int x = 0; x < SIZE_FIGURE_SQUARE; x++)
      saved_next[y][x] = game->next[y][x];

  dropNewFigure(game);

  for (int y = 0; y < SIZE_FIGURE_SQUARE; y++) {
    for (int x = 0; x < SIZE_FIGURE_SQUARE; x++) {
      ck_assert_int_eq(game->current[y][x], saved_next[y][x]);
    }
  }

  ck_assert_int_eq(game->current_x, FIGURE_START_X);
  ck_assert_int_eq(game->current_y, FIGURE_START_Y);

  clear_game();
}
END_TEST

START_TEST(check_overlap_test) {
  init_game();
  Extended_Game_info *game = extendedGame();

  clearField(game->field);

  game->field[HEIGHT][WIDTH] = 1;

  fill_matrix(game->current, SIZE_FIGURE_SQUARE, SIZE_FIGURE_SQUARE, 0);
  game->current[3][3] = 1;
  game->current_x = WIDTH - 2;
  game->current_y = HEIGHT - 2;

  ck_assert_int_eq(checkOverlap(), 1);

  game->current_x = 1;
  game->current_y = 1;
  ck_assert_int_eq(checkOverlap(), 0);

  clear_game();
}
END_TEST

START_TEST(move_xy_test) {
  init_game();
  Extended_Game_info *game = extendedGame();

  game->current_x = 5;
  game->current_y = 5;

  moveXY(1, 1);
  ck_assert_int_eq(game->current_x, 6);
  ck_assert_int_eq(game->current_y, 6);

  moveXY(-1, -1);
  ck_assert_int_eq(game->current_x, 5);
  ck_assert_int_eq(game->current_y, 5);

  game->current_x = 1;
  game->current_y = 1;
  fill_matrix(game->current, SIZE_FIGURE_SQUARE, SIZE_FIGURE_SQUARE, 1);
  game->field[2][0] = 1;
  moveXY(-1, 0);
  ck_assert_int_eq(game->current_x, 1);

  clear_game();
}
END_TEST

START_TEST(rotate_test) {
  init_game();
  Extended_Game_info *game = extendedGame();

  int stick[4][4] = {{0, 0, 0, 0}, {0, 0, 0, 0}, {1, 1, 1, 1}, {0, 0, 0, 0}};
  for (int y = 0; y < 4; y++)
    for (int x = 0; x < 4; x++) game->current[y][x] = stick[y][x];
  game->current_x = 3;
  game->current_y = 3;
  rotate();

  int expected[4][4] = {{0, 0, 1, 0}, {0, 0, 1, 0}, {0, 0, 1, 0}, {0, 0, 1, 0}};
  for (int y = 0; y < 4; y++)
    for (int x = 0; x < 4; x++)
      ck_assert_int_eq(game->current[y][x], expected[y][x]);

  clear_game();
}
END_TEST

START_TEST(attach_test) {
  init_game();
  Extended_Game_info *game = extendedGame();

  clearField(game->field);

  fill_matrix(game->current, SIZE_FIGURE_SQUARE, SIZE_FIGURE_SQUARE, 0);
  game->current[3][0] = 1;
  game->current_x = 1;
  game->current_y = HEIGHT - 3;

  ck_assert_int_eq(attach(), 1);

  game->current_y = HEIGHT - 5;
  ck_assert_int_eq(attach(), 0);

  clear_game();
}
END_TEST

START_TEST(time_over_test) {
  init_game();
  Extended_Game_info *game = extendedGame();
  game->speed = 100;  // 100ms

  struct timeval tv;
  gettimeofday(&tv, NULL);
  returnTime(1);

  ck_assert_int_eq(timeOver(), 0);

  clear_game();
}
END_TEST

START_TEST(check_shift_line_test) {
  init_game();
  Extended_Game_info *game = extendedGame();
  clearField(game->field);

  for (int x = 1; x <= WIDTH; x++) game->field[5][x] = 1;

  ck_assert_int_eq(check_shift_line(), 1);

  ck_assert_int_eq(game->field[5][1], 0);
  for (int x = 1; x <= WIDTH; x++) {
    game->field[4][x] = 1;
    game->field[6][x] = 1;
  }
  ck_assert_int_eq(check_shift_line(), 2);

  clear_game();
}
END_TEST

START_TEST(update_score_test) {
  init_game();
  Extended_Game_info *game = extendedGame();
  game->score = 0;
  game->level = 0;
  game->speed = INITIAL_SPEED;
  game->high_score = 0;

  updateScore(1);
  ck_assert_int_eq(game->score, ONELINE);

  updateScore(2);
  ck_assert_int_eq(game->score, ONELINE + TWOLINE);

  updateScore(4);
  ck_assert_int_eq(game->score, ONELINE + TWOLINE + FOURLINE);

  ck_assert_int_eq(game->level, (ONELINE + TWOLINE + FOURLINE) / NEWLEVEL);

  game->high_score = 0;
  game->score = 1000;
  updateScore(1);
  ck_assert_int_eq(game->high_score, 1100);

  clear_game();
}
END_TEST

START_TEST(on_start_state_test) {
  init_game();
  Extended_Game_info *game = extendedGame();

  on_start_state(Start);
  ck_assert_int_eq(game->state, SPAWN);
  ck_assert_int_eq(game->score, 0);
  ck_assert_int_ge(game->high_score, 0);
  ck_assert_int_eq(game->pause, 0);

  on_start_state(Terminate);
  ck_assert_int_eq(game->state, START);

  clear_game();
}
END_TEST

START_TEST(on_spawn_state_test) {
  init_game();
  Extended_Game_info *game = extendedGame();
  game->state = SPAWN;
  on_spawn_state();
  ck_assert_int_eq(game->state, MOVING);
  ck_assert_int_eq(game->current_x, FIGURE_START_X);
  ck_assert_int_eq(game->current_y, FIGURE_START_Y);

  clear_game();
}
END_TEST

START_TEST(on_moving_state_test) {
  init_game();
  Extended_Game_info *game = extendedGame();
  game->state = MOVING;

  on_moving_state(Left);
  ck_assert_int_eq(game->state, SHIFTING);

  game->state = MOVING;
  on_moving_state(Right);
  ck_assert_int_eq(game->state, SHIFTING);

  game->state = MOVING;
  on_moving_state(Down);
  ck_assert_int_eq(game->state, SHIFTING);

  game->state = MOVING;
  on_moving_state(Action);
  ck_assert_int_eq(game->state, SHIFTING);

  game->state = MOVING;
  on_moving_state(Start);
  ck_assert_int_eq(game->state, START);

  game->state = MOVING;
  on_moving_state(Pause);
  ck_assert_int_eq(game->pause, 1);

  clear_game();
}
END_TEST

START_TEST(on_shifting_state_test) {
  init_game();
  Extended_Game_info *game = extendedGame();
  game->state = SHIFTING;
  game->current_y = 5;
  returnTime(1);
  userInput(0, 0);
  ck_assert_int_eq(game->state, MOVING);

  clear_game();
}
END_TEST

START_TEST(on_attaching_state_test) {
  init_game();
  Extended_Game_info *game = extendedGame();
  game->state = ATTACHING;

  fill_matrix(game->current, SIZE_FIGURE_SQUARE, SIZE_FIGURE_SQUARE, 0);
  game->current[0][0] = 1;
  game->current_x = 1;
  game->current_y = HEIGHT - 1;
  userInput(0, 0);

  ck_assert_int_eq(game->field[HEIGHT - 1][1], 1);

  ck_assert_int_eq(game->state, SPAWN);

  clear_game();
}
END_TEST

START_TEST(user_input_start_action_test) {
  init_game();
  Extended_Game_info *game = extendedGame();
  game->state = START;

  userInput(Start, false);

  ck_assert_int_eq(game->state, SPAWN);
  ck_assert_int_eq(game->score, 0);
  ck_assert_int_eq(game->level, 0);

  clear_game();
}
END_TEST

START_TEST(user_input_pause_toggle_test) {
  init_game();
  Extended_Game_info *game = extendedGame();
  game->state = MOVING;
  game->pause = 0;

  userInput(Pause, false);

  ck_assert_int_eq(game->pause, 1);

  userInput(Pause, false);

  ck_assert_int_eq(game->pause, 0);

  clear_game();
}
END_TEST

START_TEST(user_input_terminate_test) {
  init_game();
  Extended_Game_info *game = extendedGame();
  game->state = MOVING;

  userInput(Terminate, false);

  ck_assert_int_eq(game->state, EXIT_STATE);

  clear_game();
}
END_TEST

START_TEST(user_input_left_move_test) {
  init_game();
  Extended_Game_info *game = extendedGame();
  game->state = MOVING;
  game->pause = 0;
  dropNewFigure(game);

  int prev_x = game->current_x;
  userInput(Left, false);

  ck_assert_int_eq(game->current_x, prev_x - 1);
  ck_assert_int_eq(game->state, SHIFTING);

  clear_game();
}
END_TEST

START_TEST(user_input_right_move_test) {
  init_game();
  Extended_Game_info *game = extendedGame();
  game->state = MOVING;
  game->pause = 0;
  dropNewFigure(game);

  int prev_x = game->current_x;
  userInput(Right, false);

  ck_assert_int_eq(game->current_x, prev_x + 1);
  ck_assert_int_eq(game->state, SHIFTING);

  clear_game();
}
END_TEST

START_TEST(user_input_down_move_test) {
  init_game();
  Extended_Game_info *game = extendedGame();
  game->state = MOVING;
  game->pause = 0;
  dropNewFigure(game);

  int prev_y = game->current_y;
  userInput(Down, false);

  ck_assert_int_eq(game->current_y, prev_y + 1);
  ck_assert_int_eq(game->state, SHIFTING);

  clear_game();
}
END_TEST

START_TEST(user_input_rotate_test) {
  init_game();
  Extended_Game_info *game = extendedGame();
  game->state = MOVING;
  game->pause = 0;
  fill_matrix(game->current, SIZE_FIGURE_SQUARE, SIZE_FIGURE_SQUARE, 0);
  game->current[1][1] = 1;
  game->current[1][2] = 1;
  game->current[2][2] = 1;
  game->current[2][1] = 1;
  game->current_x = 5;
  game->current_y = 10;

  userInput(Action, false);

  ck_assert_int_eq(game->current[1][1], 1);
  ck_assert_int_eq(game->current[1][2], 1);
  ck_assert_int_eq(game->current[2][2], 1);
  ck_assert_int_eq(game->current[2][1], 1);
  ck_assert_int_eq(game->state, SHIFTING);

  clear_game();
}
END_TEST

START_TEST(user_input_ignore_when_paused_test) {
  init_game();
  Extended_Game_info *game = extendedGame();
  game->state = MOVING;
  game->pause = 1;
  int prev_x = game->current_x = 5;
  int prev_y = game->current_y = 10;

  userInput(Left, false);
  userInput(Right, false);
  userInput(Down, false);
  userInput(Action, false);

  ck_assert_int_eq(game->current_x, prev_x);
  ck_assert_int_eq(game->current_y, prev_y);
  ck_assert_int_eq(game->state, MOVING);

  clear_game();
}
END_TEST

START_TEST(save_test) {
  init_game();
  Extended_Game_info *game = extendedGame();
  game->score = 500;
  game->high_score = 400;
  updateScore(game->score);

  ck_assert_int_eq(game->high_score, 500);

  clear_game();
}
END_TEST

START_TEST(update_current_state_test) {
  init_game();
  Extended_Game_info *game = extendedGame();
  GameInfo_t basic_game = updateCurrentState();

  for (int y = 0; y < HEIGHT + FIELD_BOUNDARIES; y++) {
    for (int x = 0; x < WIDTH + FIELD_BOUNDARIES; x++) {
      ck_assert_int_eq(basic_game.field[y][x], game->field[y][x]);
    }
  }

  for (int y = 0; y < SIZE_FIGURE_SQUARE; y++) {
    for (int x = 0; x < SIZE_FIGURE_SQUARE; x++) {
      ck_assert_int_eq(basic_game.next[y][x], game->next[y][x]);
    }
  }

  for (int y = 0; y < SIZE_FIGURE_SQUARE; y++) {
    for (int x = 0; x < SIZE_FIGURE_SQUARE; x++) {
      int fx = game->current_x + x;
      int fy = game->current_y + y;
      if (game->current[y][x] != 0) {
        ck_assert_int_eq(basic_game.field[fy][fx], game->current[y][x]);
      }
    }
  }

  ck_assert_int_eq(basic_game.score, game->score);
  ck_assert_int_eq(basic_game.high_score, game->high_score);
  ck_assert_int_eq(basic_game.level, game->level);
  ck_assert_int_eq(basic_game.speed, game->speed);
  ck_assert_int_eq(basic_game.pause, game->pause);

  clear_game();
}
END_TEST

START_TEST(update_current_state_with_figure_test) {
  init_game();
  Extended_Game_info *game = extendedGame();
  fill_matrix(game->current, SIZE_FIGURE_SQUARE, SIZE_FIGURE_SQUARE, 0);
  game->current[0][0] = 1;
  game->current[0][1] = 1;
  game->current[1][0] = 1;
  game->current[1][1] = 1;
  game->current_x = 3;
  game->current_y = 10;

  GameInfo_t state = updateCurrentState();

  ck_assert_int_eq(state.field[10][3], 1);
  ck_assert_int_eq(state.field[10][4], 1);
  ck_assert_int_eq(state.field[11][3], 1);
  ck_assert_int_eq(state.field[11][4], 1);

  clear_game();
}
END_TEST

Suite *create_backend_suite(void) {
  Suite *s = suite_create("tetris_backend");

  TCase *tc_core = tcase_create("core");
  tcase_add_test(tc_core, init_game_test);
  tcase_add_test(tc_core, create_remove_matrix_test);
  tcase_add_test(tc_core, copy_to_next_test);
  tcase_add_test(tc_core, drop_new_figure_test);
  tcase_add_test(tc_core, check_overlap_test);
  tcase_add_test(tc_core, move_xy_test);
  tcase_add_test(tc_core, rotate_test);
  tcase_add_test(tc_core, attach_test);
  tcase_add_test(tc_core, time_over_test);
  tcase_add_test(tc_core, check_shift_line_test);
  tcase_add_test(tc_core, update_score_test);
  tcase_add_test(tc_core, on_start_state_test);
  tcase_add_test(tc_core, on_spawn_state_test);
  tcase_add_test(tc_core, on_moving_state_test);
  tcase_add_test(tc_core, on_shifting_state_test);
  tcase_add_test(tc_core, on_attaching_state_test);
  tcase_add_test(tc_core, user_input_start_action_test);
  tcase_add_test(tc_core, user_input_pause_toggle_test);
  tcase_add_test(tc_core, user_input_terminate_test);
  tcase_add_test(tc_core, user_input_left_move_test);
  tcase_add_test(tc_core, user_input_right_move_test);
  tcase_add_test(tc_core, user_input_down_move_test);
  tcase_add_test(tc_core, user_input_rotate_test);
  tcase_add_test(tc_core, user_input_ignore_when_paused_test);
  tcase_add_test(tc_core, save_test);
  tcase_add_test(tc_core, update_current_state_test);
  tcase_add_test(tc_core, update_current_state_with_figure_test);

  suite_add_tcase(s, tc_core);

  return s;
}

int main(void) {
  Suite *all[] = {create_backend_suite(), NULL};
  int failed_count = 0;
  for (int i = 0; all[i] != NULL; i++) {
    SRunner *suite_runner = srunner_create(all[i]);
    srunner_run_all(suite_runner, CK_NORMAL);
    failed_count += srunner_ntests_failed(suite_runner);
    srunner_free(suite_runner);
  }
  return (failed_count == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
