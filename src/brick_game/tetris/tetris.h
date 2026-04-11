#ifndef TETRIS_H
#define TETRIS_H

#include "brick_game.h"
#include "field.h"
#include "figures.h"

// состояние Конечного Автомата
typedef enum {
  STATE_START,
  STATE_SPAWN,
  STATE_MOVE,
  STATE_SHIFT,
  STATE_MERGE,
  STATE_GAMEOVER,
  STATE_PAUSE,
  STATE_TERMINATE
} GameState_t;

// внутреннее состояние игры
typedef struct {
  int field[FIELD_HEIGHT][FIELD_WIDTH];
  Tetromino_t current;
  Tetromino_t next;
  int score;
  int high_score;
  int level;
  int speed;
  bool pause;
  GameState_t state;
  unsigned long last_drop_time;
} TetrisGame;

#endif
