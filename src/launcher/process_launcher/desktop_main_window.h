#ifndef S21_LAUNCHER_PROCESS_DESKTOP_MAIN_WINDOW_H_
#define S21_LAUNCHER_PROCESS_DESKTOP_MAIN_WINDOW_H_

#include <QMainWindow>

class DesktopMainWindow : public QMainWindow {
 public:
  DesktopMainWindow();

 private:
  void BuildUi();
  void LaunchExecutable(const QString& executable_name);
};

#endif  // S21_LAUNCHER_PROCESS_DESKTOP_MAIN_WINDOW_H_
