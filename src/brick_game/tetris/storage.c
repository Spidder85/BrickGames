#include "storage.h"

#include <stdio.h>

#define HIGH_SCORE_FILE "highscore.dat"

// чтение рекорда из файла
int readHighScoreFromFile(void) {
  int score = 0;
  FILE *file = fopen(HIGH_SCORE_FILE, "rb");
  if (file) {
    fread(&score, sizeof(int), 1, file);
    fclose(file);
  }
  return score;
}

void writeHighScoreToFile(int score) {
  FILE *file = fopen(HIGH_SCORE_FILE, "wb");
  if (file) {
    fwrite(&score, sizeof(int), 1, file);
    fclose(file);
  }
}
