#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QLabel>
#include <QTextEdit>
#include <QPushButton>
#include <QRadioButton>
#include "wordbank.h"
#include "wrongbook.h"
#include "quiz.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
private slots:
    void showBrowse();
    void showAdd();
    void startTest();
    void startReview();
    void submitAnswer();
    void nextQuestion();
private:
    void setupUI();
    void refreshBrowse();
    void endTest();

    WordBank *bank;
    WrongBook *wrong;
    Quiz *quiz;

    QStackedWidget *stack;
    QLabel *browseLabel, *questionLabel, *progressLabel, *resultLabel;
    QTextEdit *engEdit, *chiEdit, *answerEdit;
    QRadioButton *dirEngChi, *dirChiEng;
    QPushButton *submitBtn, *nextBtn;

    QVector<QPair<QString, QString>> testWords;
    int curIdx = 0, correctCnt = 0;
    bool isTest = true;
};

#endif