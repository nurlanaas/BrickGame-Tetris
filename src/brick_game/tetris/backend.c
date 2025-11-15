#include "backend.h"

const int Shapes[COUNT_OF_FIGURES][SIZE_FIGURE_SQUARE][SIZE_FIGURE_SQUARE] = {
    {{0, 0, 0, 0}, {0, 0, 0, 0}, {1, 1, 1, 1}, {0, 0, 0, 0}},  // stick
    {{0, 0, 0, 0}, {0, 1, 1, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}},  // square
    {{0, 0, 0, 0}, {0, 1, 0, 0}, {0, 1, 1, 1}, {0, 0, 0, 0}},  // L
    {{0, 0, 0, 0}, {0, 0, 0, 1}, {0, 1, 1, 1}, {0, 0, 0, 0}},
    {{0, 0, 0, 0}, {0, 1, 1, 0}, {0, 0, 1, 1}, {0, 0, 0, 0}},  // z
    {{0, 0, 0, 0}, {0, 0, 1, 1}, {0, 1, 1, 0}, {0, 0, 0, 0}},
    {{0, 0, 0, 0}, {0, 0, 1, 0}, {0, 1, 1, 1}, {0, 0, 0, 0}},
};

Extended_Game_info *extendedGame(void) {
  static Extended_Game_info game;
  return &game;
}

GameInfo_t *Game(void) {
  static GameInfo_t basic_game;
  return &basic_game;
}

void init_game(void) {
  Extended_Game_info *game = extendedGame();
  GameInfo_t *basic_game = Game();

  struct timeval tv;
  gettimeofday(&tv, NULL);
  srand(tv.tv_sec * 1000000 + tv.tv_usec);

  game->field =
      create_matrix(HEIGHT + FIELD_BOUNDARIES, WIDTH + FIELD_BOUNDARIES);
  for (int y = 0; y < HEIGHT + FIELD_BOUNDARIES; y++) {
    for (int x = 0; x < WIDTH + FIELD_BOUNDARIES; x++) {
      if (y == 0 || y == HEIGHT + 1) game->field[y][x] = 1;
      if (x == 0 || x == WIDTH + 1) game->field[y][x] = 1;
    }
  }
  game->next = create_matrix(SIZE_FIGURE_SQUARE, SIZE_FIGURE_SQUARE);
  copy_to_next(game);
  game->current = create_matrix(SIZE_FIGURE_SQUARE, SIZE_FIGURE_SQUARE);
  game->state = START;
  basic_game->field =
      create_matrix(HEIGHT + FIELD_BOUNDARIES, WIDTH + FIELD_BOUNDARIES);
  basic_game->next = create_matrix(SIZE_FIGURE_SQUARE, SIZE_FIGURE_SQUARE);
}

void clear_game(void) {
  Extended_Game_info *game = extendedGame();
  GameInfo_t *basic_game = Game();
  remove_matrix(SIZE_FIGURE_SQUARE, game->current);
  remove_matrix(SIZE_FIGURE_SQUARE, game->next);
  remove_matrix(HEIGHT + FIELD_BOUNDARIES, game->field);
  game->field = NULL;
  game->current = NULL;
  game->next = NULL;
  remove_matrix(SIZE_FIGURE_SQUARE, basic_game->next);
  remove_matrix(HEIGHT + FIELD_BOUNDARIES, basic_game->field);
  basic_game->field = NULL;
  basic_game->next = NULL;
}

void copy_to_next(Extended_Game_info *game) {
  int figure = rand() % COUNT_OF_FIGURES;
  for (int y = 0; y < SIZE_FIGURE_SQUARE; y++) {
    for (int x = 0; x < SIZE_FIGURE_SQUARE; x++) {
      game->next[y][x] = 0;
      if (Shapes[figure][y][x] == 1) game->next[y][x] = figure + 1;
    }
  }
}

int **create_matrix(int rows, int cols) {
  int **matrix = calloc(rows, sizeof(int *));
  for (int i = 0; i < rows; i++) {
    matrix[i] = calloc(cols, sizeof(int));
  }
  return matrix;
}

void remove_matrix(int rows, int **matrix) {
  if (matrix == NULL) return;
  for (int i = 0; i < rows; i++) {
    free(matrix[i]);
  }
  free(matrix);
}

