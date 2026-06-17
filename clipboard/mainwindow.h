#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "clipboardmonitor.h"
#include <QListWidget>
#include <QMainWindow>
#include <QPushButton>
#include <QSystemTrayIcon>

class MainWindow : public QMainWindow {
  Q_OBJECT
public:
  MainWindow(QWidget *parent = nullptr);

protected:
  void closeEvent(QCloseEvent *event) override;

private:
  QListWidget *m_listWidget;
  QPushButton *m_clearBtn;
  QPushButton *m_deleteBtn;
  ClipboardMonitor *m_monitor;
  QSystemTrayIcon *m_tray;

private slots:
  void onHistoryChanged();
  void onDeleteSelected();
  void onClearAll();
  void onItemDoubleClicked(QListWidgetItem *item);
};
#endif
