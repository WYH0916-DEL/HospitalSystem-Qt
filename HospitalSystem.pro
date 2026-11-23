QT       += core gui widgets sql

CONFIG   += c++11 utf8_source

TARGET    = HospitalSystem
TEMPLATE  = app

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    basepage.cpp \
    loginwidget.cpp \
    welcomewidget.cpp \
    database.cpp \
    patientwidget.cpp \
    patienteditdialog.cpp \
    doctorwidget.cpp \
    departmentwidget.cpp \
    historywidget.cpp

HEADERS += \
    mainwindow.h \
    basepage.h \
    loginwidget.h \
    welcomewidget.h \
    session.h \
    database.h \
    patientwidget.h \
    patienteditdialog.h \
    doctorwidget.h \
    departmentwidget.h \
    historywidget.h
