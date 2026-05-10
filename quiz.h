#ifndef QUIZ_H
#define QUIZ_H

#include <QObject>
#include <QVector>
#include <QPair>
#include <QString>
#include "wordbank.h"
#include "wrongbook.h"

class Quiz : public QObject {
    Q_OBJECT
public:
    Quiz(WordBank *bank, WrongBook *wrongBook, QObject *parent = nullptr);
    QVector<QPair<QString, QString>> getTestWords(bool fromWrong = false);
    bool checkAnswer(const QString &eng, const QString &correct,
                     const QString &user, bool engToChi);
    void markCorrect(const QString &eng);
    int bankCount() const;
    int wrongCount() const;
private:
    WordBank *m_bank;
    WrongBook *m_wrongBook;
};

#endif