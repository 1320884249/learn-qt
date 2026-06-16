#ifndef IMAGE_VIEW_H
#define IMAGE_VIEW_H
#include <QEvent>
#include <QMimeData>
#include <QPainter>
#include <QPixmap>
#include <QWidget>

class ImageView : public QWidget {
public:
  ImageView(QWidget *parent = nullptr);

  void setImage(const QString &path);
  void setFitToWindow(bool fit);
  QString currentPath() const;
  double scaleFactor() const;

  void zoomIn();
  void zoomOut();
  void rotateLeft();
  void rotateRight();

  void resetZoom();

  QSize originalSize() const;

protected:
  void paintEvent(QPaintEvent *event) override;
  void wheelEvent(QWheelEvent *event) override;
  void dragEnterEvent(QDragEnterEvent *event) override;
  void dropEvent(QDropEvent *event) override;

private:
  QPixmap m_originalPixmap;
  double m_scaleFactor;
  bool m_fitToWindow;
  QString m_currentPath;
  int m_rotation;
};

#endif
