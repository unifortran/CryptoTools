QT += widgets

CONFIG += c++17
CONFIG -= app_bundle

TEMPLATE = app
TARGET = sm3_gui

SOURCES += \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    mainwindow.h

GMSSL_DIR = $$PWD/../third_party/GmSSL-3.2.0-win64
INCLUDEPATH += $$GMSSL_DIR/include
LIBS += $$GMSSL_DIR/lib/gmssl_shared.lib

DESTDIR = $$PWD
