#ifndef DEFINES
#define DEFINES

/**
 * @file frontend.h
 * @brief Сontains functions for displaying; processing user input
 */

#include <ncurses.h>
#include <stdlib.h>  // exit()
#include <string.h>  //strlen
#include <wchar.h>   // width char

#include "../../brick_game/tetris/specification.h"
// #ifdef __MACH__
#define FILLED_CELL L"██"
// #endif
// #ifdef __unix__
// #define FILLED_CELL "**"
// #endif

#define SPACE ' '  //< The key code for rotating the shape
#define PAUSE 'p'  //< The key code for pausing/continuing the game
#define ESCAPE 27  //< The key code to exit the game
#define ENTER 10   //< The key code to start the game

#define FIELD_BOUNDARIES 2
#define SIZE_FIGURE_SQUARE 4
#define HEIGHT 20
#define WIDTH 10
#define FIGURE_START_Y 0
#define SCALE 2  //< The scale, how much the field width has increased

/**
 * @brief Initializes ncurses libraries
 * @param time delay in milliseconds
 */
#define GUI_INIT(time)    \
  {                       \
    initscr();            \
    noecho();             \
    curs_set(0);          \
    keypad(stdscr, TRUE); \
    timeout(time);        \
    cbreak();             \
    refresh();            \
  }

#define GET_USER_INPUT getch()

/**
 * @brief Processing the key entered by the user
 * @param user_input нажатая клавиша
 * @return An action depending on the key pressed by the user
 */
UserAction_t get_action(int user_input);

/**
 * @brief Renders the game
 */
void render(GameInfo_t current_state);
/**
 * @brief Fills in the field
 * @param current_state information about the game
 * @param win the window where the game takes place
 */
void game_win(GameInfo_t current_state, WINDOW *win);
/**
 * @brief Fills the window with information about the next shape, score, etc.
 * @param current_state information about the game
 * @param info the window where the information is displayed
 */
void info_win(GameInfo_t current_state, WINDOW *info);
#endif
