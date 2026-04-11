#ifndef FIGURES_H
#define FIGURES_H

#include <stdbool.h>

// #define TERMINO_SIZE 4

// типы тетроминов
typedef enum {
  TETROMINO_I,
  TETROMINO_O,
  TETROMINO_T,
  TETROMINO_S,
  TETROMINO_Z,
  TETROMINO_J,
  TETROMINO_L,
  TETROMINO_COUNT
} TetrominoType_t;

// структура тетроминов
typedef struct {
  int x, y;
  TetrominoType_t type;
  int rotation;
  int shape[4][4];
  int color;
} Tetromino_t;

// функции для тетроминов
Tetromino_t createTetromino(TetrominoType_t type);
void rotateTetromino(Tetromino_t *tetromino);

#endif
