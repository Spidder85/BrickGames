#include "field.h"

#include <string.h>

// Проверка возможности размещения фигуры
bool canPlace(const int field[FIELD_HEIGHT][FIELD_WIDTH],
              const Tetromino_t *tetromino, int x, int y) {
  bool flag = true;
  for (int i = 0; i < 4 && flag; i++) {
    for (int j = 0; j < 4 && flag; j++) {
      if (tetromino->shape[i][j]) {
        int fieldX = x + j;
        int fieldY = y + i;

        // Проверка выхода за границы поля
        if (fieldX < 0 || fieldX >= FIELD_WIDTH || fieldY >= FIELD_HEIGHT) {
          flag = false;
        } else if (fieldY >= 0 && field[fieldY][fieldX]) {
          // Проверка на пересечение с уже размещенными фигурами
          flag = false;
        }
      }
    }
  }
  return flag;
}

// Слияние фигуры с полем
void mergeTetromino(int field[FIELD_HEIGHT][FIELD_WIDTH],
                    const Tetromino_t *tetromino) {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (tetromino->shape[i][j]) {
        int fieldX = tetromino->x + j;
        int fieldY = tetromino->y + i;
        if (fieldX >= 0 && fieldX < FIELD_WIDTH && fieldY >= 0 &&
            fieldY < FIELD_HEIGHT) {
          field[fieldY][fieldX] = tetromino->color;
        }
      }
    }
  }
}

// Очистка заполненный линий, возвращает количество адаленных линий
int clearLines(int field[FIELD_HEIGHT][FIELD_WIDTH]) {
  int linesCleared = 0;

  for (int i = 0; i < FIELD_HEIGHT; i++) {
    bool isFull = true;
    for (int j = 0; j < FIELD_WIDTH && isFull; j++) {
      if (field[i][j] == 0) {
        isFull = false;
      }
    }

    if (isFull) {
      // Сдвигаем все линии выше на одну вниз
      for (int k = i; k > 0; k--) {
        memcpy(field[k], field[k - 1], FIELD_WIDTH * sizeof(int));
      }
      // Очищаем верхней линии
      memset(field[0], 0, FIELD_WIDTH * sizeof(int));

      linesCleared++;
    }
  }
  return linesCleared;
}
