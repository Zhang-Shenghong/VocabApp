QT       += core gui widgets
TARGET   = VocabApp
TEMPLATE = app
CONFIG   += c++17
SOURCES  += main.cpp \
            mainwindow.cpp \
            wordbank.cpp \
            wrongbook.cpp \
            quiz.cpp
HEADERS  += mainwindow.h \
            wordbank.h \
            wrongbook.h \
            quiz.h
FORMS    += mainwindow.ui