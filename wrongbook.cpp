#include "wrongbook.h"
#include <QFile>
#include <QTextStream>

WrongBook::WrongBook(const QString &filename) : m_filename(filename) { load(); }

void WrongBook::load() {
    m_wrongMap.clear();
    QFile file(m_filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return;
    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;
        int comma = line.indexOf(',');
        if (comma == -1) continue;
        QString eng = line.left(comma).trimmed();
        QString chi = line.mid(comma + 1).trimmed();
        if (!eng.isEmpty() && !chi.isEmpty()) m_wrongMap[eng] = chi;
    }
}

void WrongBook::save() const {
    QFile file(m_filename);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return;
    QTextStream out(&file);
    for (auto it = m_wrongMap.begin(); it != m_wrongMap.end(); ++it)
        out << it.key() << "," << it.value() << "\n";
}

void WrongBook::addWrongWord(const QString &eng, const QString &chi) {
    m_wrongMap[eng.trimmed()] = chi.trimmed();
    save();
}

void WrongBook::removeWord(const QString &eng) {
    m_wrongMap.remove(eng.trimmed());
    save();
}

QVector<QPair<QString, QString>> WrongBook::getAllWrongWords() const {
    QVector<QPair<QString, QString>> res;
    for (auto it = m_wrongMap.begin(); it != m_wrongMap.end(); ++it)
        res.append({it.key(), it.value()});
    return res;
}

int WrongBook::count() const { return m_wrongMap.size(); }