QT       += core gui widgets sql

CONFIG   += c++11 utf8_source

TARGET    = HospitalSystem
TEMPLATE  = app

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    database.cpp \
    basepage.cpp \
    loginwidget.cpp \
    welcomewidget.cpp \
    patientwidget.cpp \
    patienteditdialog.cpp \
    doctorwidget.cpp \
    departmentwidget.cpp \
    historywidget.cpp

HEADERS += \
    appinfo.h \
    session.h \
    mainwindow.h \
    database.h \
    basepage.h \
    loginwidget.h \
    welcomewidget.h \
    patientwidget.h \
    patienteditdialog.h \
    doctorwidget.h \
    departmentwidget.h \
    historywidget.h
