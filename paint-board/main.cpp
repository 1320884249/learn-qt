#include "mainwindow.h"
#include <QApplication>
#include <qapplication.h>
int main(int argc, char *argv[]) {
  QApplication app(argc, argv);
  MainWindow *a = new MainWindow;
  a->show();
  return app.exec();
}