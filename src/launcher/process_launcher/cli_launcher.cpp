#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>

namespace {

std::filesystem::path ResolveExecutable(const std::string& name) {
  const std::filesystem::path current = std::filesystem::current_path();
  const std::filesystem::path local = current / name;
  const std::filesystem::path release = current / "build_qt_release" / "Release" / name;
  const std::filesystem::path debug = current / "build_qt_check" / "Debug" / name;

  if (std::filesystem::exists(local)) {
    return local;
  }
  if (std::filesystem::exists(release)) {
    return release;
  }
  if (std::filesystem::exists(debug)) {
    return debug;
  }
  return local;
}

int RunExecutable(const std::filesystem::path& executable_path) {
  if (!std::filesystem::exists(executable_path)) {
    std::cerr << "Executable not found: " << executable_path.string() << '\n';
    return 1;
  }

  const std::string command = "\"" + executable_path.string() + "\"";
  return std::system(command.c_str());
}

void PrintMenu() {
  std::cout << "====================\n";
  std::cout << " BrickGame Launcher \n";
  std::cout << "====================\n";
  std::cout << "1. Snake CLI\n";
  std::cout << "2. Tetris CLI\n";
  std::cout << "3. Snake Desktop\n";
  std::cout << "4. Tetris Desktop\n";
  std::cout << "0. Exit\n\n";
  std::cout << "Select: ";
}

}  // namespace

int main() {
  bool running = true;
  while (running) {
    PrintMenu();
    int choice = -1;
    std::cin >> choice;

    switch (choice) {
      case 1:
        RunExecutable(ResolveExecutable("brickgame_cli_snake.exe"));
        break;
      case 2:
        RunExecutable(ResolveExecutable("brickgame_cli_tetris.exe"));
        break;
      case 3:
        RunExecutable(ResolveExecutable("snake_desktop.exe"));
        break;
      case 4:
        RunExecutable(ResolveExecutable("tetris_desktop.exe"));
        break;
      case 0:
        running = false;
        break;
      default:
        std::cout << "Unknown menu item.\n\n";
        break;
    }
  }

  return 0;
}
