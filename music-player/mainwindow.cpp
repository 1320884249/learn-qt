#include "mainwindow.h"
#include <QFileDialog>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QMenuBar>
#include <QVBoxLayout>
#include <qboxlayout.h>
#include <qnamespace.h>
#include <qpushbutton.h>
#include <qslider.h>
// 后面补全

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), m_seeking(false) {
  m_player = new AudioPlayer(this);

  m_playerlist = new QListWidget(this);
  m_playerlist->setMinimumWidth(200);

  m_titleLabel = new QLabel("未播放", this);
  m_titleLabel->setAlignment(Qt::AlignCenter);

  m_timeLabel = new QLabel("00:00 / 00:00", this);
  m_timeLabel->setAlignment(Qt::AlignCenter);

  m_progressSlider = new QSlider(Qt::Horizontal, this);
  m_progressSlider->setRange(0, 0);

  m_volumeSlider = new QSlider(Qt::Horizontal, this);
  m_volumeSlider->setRange(0, 100);
  m_volumeSlider->setValue(80);

  m_playBtn = new QPushButton("▶", this);
  m_stopBtn = new QPushButton("⏹", this);
  m_prevBtn = new QPushButton("⏮", this);
  m_nextBtn = new QPushButton("⏭", this);

  QWidget *centerWidget = new QWidget(this);
  QHBoxLayout *hLayout = new QHBoxLayout(centerWidget);

  hLayout->addWidget(m_playerlist);

  QVBoxLayout *rightLayout = new QVBoxLayout();
  rightLayout->addWidget(m_titleLabel);
  rightLayout->addWidget(m_progressSlider);
  rightLayout->addWidget(m_timeLabel);

  QHBoxLayout *btnLayout = new QHBoxLayout();
  btnLayout->addStretch();
  btnLayout->addWidget(m_prevBtn);
  btnLayout->addWidget(m_playBtn);
  btnLayout->addWidget(m_stopBtn);
  btnLayout->addWidget(m_nextBtn);
  btnLayout->addStretch();
  rightLayout->addLayout(btnLayout);

  QHBoxLayout *volLayout = new QHBoxLayout();
  volLayout->addWidget(new QLabel("🔊", this));
  volLayout->addWidget(m_volumeSlider);
  rightLayout->addLayout(volLayout);

  rightLayout->addStretch();

  hLayout->addLayout(rightLayout);
  setCentralWidget(centerWidget);

  QMenu *fileMenu = menuBar()->addMenu("文件(&F)");
  fileMenu->addAction("打开(&O)", this, &MainWindow::openFile);
  fileMenu->addSeparator();
  fileMenu->addAction("退出(&Q)", this, &QMainWindow::close);

  setWindowTitle("音乐播放器");
  resize(700, 450);

  connect(m_playBtn, &QPushButton::clicked, this, &MainWindow::onPlayPause);
  connect(m_stopBtn, &QPushButton::clicked, this, &MainWindow::onStop);
  connect(m_prevBtn, &QPushButton::clicked, this, &MainWindow::onPrev);
  connect(m_nextBtn, &QPushButton::clicked, this, &MainWindow::onNext);

  connect(m_volumeSlider, &QSlider::valueChanged, this,
          &MainWindow::onVolumeChange);

  connect(m_playerlist, &QListWidget::itemDoubleClicked, this,
          &MainWindow::onPlaylistDoubleClick);

  connect(m_player, &AudioPlayer::positionChanged, this,
          &MainWindow::onPositionChanged);
  connect(m_player, &AudioPlayer::durationChanged, this,
          &MainWindow::onDurationChanged);
  connect(m_player, &AudioPlayer::stateChanged, this,
          &MainWindow::onStateChanged);

  connect(m_progressSlider, &QSlider::sliderPressed, this,
          [this]() { m_seeking = true; });

  connect(m_progressSlider, &QSlider::sliderMoved, this, [this](int pos) {
    int sec = pos / 1000;
    int min = sec / 60;
    sec = sec % 60;
    m_timeLabel->setText(QString("%1:%2")
                             .arg(min, 2, 10, QChar('0'))
                             .arg(sec, 2, 10, QChar('0')));
  });

  connect(m_progressSlider, &QSlider::sliderReleased, this, [this]() {
    m_seeking = false;
    m_player->seek(m_progressSlider->value());
  });
}

void MainWindow::onPlayPause() {

  if (m_playerlist->count() == 0)
    return;

  if (m_playBtn->text() == "▶") {
    if (m_playerlist->currentRow() < 0) {
      m_playerlist->setCurrentRow(0);
      m_player->setSource(m_playerlist->currentItem()->text());

      QFileInfo info(m_playerlist->currentItem()->text());
      m_titleLabel->setText(info.fileName());
    }
    m_player->play();

  } else {
    m_player->pause();
  }
}

void MainWindow::onStop() {
  m_player->pause();
  m_progressSlider->setValue(0);
  m_timeLabel->setText("00:00 / 00:00");
}

void MainWindow::onVolumeChange(int vol) { m_player->setVolume(vol / 100.0f); }

void MainWindow::onPrev() {
  int row = m_playerlist->currentRow();
  if (row > 0) {
    m_playerlist->setCurrentRow(row - 1);
    m_player->setSource(m_playerlist->currentItem()->text());

    QFileInfo info(m_playerlist->currentItem()->text());
    m_titleLabel->setText(info.fileName());
    m_player->play();
  }
}

void MainWindow::onNext() {
  int row = m_playerlist->currentRow();
  if (row < m_playerlist->count() - 1) {
    m_playerlist->setCurrentRow(row + 1);
    m_player->setSource(m_playerlist->currentItem()->text());

    QFileInfo info(m_playerlist->currentItem()->text());
    m_titleLabel->setText(info.fileName());
    m_player->play();
  }
}

void MainWindow::onPlaylistDoubleClick(QListWidgetItem *item) {
  m_player->setSource(item->text());

  QFileInfo info(item->text());
  m_titleLabel->setText(info.fileName());
  m_player->play();
}

void MainWindow::openFile() {
  QStringList files = QFileDialog::getOpenFileNames(
      this, "打开音频文件", QString(),
      "音频文件 (*.mp3 *.wav *.flac *.ogg *.aac *.m4a);;所有文件 (*)");

  for (const QString &file : files) {
    QListWidgetItem *item = new QListWidgetItem(file, m_playerlist);
    item->setToolTip(file);
  }
}

void MainWindow::onPositionChanged(qint64 ms) {
  if (m_seeking)
    return;
  m_progressSlider->setValue(ms);

  int sec = ms / 1000;
  int min = sec / 60;
  sec = sec % 60;
  QString current =
      QString("%1:%2").arg(min, 2, 10, QChar('0')).arg(sec, 2, 10, QChar('0'));

  int totalMs = m_progressSlider->maximum();
  int tSec = totalMs / 1000;
  int tMin = tSec / 60;
  tSec = tSec % 60;
  QString total = QString("%1:%2")
                      .arg(tMin, 2, 10, QChar('0'))
                      .arg(tSec, 2, 10, QChar('0'));

  m_timeLabel->setText(current + " / " + total);
}

void MainWindow::onStateChanged(const QString &state) {
  if (state == "playing") {
    m_playBtn->setText("⏸");
  } else {
    m_playBtn->setText("▶");
  }
}

void MainWindow::onDurationChanged(qint64 ms) {
  m_progressSlider->setRange(0, ms);
}