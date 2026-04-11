#ifndef S21_GUI_DESKTOP_MAIN_WINDOW_H_
#define S21_GUI_DESKTOP_MAIN_WINDOW_H_

#include <QLabel>
#include <QMainWindow>
#include <QPushButton>
#include <QTimer>

#include "game_board_widget.h"

class MainWindow : public QMainWindow {
 public:
  MainWindow();

 protected:
  void keyPressEvent(QKeyEvent* event) override;
  void keyReleaseEvent(QKeyEvent* event) override;

 private:
  void BuildUi();
  void ConnectSignals();
  void RefreshGame();
  void SendAction(UserAction_t action, bool hold = false);
  void UpdateSidebar(const GameInfo_t& info);

  GameBoardWidget* board_;
  QLabel* title_label_;
  QLabel* score_label_;
  QLabel* high_score_label_;
  QLabel* level_label_;
  QLabel* speed_label_;
  QLabel* state_label_;
  QPushButton* start_button_;
  QPushButton* pause_button_;
  QPushButton* quit_button_;
  QTimer timer_;
  bool down_pressed_;
};

#endif  // S21_GUI_DESKTOP_MAIN_WINDOW_H_
