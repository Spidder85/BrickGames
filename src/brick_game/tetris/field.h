#ifndef FIELD_H
#define FIELD_H

#include <stdbool.h>

#include "brick_game.h"
#include "figures.h"

// Проверка возможности размещения фигуры
bool canPlace(const int field[FIELD_HEIGHT][FIELD_WIDTH],
              const Tetromino_t *tetromino, int x, int y);

// Слияние фигуры с полем
void mergeTetromino(int field[FIELD_HEIGHT][FIELD_WIDTH],
                    const Tetromino_t *tetromino);

// Очистка заполненный линий, возвращает количество адаленных линий
int clearLines(int field[FIELD_HEIGHT][FIELD_WIDTH]);

#endif