#ifndef WORDBANK_H
#define WORDBANK_H

#include <QString>
#include <QVector>
#include <QPair>

class WordBank {
public:
    WordBank(const QString &filename = "words.txt");

    void loadWords();
    void saveWords() const;
    void addWord(const QString &english, const QString &chinese);
    QVector<QPair<QString, QString>> getAllWords() const;
    int count() const;

private:
    QString m_filename;
    QVector<QPair<QString, QString>> m_words;
};

#endif