#include "wordbank.h"
#include <QFile>
#include <QTextStream>

WordBank::WordBank(const QString &filename)
    : m_filename(filename) {
    loadWords();
}

void WordBank::loadWords() {
    m_words.clear();
    QFile file(m_filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        m_words = {
            {"apple", "苹果"}, {"book", "书"}, {"cat", "猫"},
            {"dog", "狗"}, {"hello", "你好"}, {"world", "世界"},
            {"computer", "计算机"}, {"language", "语言"}
        };
        saveWords();
        return;
    }
    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;
        int comma = line.indexOf(',');
        if (comma == -1) continue;
        QString eng = line.left(comma).trimmed();
        QString chi = line.mid(comma + 1).trimmed();
        if (!eng.isEmpty() && !chi.isEmpty())
            m_words.append({eng, chi});
    }
}

void WordBank::saveWords() const {
    QFile file(m_filename);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return;
    QTextStream out(&file);
    for (const auto &p : m_words)
        out << p.first << "," << p.second << "\n";
}

void WordBank::addWord(const QString &eng, const QString &chi) {
    m_words.append({eng.trimmed(), chi.trimmed()});
    saveWords();
}

QVector<QPair<QString, QString>> WordBank::getAllWords() const { return m_words; }
int WordBank::count() const { return m_words.size(); }