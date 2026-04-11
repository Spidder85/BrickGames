#ifndef BRICK_GAME_H
#define BRICK_GAME_H

#include <stdbool.h>

#define FIELD_WIDTH 10
#define FIELD_HEIGHT 20

typedef enum {
  Start,
  Pause,
  Terminate,
  Left,
  Right,
  Up,  // не используется
  Down,
  Action
} UserAction_t;

typedef struct {
  int **field;  // 20x10
  int **next;   // 4x4 - превью фигуры
  int score;
  int high_score;
  int level;
  int speed;
  int pause;
} GameInfo_t;

// Public API
void userInput(UserAction_t action, bool hold);
GameInfo_t updateCurrentState(void);

#endif