void dropNewFigure(Extended_Game_info *game) {
  for (int y = 0; y < SIZE_FIGURE_SQUARE; y++) {
    for (int x = 0; x < SIZE_FIGURE_SQUARE; x++) {
      game->current[y][x] = game->next[y][x];
    }
  }
  game->current_x = FIGURE_START_X;
  game->current_y = FIGURE_START_Y;
  copy_to_next(game);
}

// FSM

void on_start_state(UserAction_t action) {
  FILE *record = fopen("record_score.txt", "r");
  if (record == NULL) record = fopen("record_score.txt", "w");
  Extended_Game_info *game = extendedGame();
  game->score = 0;
  fscanf(record, "%d", &game->high_score);
  game->level = 0;
  game->speed = INITIAL_SPEED;
  game->pause = 0;
  clearField(game->field);
  copy_to_next(game);
  if (action == Start) {
    game->state = SPAWN;
  } else {
    game->state = START;
  }
  fclose(record);
}

void clearField(int **field) {
  for (int y = 1; y < HEIGHT + 1; y++) {
    for (int x = 1; x < WIDTH + 1; x++) {
      field[y][x] = 0;
    }
  }
}

void on_spawn_state(void) {
  Extended_Game_info *game = extendedGame();
  dropNewFigure(game);
  returnTime(1);
  game->state = MOVING;
}

bool attach(void) {
  int connect = 0;
  Extended_Game_info *game = extendedGame();
  for (int y = SIZE_FIGURE_SQUARE - 1; y >= 0; y--) {
    for (int x = 0; x < SIZE_FIGURE_SQUARE; x++) {
      int fx = game->current_x + x;
      int fy = game->current_y + y + 1;
      if (game->current[y][x] != 0 && game->field[fy][fx] != 0) {
        connect = 1;
      }
    }
  }
  return connect;
}

struct timeval returnTime(int update) {
  static struct timeval last_time;
  if (update == 1) gettimeofday(&last_time, NULL);
  return last_time;
}

bool timeOver(void) {
  bool time_over = 0;
  Extended_Game_info *game = extendedGame();
  struct timeval last_time = returnTime(0);
  struct timeval current_time = {0};
  double elapsed_time = 0;
  gettimeofday(&current_time, NULL);
  long long last_mcs = last_time.tv_sec * 1000000 + last_time.tv_usec;
  long long current_mcs = current_time.tv_sec * 1000000 + current_time.tv_usec;

  elapsed_time = (double)(current_mcs - last_mcs);
  if (elapsed_time > game->speed * 1000) {
    time_over = 1;
  }
  return time_over;
}

void moveXY(int dx, int dy) {
  Extended_Game_info *game = extendedGame();
  game->current_y += dy;
  game->current_x += dx;
  if (checkOverlap() == 1) {
    game->current_y -= dy;
    game->current_x -= dx;
  }
}

bool checkOverlap(void) {
  Extended_Game_info *game = extendedGame();
  int overlap = 0;
  for (int y = 0; y < SIZE_FIGURE_SQUARE; y++) {
    for (int x = 0; x < SIZE_FIGURE_SQUARE; x++) {
      int fx = game->current_x + x;
      int fy = game->current_y + y;
      if (fy <= HEIGHT + 1 && fx <= WIDTH + 1 && fx >= 0 &&
          game->field[fy][fx] != 0 && game->current[y][x] != 0) {
        overlap = 1;
      }
    }
  }
  return overlap;
}

void rotate(void) {
  Extended_Game_info *game = extendedGame();
  int rot[SIZE_FIGURE_SQUARE][SIZE_FIGURE_SQUARE];
  for (int y = 0; y < SIZE_FIGURE_SQUARE; y++) {
    for (int x = 0; x < SIZE_FIGURE_SQUARE; x++) {
      rot[y][x] = game->current[x][SIZE_FIGURE_SQUARE - 1 - y];
    }
  }
  for (int y = 0; y < SIZE_FIGURE_SQUARE; y++) {
    for (int x = 0; x < SIZE_FIGURE_SQUARE; x++) {
      game->current[y][x] = rot[y][x];
    }
  }
  if (checkOverlap() == 1) {
    reverse_rot();
  }
}

