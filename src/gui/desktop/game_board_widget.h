#ifndef S21_GUI_DESKTOP_GAME_BOARD_WIDGET_H_
#define S21_GUI_DESKTOP_GAME_BOARD_WIDGET_H_

#include <QWidget>

extern "C" {
#include "../../brick_game/common/brick_game.h"
}

class GameBoardWidget : public QWidget {
 public:
  explicit GameBoardWidget(QWidget* parent = nullptr);

  void SetGameInfo(const GameInfo_t& info);

 protected:
  void paintEvent(QPaintEvent* event) override;

 private:
  GameInfo_t info_;
};

#endif  // S21_GUI_DESKTOP_GAME_BOARD_WIDGET_H_
