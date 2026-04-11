#ifndef S21_LAUNCHER_PLUGIN_DESKTOP_MAIN_WINDOW_H_
#define S21_LAUNCHER_PLUGIN_DESKTOP_MAIN_WINDOW_H_

#include <QComboBox>
#include <QLabel>
#include <QMainWindow>
#include <QPushButton>
#include <QTimer>

#include "dynamic_game_loader.h"
#include "game_board_widget.h"

class DesktopMainWindow : public QMainWindow {
 public:
  DesktopMainWindow();

 protected:
  void keyPressEvent(QKeyEvent* event) override;
  void keyReleaseEvent(QKeyEvent* event) override;

 private:
  void BuildUi();
  void ConnectSignals();
  void LoadSelectedBackend();
  void RefreshGame();
  void SendAction(UserAction_t action, bool hold = false);
  void UpdateSidebar(const GameInfo_t& info);

  s21::DynamicGameLoader loader_;
  GameBoardWidget* board_;
  QLabel* status_label_;
  QLabel* score_label_;
  QLabel* high_score_label_;
  QLabel* level_label_;
  QLabel* speed_label_;
  QComboBox* game_selector_;
  QPushButton* start_button_;
  QPushButton* pause_button_;
  QPushButton* quit_button_;
  QTimer timer_;
  bool down_pressed_;
};

#endif  // S21_LAUNCHER_PLUGIN_DESKTOP_MAIN_WINDOW_H_
