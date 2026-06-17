#include "mainwindow.h"
#include "clipboardmonitor.h"
#include <QApplication>
#include <QCloseEvent>
#include <QHBoxLayout>
#include <QMenu>
#include <QMessageBox>
#include <QStatusBar>
#include <qpushbutton.h>
#include <qsystemtrayicon.h>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
  m_monitor = new ClipboardMonitor(this);
  m_clearBtn = new QPushButton("清空全部", this);
  m_deleteBtn = new QPushButton("删除选中", this);
  m_listWidget = new QListWidget(this);

  QHBoxLayout *btnLayout = new QHBoxLayout();
  btnLayout->addWidget(m_clearBtn);
  btnLayout->addWidget(m_deleteBtn);
  btnLayout->addStretch();

  QWidget *mainWidget = new QWidget(this);
  QVBoxLayout *mainLayout = new QVBoxLayout(mainWidget);
  mainLayout->addLayout(btnLayout);
  mainLayout->addWidget(m_listWidget);
  setCentralWidget(mainWidget);

  statusBar()->showMessage("共 0 条");

  m_tray = new QSystemTrayIcon(this);
  m_tray->setIcon(style()->standardIcon(QStyle::SP_FileDialogDetailedView));
  m_tray->setToolTip("剪贴板管理器");
  m_tray->show();

  QMenu *trayMenu = new QMenu(this);
  trayMenu->addAction("显示窗口", this, &QMainWindow::show);
  trayMenu->addAction("退出", qApp, &QApplication::quit);
  m_tray->setContextMenu(trayMenu);

  connect(m_monitor, &ClipboardMonitor::historyChanged, this,
          &MainWindow::onHistoryChanged);

  connect(m_monitor, &ClipboardMonitor::newItemAdded, this,
          [this](const QString &text) {
            m_tray->showMessage("新剪贴板", text.left(50),
                                QSystemTrayIcon::Information, 2000);
          });

  connect(m_listWidget, &QListWidget::itemDoubleClicked, this,
          &MainWindow::onItemDoubleClicked);

  connect(m_clearBtn, &QPushButton::clicked, this, &MainWindow::onClearAll);
  connect(m_deleteBtn, &QPushButton::clicked, this,
          &MainWindow::onDeleteSelected);

  connect(m_tray, &QSystemTrayIcon::activated, this,
          [this](QSystemTrayIcon::ActivationReason reason) {
            if (reason == QSystemTrayIcon::DoubleClick) {
              showNormal();
              activateWindow();
            }
          });

  onHistoryChanged();
  setWindowTitle("剪贴板管理器");
  resize(500, 400);
}
void MainWindow::onHistoryChanged() {
  m_listWidget->clear();
  const QStringList &history = m_monitor->history();
  for (const QString &text : history) {
    m_listWidget->addItem(text.left(80));
  }
  statusBar()->showMessage(QString("共 %1 条").arg(history.size()));
}

void MainWindow::onDeleteSelected() {
  int row = m_listWidget->currentRow();
  if (row >= 0) {
    m_monitor->remove(row);
  }
}

void MainWindow::onClearAll() {
  QMessageBox::StandardButton btn = QMessageBox::question(
      this, "确认", "确定要清空所有剪贴板历史吗?",
      QMessageBox::Yes | QMessageBox::No, QMessageBox::No);

  if (btn == QMessageBox::Yes) {
    m_monitor->clearHistory();
  }
}
void MainWindow::onItemDoubleClicked(QListWidgetItem *item) {
  int row = m_listWidget->row(item);
  m_monitor->copyToClipboard(row);
  statusBar()->showMessage("已复制到剪贴板", 2000); // 2 秒后自动消失
}

void MainWindow::closeEvent(QCloseEvent *event) {
  hide(); // 隐藏窗口
  m_tray->showMessage("剪贴板管理器", "已最小化到系统托盘，双击打开",
                      QSystemTrayIcon::Information, 2000);
  event->ignore(); // ！！！阻止默认的关闭行为
}