#include "score.h"

#include "storage.h"

// начисление очков за линии
int calculateScore(int lines) {
  int score = 0;
  switch (lines) {
    case 1:
      score = 100;
      break;
    case 2:
      score = 300;
      break;
    case 3:
      score = 700;
      break;
    case 4:
      score = 1500;
      break;
    default:
      break;
  }
  return score;
}

// вычисление уровня по текущему счету (каждые 600 очков)
int calculateLevel(int score) {
  int level = score / 600 + 1;
  if (level > 10) level = 10;
  return level;
}

// управление рекордом
int getHighScore(void) { return readHighScoreFromFile(); }

void setHighScore(int score) {
  int highScore = getHighScore();
  if (score > highScore) {
    writeHighScoreToFile(score);
  }
}
