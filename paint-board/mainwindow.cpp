#include "mainwindow.h"
#include <QColorDialog>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QToolBar>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
  // === 画布 ===
  m_canvas = new Canvas(this);
  setCentralWidget(m_canvas);

  // === 工具栏 ===
  QToolBar *toolBar = addToolBar("工具");

  // 颜色按钮
  m_colorBtn = new QPushButton("🎨 颜色", this);
  connect(m_colorBtn, &QPushButton::clicked, this, &MainWindow::onColor);
  toolBar->addWidget(m_colorBtn);

  // 线宽
  toolBar->addWidget(new QLabel(" 粗细 ", this));
  m_widthSpin = new QSpinBox(this);
  m_widthSpin->setRange(1, 50);
  m_widthSpin->setValue(3);
  connect(m_widthSpin, QOverload<int>::of(&QSpinBox::valueChanged), m_canvas,
          &Canvas::setPenWidth);
  toolBar->addWidget(m_widthSpin);

  // 橡皮擦
  m_eraserBtn = new QPushButton("🧹 橡皮擦", this);
  m_eraserBtn->setCheckable(true);
  connect(m_eraserBtn, &QPushButton::toggled, m_canvas, &Canvas::setEraser);
  toolBar->addWidget(m_eraserBtn);

  // 清空
  m_clearBtn = new QPushButton("🗑 清空", this);
  connect(m_clearBtn, &QPushButton::clicked, this, &MainWindow::onClear);
  toolBar->addWidget(m_clearBtn);

  // === 窗口 ===
  setWindowTitle("简易画板");
  resize(800, 600);
}

void MainWindow::onColor() {
  QColor color =
      QColorDialog::getColor(m_canvas->penColor(), this, "选择画笔颜色");
  if (color.isValid()) {
    m_canvas->setPenColor(color);
    m_eraserBtn->setChecked(false); // 选了颜色就退出橡皮擦
  }
}

void MainWindow::onClear() {
  QMessageBox::StandardButton btn = QMessageBox::question(
      this, "确认", "确定要清空画布吗？", QMessageBox::Yes | QMessageBox::No,
      QMessageBox::No);

  if (btn == QMessageBox::Yes) {
    m_canvas->clear();
  }
}