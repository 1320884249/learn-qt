#include "audioplayer.h"
#include <qmediaplayer.h>
// 后面补全
AudioPlayer::AudioPlayer(QObject *parent) : QObject(parent) {
  m_player = new QMediaPlayer(this);
  m_audioOutput = new QAudioOutput(this);
  m_player->setAudioOutput(m_audioOutput);

  connect(m_player, &QMediaPlayer::positionChanged, this,
          &AudioPlayer::positionChanged);

  // 2. 播放状态 — 枚举转字符串
  connect(m_player, &QMediaPlayer::playbackStateChanged, this, [this]() {
    QString state;
    switch (m_player->playbackState()) {
    case QMediaPlayer::PlayingState:
      state = "playing";
      break;
    case QMediaPlayer::PausedState:
      state = "paused";
      break;
    default:
      state = "stopped";
      break;
    }
    emit stateChanged(state);
  });

  connect(m_player, &QMediaPlayer::durationChanged, this,
          &AudioPlayer::durationChanged);
}

void AudioPlayer::play() { m_player->play(); }
void AudioPlayer::pause() { m_player->pause(); }
void AudioPlayer::setSource(const QString &path) {
  m_player->setSource(QUrl::fromLocalFile(path));
}
void AudioPlayer::seek(qint64 ms) { m_player->setPosition(ms); }
void AudioPlayer::setVolume(float vol) { m_audioOutput->setVolume(vol); }