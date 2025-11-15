#ifndef TETRIS
#define TETRIS

#include <locale.h>
#include <stdbool.h>

#include "brick_game/tetris/backend.h"
#include "gui/cli/frontend.h"

/**
 * @brief The game process
 */
void game_loop(void);

#endif
