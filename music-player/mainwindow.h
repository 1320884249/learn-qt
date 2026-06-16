// 后面补全
#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "audioplayer.h"
#include <QLabel>
#include <QListWidget>
#include <QMainWindow>
#include <QPushButton>
#include <QSlider>
class MainWindow : public QMainWindow {
  Q_OBJECT
public:
  explicit MainWindow(QWidget *parent = nullptr);

private:
  AudioPlayer *m_player;
  QListWidget *m_playerlist;
  QSlider *m_progressSlider;
  QPushButton *m_playBtn;
  QPushButton *m_stopBtn;
  QPushButton *m_prevBtn;
  QLabel *m_timeLabel;
  QLabel *m_titleLabel;
  QSlider *m_volumeSlider;
  QPushButton *m_nextBtn;

  bool m_seeking;
private slots:
  void openFile();
  void onPlayPause();
  void onStop();
  void onPrev();
  void onNext();
  void onVolumeChange(int col);
  void onPlaylistDoubleClick(QListWidgetItem *item);
  void onPositionChanged(qint64 ms);
  void onDurationChanged(qint64 ms);
  void onStateChanged(const QString &state);
};
#endif