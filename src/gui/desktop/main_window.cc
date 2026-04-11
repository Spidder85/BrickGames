#include "main_window.h"

#include <QHBoxLayout>
#include <QKeyEvent>
#include <QVBoxLayout>
#include <QWidget>

extern "C" {
#include "../../brick_game/common/brick_game.h"
}

MainWindow::MainWindow()
    : board_(nullptr),
      title_label_(nullptr),
      score_label_(nullptr),
      high_score_label_(nullptr),
      level_label_(nullptr),
      speed_label_(nullptr),
      state_label_(nullptr),
      start_button_(nullptr),
      pause_button_(nullptr),
      quit_button_(nullptr),
      timer_(this),
      down_pressed_(false) {
  BuildUi();
  ConnectSignals();
  RefreshGame();
}

void MainWindow::keyPressEvent(QKeyEvent* event) {
  if (event->isAutoRepeat()) {
    return;
  }

  switch (event->key()) {
    case Qt::Key_Left:
      SendAction(Left);
      break;
    case Qt::Key_Right:
      SendAction(Right);
      break;
    case Qt::Key_Up:
      SendAction(Up);
      break;
    case Qt::Key_Down:
      down_pressed_ = true;
      SendAction(Down, true);
      break;
    case Qt::Key_Space:
      SendAction(Action);
      break;
    case Qt::Key_P:
      SendAction(Pause);
      break;
    case Qt::Key_S:
      SendAction(Start);
      break;
    case Qt::Key_Q:
    case Qt::Key_Escape:
      SendAction(Terminate);
      close();
      break;
    default:
      QMainWindow::keyPressEvent(event);
      break;
  }
}

void MainWindow::keyReleaseEvent(QKeyEvent* event) {
  if (!event->isAutoRepeat() && event->key() == Qt::Key_Down) {
    down_pressed_ = false;
  }
  QMainWindow::keyReleaseEvent(event);
}

void MainWindow::BuildUi() {
  auto* central = new QWidget(this);
  auto* root = new QHBoxLayout(central);
  auto* side = new QVBoxLayout();

  board_ = new GameBoardWidget(this);
  title_label_ = new QLabel("BrickGame v2.0", this);

  start_button_ = new QPushButton("Start", this);
  pause_button_ = new QPushButton("Pause", this);
  quit_button_ = new QPushButton("Quit", this);
  score_label_ = new QLabel(this);
  high_score_label_ = new QLabel(this);
  level_label_ = new QLabel(this);
  speed_label_ = new QLabel(this);
  state_label_ = new QLabel(this);

  title_label_->setStyleSheet(
      "font-size: 24px; font-weight: 700; color: #f9fafb;");
  central->setStyleSheet(
      "background-color: #0f172a; color: #e5e7eb; font-size: 16px;");

  side->addWidget(title_label_);
  side->addWidget(start_button_);
  side->addWidget(pause_button_);
  side->addWidget(quit_button_);
  side->addSpacing(12);
  side->addWidget(score_label_);
  side->addWidget(high_score_label_);
  side->addWidget(level_label_);
  side->addWidget(speed_label_);
  side->addWidget(state_label_);
  side->addStretch();

  root->addWidget(board_, 2);
  root->addLayout(side, 1);
  setCentralWidget(central);
  setWindowTitle("BrickGame Desktop");
  resize(760, 680);
}

void MainWindow::ConnectSignals() {
  connect(&timer_, &QTimer::timeout, this, [this]() { RefreshGame(); });
  connect(start_button_, &QPushButton::clicked, this,
          [this]() { SendAction(Start); });
  connect(pause_button_, &QPushButton::clicked, this,
          [this]() { SendAction(Pause); });
  connect(quit_button_, &QPushButton::clicked, this, [this]() {
    SendAction(Terminate);
    close();
  });
  timer_.start(16);
}

void MainWindow::RefreshGame() {
  if (down_pressed_) {
    userInput(Down, true);
  }
  GameInfo_t info = updateCurrentState();
  board_->SetGameInfo(info);
  UpdateSidebar(info);
}

void MainWindow::SendAction(UserAction_t action, bool hold) {
  userInput(action, hold);
  RefreshGame();
}

void MainWindow::UpdateSidebar(const GameInfo_t& info) {
  score_label_->setText(QString("Score: %1").arg(info.score));
  high_score_label_->setText(QString("High score: %1").arg(info.high_score));
  level_label_->setText(QString("Level: %1").arg(info.level));
  speed_label_->setText(QString("Tick: %1 ms").arg(info.speed));
  state_label_->setText(info.pause ? "State: paused/finished" : "State: active");
}
