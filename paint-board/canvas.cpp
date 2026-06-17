#include "canvas.h"
#include <QMouseEvent>
#include <QPainter>
#include <qevent.h>
#include <qnamespace.h>

Canvas::Canvas(QWidget *parent)
    : QWidget(parent), m_penWidth(3), m_penColor(Qt::black), m_drawing(false),
      m_eraser(false) {
  setMinimumSize(400, 300);
  setMouseTracking(true);
  m_image = QImage(size(), QImage::Format_ARGB32_Premultiplied);
  m_image.fill(Qt::white);
}

void Canvas::setPenColor(QColor color) { m_penColor = color; }
void Canvas::setPenWidth(int width) { m_penWidth = width; }
void Canvas::setEraser(bool erase) { m_eraser = erase; }

void Canvas::mousePressEvent(QMouseEvent *event) {
  if (event->button() == Qt::LeftButton) {
    m_lastPoint = event->position().toPoint();
    m_drawing = true;
  }
}

void Canvas::mouseMoveEvent(QMouseEvent *event) {
  if (!m_drawing)
    return;

  QPainter painter(&m_image);
  painter.setRenderHint(QPainter::Antialiasing);

  QColor drawColor = m_eraser ? Qt::white : m_penColor;
  painter.setPen(QPen(drawColor, m_penWidth, Qt::SolidLine, Qt::RoundCap));

  painter.drawLine(m_lastPoint, event->position().toPoint());
  m_lastPoint = event->position().toPoint();
  update();
}

void Canvas::mouseReleaseEvent(QMouseEvent *event) {
  if (event->button() == Qt::LeftButton) {
    m_drawing = false;
  }
}

void Canvas::paintEvent(QPaintEvent *event) {
  QPainter painter(this);
  painter.drawImage(0, 0, m_image);
}

void Canvas::resizeEvent(QResizeEvent *event) {
  QImage newImage(event->size(), QImage::Format_ARGB32_Premultiplied);
  newImage.fill(Qt::white);

  QPainter painter(&newImage);
  painter.drawImage(0, 0, m_image);
  m_image = newImage;
  QWidget::resizeEvent(event);
}

void Canvas::clear() {
  m_image.fill(Qt::white);
  update();
}
