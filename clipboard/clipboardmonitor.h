#ifndef CLIPBOARD_MONITOR_H
#define CLIPBOARD_MONITOR_H
#include <QClipboard>
#include <QObject>
#include <QSettings>

class ClipboardMonitor : public QObject {
  Q_OBJECT
public:
  explicit ClipboardMonitor(QObject *parent = nullptr);
  QStringList history() const;
  void remove(int index);
  void clearHistory();
  void copyToClipboard(int index);

signals:
  void historyChanged();
  void newItemAdded(const QString &text);

private slots:
  void onClipboardChanged();

private:
  QStringList m_history;
  QClipboard *m_clipboard;
  QSettings m_settings;
  bool m_isSelfUpdate = false;
};
#endif