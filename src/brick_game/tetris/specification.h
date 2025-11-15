#ifndef FSM
#define FSM

#include <stdbool.h>
/**
 * @file specification.h
 * @brief Tetris Game API
 */

typedef enum {
  Start,      //< starts the game
  Pause,      //< pauses the game
  Terminate,  ///< stop game
  Left,       //< moves the figure left
  Right,      //< moves the figure right
  Up,         ///< no use
  Down,       ///< moves the figure down
  Action      ///< rotate figure
} UserAction_t;

/**
 * @brief A structure that describes the state of a game
 */
typedef struct {
  int **field;
  int **next;
  int score;
  int high_score;
  int level;
  int speed;
  int pause;
} GameInfo_t;

/**
 * @brief Processes the user's action, and transitioning to the desired game
 * state
 */
void userInput(UserAction_t action, bool hold);

/**
 * @brief Updates the current state of the game: moving the extended version to
 * the basic version
 */
GameInfo_t updateCurrentState(void);

#endif
