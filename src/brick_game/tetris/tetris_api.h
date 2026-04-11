#ifndef S21_BRICK_GAME_TETRIS_TETRIS_API_H_
#define S21_BRICK_GAME_TETRIS_TETRIS_API_H_

#include "../common/brick_game.h"

#ifdef __cplusplus
extern "C" {
#endif

void userInput(UserAction_t action, bool hold);
GameInfo_t updateCurrentState(void);

#ifdef __cplusplus
}
#endif

#endif  // S21_BRICK_GAME_TETRIS_TETRIS_API_H_
