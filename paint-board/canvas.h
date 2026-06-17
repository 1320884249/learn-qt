#ifndef CAVAS_H
#define CAVAS_H
#include <QImage>
#include <QWidget>

class Canvas : public QWidget {
  Q_OBJECT
public:
  explicit Canvas(QWidget *parent = nullptr);
  void setPenColor(QColor color);
  void setPenWidth(int width);
  void setEraser(bool erase);
  void clear();

  QColor penColor() const { return m_penColor; }

private:
  QImage m_image;
  QPoint m_lastPoint;
  QColor m_penColor;
  int m_penWidth;
  bool m_drawing;
  bool m_eraser;
  void paintEvent(QPaintEvent *event) override;
  void mousePressEvent(QMouseEvent *event) override;
  void mouseMoveEvent(QMouseEvent *event) override;
  void mouseReleaseEvent(QMouseEvent *event) override;
  void resizeEvent(QResizeEvent *event) override;
};
#endif