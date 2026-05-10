#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QFormLayout>
#include <QScrollArea>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    bank = new WordBank("words.txt");
    wrong = new WrongBook("wrong_words.txt");
    quiz = new Quiz(bank, wrong, this);
    setupUI();
    showBrowse();
}

void MainWindow::setupUI() {
    setWindowTitle("📚 背单词助手");
    resize(600, 480);

    QWidget *cw = new QWidget; setCentralWidget(cw);
    QVBoxLayout *ml = new QVBoxLayout(cw);

    // 顶部按钮
    QHBoxLayout *nav = new QHBoxLayout;
    QPushButton *b1 = new QPushButton("浏览单词");
    QPushButton *b2 = new QPushButton("添加单词");
    QPushButton *b3 = new QPushButton("开始测试");
    QPushButton *b4 = new QPushButton("复习错题");
    nav->addWidget(b1); nav->addWidget(b2); nav->addWidget(b3); nav->addWidget(b4);
    ml->addLayout(nav);

    stack = new QStackedWidget;
    ml->addWidget(stack);

    // 页面1：浏览
    QWidget *pg1 = new QWidget;
    QVBoxLayout *l1 = new QVBoxLayout(pg1);
    browseLabel = new QLabel; browseLabel->setAlignment(Qt::AlignTop);
    browseLabel->setWordWrap(true);
    QScrollArea *sa = new QScrollArea; sa->setWidget(browseLabel); sa->setWidgetResizable(true);
    l1->addWidget(sa);
    stack->addWidget(pg1);

    // 页面2：添加
    QWidget *pg2 = new QWidget;
    QVBoxLayout *l2 = new QVBoxLayout(pg2);
    QGroupBox *gb = new QGroupBox("输入");
    QFormLayout *fl = new QFormLayout;
    engEdit = new QTextEdit; chiEdit = new QTextEdit;
    engEdit->setMaximumHeight(36); chiEdit->setMaximumHeight(36);
    fl->addRow("英文:", engEdit); fl->addRow("中文:", chiEdit);
    gb->setLayout(fl);
    l2->addWidget(gb);
    QPushButton *addBtn = new QPushButton("确认添加");
    l2->addWidget(addBtn);
    l2->addStretch();
    stack->addWidget(pg2);

    // 页面3：测试/复习
    QWidget *pg3 = new QWidget;
    QVBoxLayout *l3 = new QVBoxLayout(pg3);
    QHBoxLayout *dirL = new QHBoxLayout;
    dirEngChi = new QRadioButton("英译中"); dirChiEng = new QRadioButton("中译英");
    dirEngChi->setChecked(true);
    dirL->addWidget(dirEngChi); dirL->addWidget(dirChiEng);
    l3->addLayout(dirL);
    questionLabel = new QLabel("题目"); questionLabel->setAlignment(Qt::AlignCenter);
    questionLabel->setStyleSheet("font-size:20px; font-weight:bold;");
    l3->addWidget(questionLabel);
    answerEdit = new QTextEdit; answerEdit->setMaximumHeight(36);
    l3->addWidget(answerEdit);
    QHBoxLayout *btns = new QHBoxLayout;
    submitBtn = new QPushButton("提交答案"); nextBtn = new QPushButton("下一题");
    nextBtn->setEnabled(false);
    btns->addWidget(submitBtn); btns->addWidget(nextBtn);
    l3->addLayout(btns);
    progressLabel = new QLabel; resultLabel = new QLabel;
    l3->addWidget(progressLabel); l3->addWidget(resultLabel);
    l3->addStretch();
    stack->addWidget(pg3);

    connect(b1, &QPushButton::clicked, this, &MainWindow::showBrowse);
    connect(b2, &QPushButton::clicked, this, &MainWindow::showAdd);
    connect(b3, &QPushButton::clicked, this, [this]{ isTest=true; startTest(); });
    connect(b4, &QPushButton::clicked, this, [this]{ isTest=false; startReview(); });
    connect(addBtn, &QPushButton::clicked, this, [this]{
        QString eng = engEdit->toPlainText().trimmed();
        QString chi = chiEdit->toPlainText().trimmed();
        if (eng.isEmpty() || chi.isEmpty()) { QMessageBox::warning(this,"提示","不能为空"); return; }
        bank->addWord(eng, chi);
        engEdit->clear(); chiEdit->clear();
        QMessageBox::information(this,"成功","单词已添加");
        refreshBrowse();
    });
    connect(submitBtn, &QPushButton::clicked, this, &MainWindow::submitAnswer);
    connect(nextBtn, &QPushButton::clicked, this, &MainWindow::nextQuestion);
}

void MainWindow::showBrowse() { refreshBrowse(); stack->setCurrentIndex(0); }
void MainWindow::showAdd() { stack->setCurrentIndex(1); }

void MainWindow::refreshBrowse() {
    auto words = bank->getAllWords();
    QString t;
    for (int i = 0; i < words.size(); ++i)
        t += QString("%1. %2 —— %3\n").arg(i+1).arg(words[i].first).arg(words[i].second);
    if (words.isEmpty()) t = "词库为空";
    browseLabel->setText(t);
}

void MainWindow::startTest() {
    testWords = quiz->getTestWords(isTest ? false : true);
    if (testWords.isEmpty()) {
        QMessageBox::information(this, "提示", isTest ? "词库为空" : "错题本为空，很棒！");
        return;
    }
    curIdx = 0; correctCnt = 0;
    nextBtn->setEnabled(false); submitBtn->setEnabled(true);
    answerEdit->setReadOnly(false); resultLabel->clear();
    nextQuestion();
    stack->setCurrentIndex(2);
}

void MainWindow::startReview() { isTest = false; startTest(); }

void MainWindow::nextQuestion() {
    if (curIdx >= testWords.size()) { endTest(); return; }
    auto &p = testWords[curIdx];
    questionLabel->setText(dirEngChi->isChecked() ?
                               QString("「%1」的中文是？").arg(p.first) :
                               QString("「%1」的英文是？").arg(p.second));
    progressLabel->setText(QString("进度: %1/%2").arg(curIdx+1).arg(testWords.size()));
    answerEdit->clear(); resultLabel->clear();
    answerEdit->setFocus();
    submitBtn->setEnabled(true); nextBtn->setEnabled(false);
}

void MainWindow::submitAnswer() {
    if (curIdx >= testWords.size()) return;
    auto &p = testWords[curIdx];
    bool engToChi = dirEngChi->isChecked();
    bool ok = quiz->checkAnswer(p.first, engToChi ? p.second : p.first,
                                answerEdit->toPlainText(), engToChi);
    resultLabel->setText(ok ? "✔ 正确！" : QString("✘ 错误，答案是：%1").arg(engToChi ? p.second : p.first));
    if (ok) ++correctCnt;
    submitBtn->setEnabled(false); nextBtn->setEnabled(true);
    answerEdit->setReadOnly(true);
}

void MainWindow::endTest() {
    int t = testWords.size();
    QMessageBox::information(this, "完成",
                             QString("正确率：%1/%2 (%3%)").arg(correctCnt).arg(t).arg(t>0?correctCnt*100/t:0));
    showBrowse();
}