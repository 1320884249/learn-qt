#include "mainwindow.h"
#include <QApplication>
int main(int argc, char *argv[]) {
  qputenv("QT_MEDIA_BACKEND", "ffmpeg");
  QApplication app(argc, argv);
  MainWindow *a = new MainWindow;
  a->show();
  return app.exec();
}
