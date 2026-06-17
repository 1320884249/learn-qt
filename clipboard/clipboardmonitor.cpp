#include "clipboardmonitor.h"
#include <QApplication>
#include <qclipboard.h>
ClipboardMonitor::ClipboardMonitor(QObject *parent)
    : QObject(parent), m_settings("Qiao_nan", "ClipboardManager") {
  m_clipboard = QApplication::clipboard();
  m_history = m_settings.value("history").toStringList();

  connect(m_clipboard, &QClipboard::dataChanged, this,
          &ClipboardMonitor::onClipboardChanged);
}

QStringList ClipboardMonitor::history() const { return m_history; }

void ClipboardMonitor::remove(int index) {
  if (index >= 0 && index < m_history.size()) {
    m_history.removeAt(index);
    m_settings.setValue("history", m_history);
    emit historyChanged();
  }
}

void ClipboardMonitor::clearHistory() {
  m_history.clear();
  m_settings.setValue("history", m_history);
  emit historyChanged();
}

void ClipboardMonitor::copyToClipboard(int index) {
  if (index >= 0 && index < m_history.size()) {
    m_isSelfUpdate = true;
    m_clipboard->setText(m_history[index]);
  }
}

void ClipboardMonitor::onClipboardChanged() {
  if (m_isSelfUpdate) {
    m_isSelfUpdate = false;
    return;
  }

  QString text = m_clipboard->text();
  if (text.isEmpty())
    return;

  if (!m_history.isEmpty() && m_history.first() == text)
    return;

  m_history.prepend(text);
  m_settings.setValue("history", m_history);
  emit newItemAdded(text);
  emit historyChanged();
}