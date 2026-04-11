#ifndef S21_BRICK_GAME_COMMON_GAME_INTERFACE_H_
#define S21_BRICK_GAME_COMMON_GAME_INTERFACE_H_

#include "brick_game.h"

namespace s21 {

class IGame {
 public:
  virtual ~IGame() = default;

  virtual void HandleInput(UserAction_t action, bool hold) = 0;
  virtual GameInfo_t Update() = 0;
};

}  // namespace s21

#endif  // S21_BRICK_GAME_COMMON_GAME_INTERFACE_H_
