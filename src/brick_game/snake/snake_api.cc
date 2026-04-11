#include "snake_api.h"

#include "snake_game.h"

namespace {

s21::SnakeGame& GetSnakeGame() {
  static s21::SnakeGame game;
  return game;
}

}  // namespace

extern "C" {

void userInput(UserAction_t action, bool hold) {
  GetSnakeGame().HandleInput(action, hold);
}

GameInfo_t updateCurrentState(void) { return GetSnakeGame().Update(); }

}  // extern "C"
