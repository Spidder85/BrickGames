#include "dynamic_game_loader.h"

#ifdef _WIN32
#include <windows.h>
#else
#include <dlfcn.h>
#endif

namespace s21 {

DynamicGameLoader::DynamicGameLoader()
    : library_handle_(nullptr), user_input_(nullptr), update_state_(nullptr) {}

DynamicGameLoader::~DynamicGameLoader() { Unload(); }

bool DynamicGameLoader::Load(const std::filesystem::path& library_path,
                             std::string* error) {
  Unload();

#ifdef _WIN32
  library_handle_ = LoadLibraryA(library_path.string().c_str());
  if (library_handle_ == nullptr) {
    if (error != nullptr) {
      *error = "LoadLibrary failed";
    }
    return false;
  }
  user_input_ =
      reinterpret_cast<UserInputFn>(GetProcAddress(
          static_cast<HMODULE>(library_handle_), "userInput"));
  update_state_ =
      reinterpret_cast<UpdateStateFn>(GetProcAddress(
          static_cast<HMODULE>(library_handle_), "updateCurrentState"));
#else
  library_handle_ = dlopen(library_path.string().c_str(), RTLD_NOW);
  if (library_handle_ == nullptr) {
    if (error != nullptr) {
      *error = dlerror();
    }
    return false;
  }
  user_input_ = reinterpret_cast<UserInputFn>(dlsym(library_handle_, "userInput"));
  update_state_ =
      reinterpret_cast<UpdateStateFn>(dlsym(library_handle_, "updateCurrentState"));
#endif

  if (user_input_ == nullptr || update_state_ == nullptr) {
    if (error != nullptr) {
      *error = "Required API symbols are missing";
    }
    Unload();
    return false;
  }

  return true;
}

void DynamicGameLoader::Unload() {
  user_input_ = nullptr;
  update_state_ = nullptr;
  if (library_handle_ == nullptr) {
    return;
  }

#ifdef _WIN32
  FreeLibrary(static_cast<HMODULE>(library_handle_));
#else
  dlclose(library_handle_);
#endif
  library_handle_ = nullptr;
}

bool DynamicGameLoader::IsLoaded() const { return library_handle_ != nullptr; }

void DynamicGameLoader::UserInput(UserAction_t action, bool hold) const {
  if (user_input_ != nullptr) {
    user_input_(action, hold);
  }
}

GameInfo_t DynamicGameLoader::UpdateCurrentState() const {
  GameInfo_t empty_state = {nullptr, nullptr, 0, 0, 0, 0, 0};
  return (update_state_ != nullptr) ? update_state_() : empty_state;
}

}  // namespace s21
