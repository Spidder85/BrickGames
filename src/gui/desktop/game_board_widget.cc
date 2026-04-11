#include "game_board_widget.h"

#include <QPainter>

namespace {

QColor CellColor(int value) {
  switch (value) {
    case 1:
      return QColor("#ef4444");
    case 2:
      return QColor("#22c55e");
    case 3:
      return QColor("#16a34a");
    case 4:
      return QColor("#38bdf8");
    case 5:
      return QColor("#f59e0b");
    case 6:
      return QColor("#8b5cf6");
    case 7:
      return QColor("#eab308");
    case 8:
      return QColor("#f97316");
    default:
      return QColor("#1f2937");
  }
}

}  // namespace

GameBoardWidget::GameBoardWidget(QWidget* parent) : QWidget(parent), info_{} {
  setMinimumSize(300, 600);
  setFocusPolicy(Qt::NoFocus);
}

void GameBoardWidget::SetGameInfo(const GameInfo_t& info) {
  info_ = info;
  update();
}

void GameBoardWidget::paintEvent(QPaintEvent* event) {
  QWidget::paintEvent(event);

  QPainter painter(this);
  painter.setRenderHint(QPainter::Antialiasing, false);
  painter.fillRect(rect(), QColor("#111827"));

  const int cell_width = width() / FIELD_WIDTH;
  const int cell_height = height() / FIELD_HEIGHT;

  for (int row = 0; row < FIELD_HEIGHT; ++row) {
    for (int col = 0; col < FIELD_WIDTH; ++col) {
      QRect cell_rect(col * cell_width, row * cell_height, cell_width - 1,
                      cell_height - 1);
      painter.fillRect(cell_rect, QColor("#1f2937"));
      painter.setPen(QColor("#111827"));
      painter.drawRect(cell_rect);
      if (info_.field != nullptr && info_.field[row] != nullptr &&
          info_.field[row][col] != 0) {
        painter.fillRect(cell_rect.adjusted(1, 1, -1, -1),
                         CellColor(info_.field[row][col]));
      }
    }
  }
}
