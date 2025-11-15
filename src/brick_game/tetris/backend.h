#ifndef BACKEND
#define BACKEND
/**
 * @file backend.h
 * @brief The main header file of the Tetris game
 *
 * Contains the logic of the tetris game
 */
#include <stdbool.h>   //bool
#include <stdio.h>     // FILE *
#include <stdlib.h>    //rand
#include <sys/time.h>  //gettimeofday

#include "specification.h"

#define COUNT_OF_FIGURES 7
#define SIZE_FIGURE_SQUARE 4
#define HEIGHT 20
#define WIDTH 10
#define FIGURE_START_X (WIDTH + 2) / 2 - SIZE_FIGURE_SQUARE / 2
#define FIGURE_START_Y 0
#define FIELD_BOUNDARIES 2

#define ONELINE 100
#define TWOLINE 300
#define THREELINE 700
#define FOURLINE 1500

#define MAXLEVEL 10
#define NEWLEVEL 600

#define LOWSPEED 50
#define INITIAL_SPEED 700

/**
 * @brief An enum that describes states of the game
 */
typedef enum {
  START,
  SPAWN,
  MOVING,
  SHIFTING,
  ATTACHING,
  GAMEOVER,
  EXIT_STATE,
} tetris_state;

/**
 * @brief A structure that describes the extended state of the game
 */
typedef struct {
  int **field;
  int **next;
  int **current;
  int current_x;
  int current_y;
  int score;
  int high_score;
  int level;
  int speed;
  int pause;
  tetris_state state;
} Extended_Game_info;

/**
 * @brief Updating the current game state with additional information
 * @return A static structure variable that contains extended information about
 * the game's state
 */
Extended_Game_info *extendedGame(void);

/**
 * @brief Updates the current state of the game
 * It is used to pass the returned variable to the draw() function
 * @return A static structure variable containing the current game state
 */
GameInfo_t *Game(void);

/**
 * @brief Сreates and initializes a game
 */
void init_game(void);

/**
 * @brief Сlears the memory
 */
void clear_game(void);

/**
 * @brief Creates a matrix
 * @param rows rows in the matrix
 * @param cols columns in the matrix
 * @return Pointer to the created matrix
 */
int **create_matrix(int rows, int cols);

/**
 * @brief Deletes the matrix
 */
void remove_matrix(int rows, int **matrix);

/**
 * @brief Clears the field if we start the game again.
 */
void clearField(int **field);

/**
 * @brief Game start state
 * @param action action received from the user
 */
void on_start_state(UserAction_t action);

/**
 * @brief The state in which a new figure appears
 */
void on_spawn_state(void);

/**
 * @brief The figure is in motion
 * @param action action received from the user. Specifies how to move the piece
 */
void on_moving_state(UserAction_t action);

/**
 * @brief Moves the shape down if the time has expired
 */
void on_shifting_state(void);

/**
 * @brief Attaches shapes to the field
 */
void on_attaching_state(void);

/**
 * @brief Moves the shape along the coordinates
 * @param dx x offset
 * @param dy y offset
 */
void moveXY(int dx, int dy);

/**
 * @brief Initialize a new shape NEXT
 * @param game current state of the game
 */
void copy_to_next(Extended_Game_info *game);

/**
 * @brief A new figure appears in the field
 * @param game current state of the game
 */
void dropNewFigure(Extended_Game_info *game);

/**
 * @brief Сhecks whether the shape intersects with the field
 */
bool checkOverlap(void);

/**
 * @brief Rotates the shape clockwise
 */
void rotate(void);

/**
 * @brief Returns the shape to its original position if it could not be rotated
 */
void reverse_rot(void);

/**
 * @brief Checks if there is a filled field under the figure
 */
bool attach(void);

/**
 * @brief Returns the last updated time
 * @param update indicates whether to update the time. if variable update = 1,
 * then update
 * @return структуру календарного времени
 */
struct timeval returnTime(int update);

/**
 * @brief Checks if the time has expired for moving the shape down
 */
bool timeOver(void);

/**
 * @brief Saves the shape in the field
 */
void attach_figure_field(void);

/**
 * @brief Checks and deletes filled lines
 * @return number of deleted lines
 */
int check_shift_line(void);

/**
 * @brief Deletes lines
 * @param row line to delete
 */
void delete_line(int row);

/**
 * @brief Updates the account
 * @param count number of deleted lines
 */
void updateScore(int count);

/**
 * @brief Updates the record in the game
 */
void save_result(void);

#endif