void reverse_rot(void) {
  Extended_Game_info *game = extendedGame();
  int rot[SIZE_FIGURE_SQUARE][SIZE_FIGURE_SQUARE];
  for (int y = 0; y < SIZE_FIGURE_SQUARE; y++) {
    for (int x = 0; x < SIZE_FIGURE_SQUARE; x++) {
      rot[x][SIZE_FIGURE_SQUARE - 1 - y] = game->current[y][x];
    }
  }
  for (int y = 0; y < SIZE_FIGURE_SQUARE; y++) {
    for (int x = 0; x < SIZE_FIGURE_SQUARE; x++) {
      game->current[y][x] = rot[y][x];
    }
  }
}

void on_moving_state(UserAction_t action) {
  Extended_Game_info *game = extendedGame();
  if (action == Left) moveXY(-1, 0);
  if (action == Right) moveXY(1, 0);
  if (action == Down) moveXY(0, 1);
  if (action == Action) rotate();
  game->state = SHIFTING;
  if (timeOver() && attach()) {
    game->state = ATTACHING;
  }
  if (action == Start) game->state = START;
  if (action == Pause) game->pause = 1;
  if (action == Terminate) game->state = EXIT_STATE;
}

void on_shifting_state(void) {
  Extended_Game_info *game = extendedGame();
  game->state = MOVING;
  if (timeOver()) {
    moveXY(0, 1);
    returnTime(1);
  }
}

void on_attaching_state(void) {
  Extended_Game_info *game = extendedGame();
  attach_figure_field();
  int count = check_shift_line();
  game->state = SPAWN;
  for (int x = 1; x < WIDTH + 1; x++) {
    if (game->field[1][x] != 0 || game->field[2][x] != 0) {
      game->state = GAMEOVER;
      save_result();
      game->pause = 2;
    }
  }
  updateScore(count);
}

void attach_figure_field(void) {
  Extended_Game_info *game = extendedGame();
  for (int y = 0; y < SIZE_FIGURE_SQUARE; y++) {    //
    for (int x = 0; x < SIZE_FIGURE_SQUARE; x++) {  //
      int fx = game->current_x + x;
      int fy = game->current_y + y;
      if (game->current[y][x] != 0) {
        game->field[fy][fx] = game->current[y][x];
      }
    }
  }
  for (int y = 0; y < SIZE_FIGURE_SQUARE; y++) {
    for (int x = 0; x < SIZE_FIGURE_SQUARE; x++) {
      game->current[y][x] = 0;
    }
  }
}

int check_shift_line(void) {
  Extended_Game_info *game = extendedGame();
  int count = 0;
  for (int y = 1; y < HEIGHT + 1; y++) {
    int shift = 1;
    for (int x = 1; x < WIDTH + 1; x++) {
      if (game->field[y][x] == 0) shift = 0;
    }
    if (shift == 1) {
      delete_line(y);
      count++;
    }
  }
  return count;
}

void delete_line(int row) {
  Extended_Game_info *game = extendedGame();
  for (int y = row; y > 1; y--) {
    for (int x = 1; x < WIDTH + 1; x++) {
      game->field[y][x] = game->field[y - 1][x];
    }
  }
  for (int x = 1; x < WIDTH + 1; x++) {
    game->field[1][x] = 0;
  }
}

void updateScore(int count) {
  Extended_Game_info *game = extendedGame();
  if (count == 1) game->score += ONELINE;
  if (count == 2) game->score += TWOLINE;
  if (count == 3) game->score += THREELINE;
  if (count == 4) game->score += FOURLINE;
  if (game->score > game->high_score) game->high_score = game->score;
  int previous_level = game->level;
  game->level = game->score / NEWLEVEL;
  if (game->level > MAXLEVEL) game->level = MAXLEVEL;
  game->speed -= (game->level - previous_level) * LOWSPEED;
}

void save_result(void) {
  Extended_Game_info *game = extendedGame();
  FILE *record = fopen("record_score.txt", "r");
  if (record == NULL) record = fopen("record_score.txt", "w");
  int high_score = 0;
  fscanf(record, "%d", &high_score);
  if (game->high_score > high_score) {
    FILE *new_record = fopen("record_score.txt", "w");
    fprintf(new_record, "%d", game->high_score);
    fclose(new_record);
  }
  fclose(record);
}
