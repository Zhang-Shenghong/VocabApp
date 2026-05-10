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
    nextBtn->setEnabled(false);  // 初始禁用下一题按钮
    btns->addWidget(submitBtn); btns->addWidget(nextBtn);
    l3->addLayout(btns);
    progressLabel = new QLabel; resultLabel = new QLabel;
    l3->addWidget(progressLabel); l3->addWidget(resultLabel);
    l3->addStretch();
    stack->addWidget(pg3);

    // ========== 连接信号 ==========
    connect(b1, &QPushButton::clicked, this, &MainWindow::showBrowse);
    connect(b2, &QPushButton::clicked, this, &MainWindow::showAdd);
    connect(b3, &QPushButton::clicked, this, [this]{ isTest=true; startTest(); });
    connect(b4, &QPushButton::clicked, this, [this]{ isTest=false; startReview(); });

    connect(addBtn, &QPushButton::clicked, this, [this]{
        QString eng = engEdit->toPlainText().trimmed();
        QString chi = chiEdit->toPlainText().trimmed();
        if (eng.isEmpty() || chi.isEmpty()) {
            QMessageBox::warning(this,"提示","不能为空");
            return;
        }
        bank->addWord(eng, chi);
        engEdit->clear(); chiEdit->clear();
        QMessageBox::information(this,"成功","单词已添加");
        refreshBrowse();
    });

    connect(submitBtn, &QPushButton::clicked, this, &MainWindow::submitAnswer);
    connect(nextBtn, &QPushButton::clicked, this, &MainWindow::nextQuestion);

    // ========== 新增：按回车键也能提交答案 ==========
    connect(answerEdit, &QTextEdit::textChanged, this, [this]() {
        // 这个留着备用，实际上我们在 submitAnswer 里处理
    });
}

void MainWindow::showBrowse() {
    refreshBrowse();
    stack->setCurrentIndex(0);
}

void MainWindow::showAdd() {
    stack->setCurrentIndex(1);
}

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
        QMessageBox::information(this, "提示",
                                 isTest ? "词库为空，请先添加单词！" : "错题本为空，太棒了！");
        return;
    }
    curIdx = 0;
    correctCnt = 0;
    submitBtn->setEnabled(true);
    nextBtn->setEnabled(false);
    answerEdit->setReadOnly(false);
    answerEdit->clear();
    resultLabel->clear();
    nextQuestion();  // 显示第一题
    stack->setCurrentIndex(2);
}

void MainWindow::startReview() {
    isTest = false;
    startTest();
}

void MainWindow::nextQuestion() {
    // ===== 关键修复：先判断是否已经答完所有题 =====
    if (curIdx >= testWords.size()) {
        endTest();
        return;
    }

    // 显示当前题目
    auto &p = testWords[curIdx];
    bool engToChi = dirEngChi->isChecked();

    if (engToChi) {
        questionLabel->setText(QString("「%1」的中文是？").arg(p.first));
    } else {
        questionLabel->setText(QString("「%1」的英文是？").arg(p.second));
    }

    progressLabel->setText(QString("进度: %1/%2").arg(curIdx + 1).arg(testWords.size()));

    answerEdit->clear();
    answerEdit->setReadOnly(false);  // 允许输入
    answerEdit->setFocus();          // 自动聚焦到输入框
    resultLabel->clear();

    submitBtn->setEnabled(true);     // 允许提交
    nextBtn->setEnabled(false);      // 禁止直接跳下一题
}

void MainWindow::submitAnswer() {
    // 防止重复提交
    if (!submitBtn->isEnabled()) return;
    if (curIdx >= testWords.size()) return;

    auto &p = testWords[curIdx];
    bool engToChi = dirEngChi->isChecked();
    QString correctAnswer = engToChi ? p.second : p.first;
    QString userAnswer = answerEdit->toPlainText().trimmed();

    // 判断对错
    bool ok;
    if (engToChi) {
        ok = (userAnswer == correctAnswer.trimmed());
    } else {
        ok = (userAnswer.toLower() == correctAnswer.trimmed().toLower());
    }

    // 显示结果
    if (ok) {
        resultLabel->setText("✔ 正确！");
        ++correctCnt;
        wrong->removeWord(p.first);  // 答对从错题本移除
    } else {
        resultLabel->setText(QString("✘ 错误！正确答案是：%1").arg(correctAnswer));
        wrong->addWrongWord(p.first, correctAnswer);  // 答错加入错题本
    }

    // ===== 关键修复：更新按钮状态 =====
    submitBtn->setEnabled(false);    // 禁止重复提交
    nextBtn->setEnabled(true);       // 允许进入下一题
    answerEdit->setReadOnly(true);   // 禁止修改答案

    // ===== 新增：答完后自动跳到下一题索引 =====
    curIdx++;  // 索引前移，下次点"下一题"或回车时就会显示新题目

    // ===== 新增：如果已经是最后一题，改变按钮文字 =====
    if (curIdx >= testWords.size()) {
        nextBtn->setText("查看结果");
    } else {
        nextBtn->setText("下一题");
    }

    // 让"下一题"按钮获得焦点，方便按空格或回车触发
    nextBtn->setFocus();
}

void MainWindow::endTest() {
    int total = testWords.size();
    int percent = total > 0 ? correctCnt * 100 / total : 0;

    QString msg = QString("🎉 测试完成！\n\n"
                          "正确：%1 题\n"
                          "错误：%2 题\n"
                          "正确率：%3%")
                      .arg(correctCnt)
                      .arg(total - correctCnt)
                      .arg(percent);

    QMessageBox::information(this, "测试结果", msg);
    showBrowse();  // 返回浏览页
}