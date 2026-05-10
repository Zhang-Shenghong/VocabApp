#include "quiz.h"
#include <algorithm>
#include <random>
#include <chrono>

Quiz::Quiz(WordBank *bank, WrongBook *wrongBook, QObject *parent)
    : QObject(parent), m_bank(bank), m_wrongBook(wrongBook) {}

QVector<QPair<QString, QString>> Quiz::getTestWords(bool fromWrong) {
    QVector<QPair<QString, QString>> words;
    words = fromWrong ? m_wrongBook->getAllWrongWords() : m_bank->getAllWords();
    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
    std::shuffle(words.begin(), words.end(), std::default_random_engine(seed));
    return words;
}

bool Quiz::checkAnswer(const QString &eng, const QString &correct,
                       const QString &user, bool engToChi) {
    QString u = user.trimmed();
    QString c = correct.trimmed();
    bool match = engToChi ? (u == c) : (u.toLower() == c.toLower());
    if (match) m_wrongBook->removeWord(eng);
    else m_wrongBook->addWrongWord(eng, correct);
    return match;
}

void Quiz::markCorrect(const QString &eng) { m_wrongBook->removeWord(eng); }
int Quiz::bankCount() const { return m_bank->count(); }
int Quiz::wrongCount() const { return m_wrongBook->count(); }