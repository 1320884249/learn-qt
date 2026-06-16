#ifndef AUDIO_PLAYER_H
#define AUDIO_PLAYER_H
#include <QAudioOutput>
#include <QMediaPlayer>
#include <QObject>

class AudioPlayer : public QObject {
  Q_OBJECT
private:
  QMediaPlayer *m_player;
  QAudioOutput *m_audioOutput;

public:
  explicit AudioPlayer(QObject *parent = nullptr);

public slots:
  void play();
  void pause();
  void setSource(const QString &path);
  void seek(qint64 ms);
  void setVolume(float vol);

signals:
  void positionChanged(qint64 ms);
  void durationChanged(qint64 ms);
  void stateChanged(const QString &state); // playing //paused
};
#endif