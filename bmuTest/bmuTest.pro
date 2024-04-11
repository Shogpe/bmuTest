#-------------------------------------------------
#
# Project created by QtCreator 2018-01-20T23:00:46
#
#-------------------------------------------------

QT       += core gui network
QT       += serialport
#CONFIG +=console
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TEMPLATE = app

CONFIG(release, debug|release){
DESTDIR     = $$PWD/../output
CONFIG += force_debug_info
CONFIG += separate_debug_info
}

win32{
LIBS += -lws2_32
CONFIG += utf8_source
#QMAKE_CXXFLAGS += /utf-8
#QMAKE_CFLAGS += /utf-8
}

# The following define makes your compiler emit warnings if you use
# any feature of Qt which as been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

include($$PWD/3rdParty.pri)
include($$PWD/../models/models.pri)
include($$PWD/../utils/utils.pri)
include($$PWD/protocol/protocol.pri)
include($$PWD/views/views.pri)
include($$PWD/config/config.pri)
include($$PWD/drivers/drivers.pri)

SOURCES += $$PWD/appinit.cpp \
    $$PWD/form/notes.cpp
SOURCES += $$PWD/main.cpp    \
            $$PWD/form/frmmain.cpp \
            $$PWD/form/titlebar.cpp

HEADERS += $$PWD/appinit.h \
    $$PWD/form/notes.h
HEADERS +=  \
            $$PWD/form/frmmain.h \
            $$PWD/form/titlebar.h
HEADERS += $$PWD/version.h

FORMS += \
    $$PWD/form/frmmain.ui \
    $$PWD/form/notes.ui

RESOURCES   += $$PWD/other/app.qrc \
    lang/lang.qrc
RESOURCES   += $$PWD/../theme/qss.qrc
RC_FILE += $$PWD/app.rc
TRANSLATIONS += lang/zh_CN.ts \
               lang/zh_TW.ts
#DEFINES += QT_NO_DEBUG_OUTPUT #禁止qDebug()输出

DISTFILES += \
    lang/zh_CN.ts \
    lang/zh_TW.ts



LIBS += -L$$PWD/lib/simulator/ -lDeviceOperate_X64

INCLUDEPATH += $$PWD/lib/simulator
DEPENDPATH += $$PWD/lib/simulator

PRE_TARGETDEPS += $$PWD/lib/simulator/DeviceOperate_X64.lib

