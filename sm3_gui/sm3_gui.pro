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

# 构建后自动复制运行所需的 DLL 到输出目录
QMAKE_POST_LINK += $$QMAKE_COPY $$quote($$GMSSL_DIR/bin/gmssl.dll) $$quote($$DESTDIR/gmssl.dll)
