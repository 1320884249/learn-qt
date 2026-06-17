#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "canvas.h"
#include <QMainWindow>
class QPushButton;
class QSpinBox;
class MainWindow : public QMainWindow {
  Q_OBJECT
public:
  explicit MainWindow(QWidget *parent = nullptr);
private slots:
  void onColor();
  void onClear();

private:
  Canvas *m_canvas;
  QPushButton *m_colorBtn;
  QSpinBox *m_widthSpin;
  QPushButton *m_eraserBtn;
  QPushButton *m_clearBtn;
};
#endif