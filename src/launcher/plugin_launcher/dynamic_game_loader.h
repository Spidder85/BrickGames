#ifndef S21_LAUNCHER_PLUGIN_DYNAMIC_GAME_LOADER_H_
#define S21_LAUNCHER_PLUGIN_DYNAMIC_GAME_LOADER_H_

#include <filesystem>
#include <string>

extern "C" {
#include "../../brick_game/common/brick_game.h"
}

namespace s21 {

class DynamicGameLoader {
 public:
  using UserInputFn = void (*)(UserAction_t, bool);
  using UpdateStateFn = GameInfo_t (*)(void);

  DynamicGameLoader();
  ~DynamicGameLoader();

  bool Load(const std::filesystem::path& library_path, std::string* error);
  void Unload();

  bool IsLoaded() const;
  void UserInput(UserAction_t action, bool hold) const;
  GameInfo_t UpdateCurrentState() const;

 private:
  void* library_handle_;
  UserInputFn user_input_;
  UpdateStateFn update_state_;
};

}  // namespace s21

#endif  // S21_LAUNCHER_PLUGIN_DYNAMIC_GAME_LOADER_H_
