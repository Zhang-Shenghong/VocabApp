#ifndef WRONGBOOK_H
#define WRONGBOOK_H

#include <QString>
#include <QMap>
#include <QVector>
#include <QPair>

class WrongBook {
public:
    WrongBook(const QString &filename = "wrong_words.txt");
    void load();
    void save() const;
    void addWrongWord(const QString &english, const QString &chinese);
    void removeWord(const QString &english);
    QVector<QPair<QString, QString>> getAllWrongWords() const;
    int count() const;
private:
    QString m_filename;
    QMap<QString, QString> m_wrongMap;
};

#endif