#ifndef SCORE_H
#define SCORE_H

#include <stdbool.h>

// начисление очков за линии
int calculateScore(int lines);

// обновление уровня по текущзему счету
int calculateLevel(int score);

// управление рекордом
int getHighScore(void);
void setHighScore(int score);

#endif
