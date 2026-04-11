#include "desktop_main_window.h"

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QLabel>
#include <QMessageBox>
#include <QProcess>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

namespace {

QString ResolveExecutable(const QString& executable_name) {
  const QDir current(QCoreApplication::applicationDirPath());
  const QString local = current.filePath(executable_name);
  const QString parent = current.filePath("../../" + executable_name);

  if (QFileInfo::exists(local)) {
    return QDir::toNativeSeparators(local);
  }
  if (QFileInfo::exists(parent)) {
    return QDir::toNativeSeparators(parent);
  }
  return QDir::toNativeSeparators(local);
}

}  // namespace

DesktopMainWindow::DesktopMainWindow() { BuildUi(); }

void DesktopMainWindow::BuildUi() {
  auto* central = new QWidget(this);
  auto* layout = new QVBoxLayout(central);

  auto* title = new QLabel("BrickGame Launcher", this);
  auto* snake_cli = new QPushButton("Run Snake CLI", this);
  auto* tetris_cli = new QPushButton("Run Tetris CLI", this);
  auto* snake_desktop = new QPushButton("Run Snake Desktop", this);
  auto* tetris_desktop = new QPushButton("Run Tetris Desktop", this);

  title->setStyleSheet("font-size: 24px; font-weight: 700;");
  central->setStyleSheet(
      "background:#f4efe6; color:#1f2937; padding:12px; font-size:16px;");

  layout->addWidget(title);
  layout->addWidget(snake_cli);
  layout->addWidget(tetris_cli);
  layout->addSpacing(8);
  layout->addWidget(snake_desktop);
  layout->addWidget(tetris_desktop);
  layout->addStretch();

  connect(snake_cli, &QPushButton::clicked, this, [this]() {
    LaunchExecutable("brickgame_cli_snake.exe");
  });
  connect(tetris_cli, &QPushButton::clicked, this, [this]() {
    LaunchExecutable("brickgame_cli_tetris.exe");
  });
  connect(snake_desktop, &QPushButton::clicked, this, [this]() {
    LaunchExecutable("snake_desktop.exe");
  });
  connect(tetris_desktop, &QPushButton::clicked, this, [this]() {
    LaunchExecutable("tetris_desktop.exe");
  });

  setCentralWidget(central);
  setWindowTitle("Process Launcher");
  resize(420, 280);
}

void DesktopMainWindow::LaunchExecutable(const QString& executable_name) {
  const QString executable_path = ResolveExecutable(executable_name);
  const bool started = QProcess::startDetached(executable_path);
  if (!started) {
    QMessageBox::warning(this, "Launch error",
                         "Could not start: " + executable_path);
  }
}
