#include <filesystem>
#include <iostream>
#include <string>

#include "dynamic_game_loader.h"

namespace {

std::filesystem::path ResolveLibrary(const std::string& name) {
  const std::filesystem::path current = std::filesystem::current_path();
#ifdef _WIN32
  const std::string suffix = ".dll";
#else
  const std::string suffix = ".so";
#endif
  return current / (name + suffix);
}

void DrawField(const GameInfo_t& state) {
  if (state.field == nullptr) {
    return;
  }
  for (int row = 0; row < FIELD_HEIGHT; ++row) {
    for (int col = 0; col < FIELD_WIDTH; ++col) {
      std::cout << (state.field[row][col] ? "[]" : "..");
    }
    std::cout << '\n';
  }
  std::cout << "Score: " << state.score << "  Level: " << state.level
            << "  High: " << state.high_score << "\n\n";
}

}  // namespace

int main() {
  std::cout << "Plugin CLI Launcher\n";
  std::cout << "1. Snake\n";
  std::cout << "2. Tetris\n";
  std::cout << "Select: ";

  int choice = 0;
  std::cin >> choice;

  const std::string library_name =
      (choice == 1) ? "snake_backend" : "tetris_backend";

  s21::DynamicGameLoader loader;
  std::string error;
  if (!loader.Load(ResolveLibrary(library_name), &error)) {
    std::cerr << "Could not load backend: " << error << '\n';
    return 1;
  }

  loader.UserInput(Start, false);

  bool running = true;
  while (running) {
    const GameInfo_t state = loader.UpdateCurrentState();
    DrawField(state);

    std::cout << "a/d/w/s - move, space - action, p - pause, q - quit\n";
    std::cout << "Input: ";

    std::string token;
    std::cin >> token;

    if (token == "a") {
      loader.UserInput(Left, false);
    } else if (token == "d") {
      loader.UserInput(Right, false);
    } else if (token == "w") {
      loader.UserInput(Up, false);
    } else if (token == "s") {
      loader.UserInput(Down, false);
    } else if (token == "p") {
      loader.UserInput(Pause, false);
    } else if (token == "space") {
      loader.UserInput(Action, false);
    } else if (token == "q") {
      loader.UserInput(Terminate, false);
      running = false;
    }
  }

  return 0;
}
