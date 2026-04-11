#include "desktop_main_window.h"

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QWidget>

namespace {

QString LibraryFileName(const QString& base_name) {
#ifdef _WIN32
  return base_name + ".dll";
#else
  return "lib" + base_name + ".so";
#endif
}

std::filesystem::path ResolveLibraryPath(const QString& base_name) {
  const QString application_dir = QCoreApplication::applicationDirPath();
  const QString local_path =
      application_dir + QDir::separator() + LibraryFileName(base_name);
  return std::filesystem::path(local_path.toStdString());
}

}  // namespace

DesktopMainWindow::DesktopMainWindow()
    : loader_(),
      board_(nullptr),
      status_label_(nullptr),
      score_label_(nullptr),
      high_score_label_(nullptr),
      level_label_(nullptr),
      speed_label_(nullptr),
      game_selector_(nullptr),
      start_button_(nullptr),
      pause_button_(nullptr),
      quit_button_(nullptr),
      timer_(this),
      down_pressed_(false) {
  BuildUi();
  ConnectSignals();
  LoadSelectedBackend();
}

void DesktopMainWindow::keyPressEvent(QKeyEvent* event) {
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
    case Qt::Key_Escape:
      close();
      break;
    default:
      QMainWindow::keyPressEvent(event);
      break;
  }
}

void DesktopMainWindow::keyReleaseEvent(QKeyEvent* event) {
  if (!event->isAutoRepeat() && event->key() == Qt::Key_Down) {
    down_pressed_ = false;
  }
  QMainWindow::keyReleaseEvent(event);
}

void DesktopMainWindow::BuildUi() {
  auto* central = new QWidget(this);
  auto* root = new QHBoxLayout(central);
  auto* side = new QVBoxLayout();

  board_ = new GameBoardWidget(this);
  game_selector_ = new QComboBox(this);
  game_selector_->addItem("Snake backend", "snake_backend");
  game_selector_->addItem("Tetris backend", "tetris_backend");
  status_label_ = new QLabel("No backend loaded", this);
  score_label_ = new QLabel(this);
  high_score_label_ = new QLabel(this);
  level_label_ = new QLabel(this);
  speed_label_ = new QLabel(this);
  start_button_ = new QPushButton("Start", this);
  pause_button_ = new QPushButton("Pause", this);
  quit_button_ = new QPushButton("Terminate", this);

  side->addWidget(game_selector_);
  side->addWidget(status_label_);
  side->addWidget(start_button_);
  side->addWidget(pause_button_);
  side->addWidget(quit_button_);
  side->addSpacing(10);
  side->addWidget(score_label_);
  side->addWidget(high_score_label_);
  side->addWidget(level_label_);
  side->addWidget(speed_label_);
  side->addStretch();

  root->addWidget(board_, 2);
  root->addLayout(side, 1);

  central->setStyleSheet(
      "background:#10212b; color:#f8fafc; font-size:16px; padding:8px;");
  setCentralWidget(central);
  setWindowTitle("Plugin Launcher");
  resize(820, 680);
}

void DesktopMainWindow::ConnectSignals() {
  connect(game_selector_, &QComboBox::currentIndexChanged, this, [this](int) {
    LoadSelectedBackend();
  });
  connect(start_button_, &QPushButton::clicked, this,
          [this]() { SendAction(Start); });
  connect(pause_button_, &QPushButton::clicked, this,
          [this]() { SendAction(Pause); });
  connect(quit_button_, &QPushButton::clicked, this, [this]() {
    SendAction(Terminate);
  });
  connect(&timer_, &QTimer::timeout, this, [this]() { RefreshGame(); });
  timer_.start(16);
}

void DesktopMainWindow::LoadSelectedBackend() {
  std::string error;
  const std::filesystem::path library_path =
      ResolveLibraryPath(game_selector_->currentData().toString());
  if (!loader_.Load(library_path, &error)) {
    status_label_->setText("Load error: " + QString::fromStdString(error));
    return;
  }

  status_label_->setText("Loaded: " + game_selector_->currentText());
  loader_.UserInput(Start, false);
  RefreshGame();
}

void DesktopMainWindow::RefreshGame() {
  if (!loader_.IsLoaded()) {
    return;
  }
  if (down_pressed_) {
    loader_.UserInput(Down, true);
  }
  const GameInfo_t state = loader_.UpdateCurrentState();
  board_->SetGameInfo(state);
  UpdateSidebar(state);
}

void DesktopMainWindow::SendAction(UserAction_t action, bool hold) {
  if (!loader_.IsLoaded()) {
    QMessageBox::warning(this, "Backend error", "No game backend loaded.");
    return;
  }
  loader_.UserInput(action, hold);
  RefreshGame();
}

void DesktopMainWindow::UpdateSidebar(const GameInfo_t& info) {
  score_label_->setText(QString("Score: %1").arg(info.score));
  high_score_label_->setText(QString("High score: %1").arg(info.high_score));
  level_label_->setText(QString("Level: %1").arg(info.level));
  speed_label_->setText(QString("Speed/Tick: %1").arg(info.speed));
}
