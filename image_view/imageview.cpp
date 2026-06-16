#include "imageview.h"
#include <qevent.h>
#include <qnamespace.h>
#include <qpalette.h>
#include <qpixmap.h>
#include <qtransform.h>
#include <qwidget.h>
ImageView::ImageView(QWidget *parent)
    : m_scaleFactor(1.0), m_fitToWindow(true), m_rotation(0) {
  setAcceptDrops(true);
  setMinimumSize(200, 200);
  QPalette pal = palette();
  pal.setColor(QPalette::Window, QColor(45, 45, 45));
  setPalette(pal);
  setAutoFillBackground(true);
}

void ImageView::setImage(const QString &path) {
  m_currentPath = path;
  m_originalPixmap = QPixmap(path);
  m_scaleFactor = 1.0;
  m_rotation = 0;
  update();
}

void ImageView::paintEvent(QPaintEvent *event) {
  if (m_originalPixmap.isNull())
    return;

  QPixmap pixmap;
  if (m_fitToWindow) {
    pixmap = m_originalPixmap.scaled(size(), Qt::KeepAspectRatio,
                                     Qt::SmoothTransformation);

  }

  else {
    QSize scaledSize = m_originalPixmap.size() * m_scaleFactor;
    pixmap = m_originalPixmap.scaled(scaledSize, Qt::KeepAspectRatio,
                                     Qt::SmoothTransformation);
  }

  if (m_rotation != 0) {
    QTransform transform;
    transform.rotate(m_rotation);
    pixmap = pixmap.transformed(transform, Qt::SmoothTransformation);
  }

  QPainter painter(this);
  int x = (width() - pixmap.width()) / 2;
  int y = (height() - pixmap.height()) / 2;
  painter.drawPixmap(x, y, pixmap);
}

void ImageView::setFitToWindow(bool fit) {
  m_fitToWindow = fit;
  update();
}

QString ImageView::currentPath() const { return m_currentPath; }

double ImageView::scaleFactor() const { return m_scaleFactor; }

void ImageView::wheelEvent(QWheelEvent *event) {
  if (m_fitToWindow)
    return;
  int deltaY = event->angleDelta().y();
  double factor = (deltaY > 0) ? 1.25 : 0.80;
  double newScale = m_scaleFactor * factor;
  if (newScale < 0.1)
    newScale = 0.1;
  if (newScale > 10.0)
    newScale = 10.0;

  m_scaleFactor = newScale;

  update();
  event->accept();
}

void ImageView::dragEnterEvent(QDragEnterEvent *event) {
  if (event->mimeData()->hasUrls()) {
    event->acceptProposedAction();
  } else {
    event->ignore();
  }
}

void ImageView::dropEvent(QDropEvent *event) {
  if (event->mimeData()->hasUrls()) {
    QUrl url = event->mimeData()->urls().first();
    QString filePath = url.toLocalFile();
    if (!filePath.isEmpty()) {
      setImage(filePath);
    }
  }
}

void ImageView::zoomIn() {
  m_scaleFactor *= 1.25;
  if (m_scaleFactor > 10.0)
    m_scaleFactor = 10.0;
  m_fitToWindow = false; // 手动缩放时退出适配模式
  update();
}

void ImageView::zoomOut() {
  m_scaleFactor *= 0.80;
  if (m_scaleFactor < 0.1)
    m_scaleFactor = 0.1;
  m_fitToWindow = false;
  update();
}

void ImageView::rotateLeft() {
  m_rotation = (m_rotation - 90) % 360;
  update();
}

void ImageView::rotateRight() {
  m_rotation = (m_rotation + 90) % 360;
  update();
}

void ImageView::resetZoom() {
  m_scaleFactor = 1.0;
  m_fitToWindow = false;
  update();
}

QSize ImageView::originalSize() const { return m_originalPixmap.size(); }