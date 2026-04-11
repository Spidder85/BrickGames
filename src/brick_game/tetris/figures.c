#include "figures.h"

#include <stdlib.h>
#include <time.h>

#include "field.h"

// базовае формы фигур
static const int TETROMINO_BASE_SHAPE[TETROMINO_COUNT][4][4] = {
    // I - TETROMINO_I
    {{0, 0, 0, 0}, {1, 1, 1, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    // O - TETROMINO_O
    {{0, 1, 1, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    // T - TETROMINO_T
    {{0, 1, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    // S - TETROMINO_S
    {{0, 0, 0, 0}, {0, 1, 1, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}},
    // Z - TETROMINO_Z
    {{0, 0, 0, 0}, {1, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}},
    // J - TETROMINO_J
    {{1, 0, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    // L - TETROMINO_L
    {{0, 0, 1, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}};

// вспоомогательная функция для копирования матрицы (Тетромино)
static void cpyShape(const int src[4][4], int dst[4][4]) {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      dst[i][j] = src[i][j];
    }
  }
}

// NB: в BrickGame вращаем только верхний левый 3x3 блок, а не всю 4x4 матрицу.
// Это имитирует поведение китайских консолей, а не SRS из Nintendo.
void rotateTetromino(Tetromino_t *tetromino) {
  if (tetromino->type == TETROMINO_O) {
    return;
  } else if (tetromino->type == TETROMINO_I) {
    if (tetromino->shape[1][0] == 1) {  // в положении 0
                                        // if (tetromino->rotation == 0) {
      int rotated[4][4] = {
          {0, 0, 1, 0}, {0, 0, 1, 0}, {0, 0, 1, 0}, {0, 0, 1, 0}};
      cpyShape(rotated, tetromino->shape);
    } else {
      cpyShape(TETROMINO_BASE_SHAPE[tetromino->type], tetromino->shape);
    }
    // tetromino->rotation = (tetromino->rotation + 1) % 2;
    tetromino->rotation =
        tetromino->shape[0][2] && tetromino->shape[1][2] ? 1 : 0;
    return;
  }

  int rotated[4][4] = {0};

  // поворот матрици 3x3 (центр фигуры)
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      rotated[i][j] = tetromino->shape[2 - j][i];
    }
  }

  // копирование матрици обратно
  cpyShape(rotated, tetromino->shape);

  // Определяем максимальное кол-во вращений
  int rotateMaxCnt = 0;
  if (tetromino->type == TETROMINO_S || tetromino->type == TETROMINO_Z)
    rotateMaxCnt = 2;  // S и Z - имеют 2 уникальных состояния]
  else
    rotateMaxCnt = 4;  // остальные - 4 состояния

  // обновляем счетчик поворотов для отладки и возможного wall kick
  tetromino->rotation = (tetromino->rotation + 1) % rotateMaxCnt;
}

// Создаем новую фигуру и инициализируем ее
Tetromino_t createTetromino(TetrominoType_t type) {
  Tetromino_t tetromino = {0};
  tetromino.type = type;

  // инициализация генератора случайных чисел (только один раз)
  static bool rand_initialized = false;
  if (!rand_initialized) {
    srand(time(NULL));
    rand_initialized = true;
  }

  int startRotate = 0;

  if (type == TETROMINO_O) {
    startRotate = 0;
  } else if (type == TETROMINO_I || type == TETROMINO_S ||
             type == TETROMINO_Z) {
    startRotate = rand() % 2;
  } else {
    startRotate = rand() % 4;
  }

  // копируем базовую фигуру
  cpyShape(TETROMINO_BASE_SHAPE[type], tetromino.shape);

  // поворачиваем фигуру до начального состояния
  for (int i = 0; i < startRotate; i++) rotateTetromino(&tetromino);
  // tetromino.rotation = startRotate;

  tetromino.x = FIELD_WIDTH / 2 - 2;  // стартовая позиция фигуры - центр поля
  tetromino.y = 0;
  tetromino.color = type + 2;

  return tetromino;
}
