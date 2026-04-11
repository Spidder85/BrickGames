#include <QApplication>

#include "desktop_main_window.h"

int main(int argc, char* argv[]) {
  QApplication application(argc, argv);
  DesktopMainWindow window;
  window.show();
  return application.exec();
}
