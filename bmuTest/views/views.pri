#include($$PWD/BmsRealtimeView/BmsRealtimeView.pri)
#include($$PWD/UpdateDialog/UpdateDialog.pri)
#include($$PWD/frmbalancebox/frmbalancebox.pri)
include($$PWD/logindialog/logindialog.pri)
include($$PWD/SaveLog/savelog.pri)
INCLUDEPATH += $$PWD
FORMS += $$PWD/bomaDialog.ui \
    $$PWD/ioDialog.ui \
    $$PWD/frmsettings.ui \
    $$PWD/bmuTest.ui

HEADERS += \
    $$PWD/bmuTest.h \
    $$PWD/bmuTestWorker.h \
    $$PWD/bomaDialog.h \
    $$PWD/ctrlpowersource.h \
    $$PWD/ioDialog.h \
    $$PWD/frmsettings.h \
    $$PWD/can_protocol.h \
    $$PWD/DeviceOperateAPI.h\
    $$PWD/simulator.h
SOURCES += \
    $$PWD/bmuTest.cpp \
    $$PWD/bmuTestWorker.cpp \
    $$PWD/bmuTestWorker_CanComm.cpp \
    $$PWD/bmuTestWorker_PreProcess.cpp \
    $$PWD/bomaDialog.cpp \
    $$PWD/can_protocol.cpp \
    $$PWD/ctrlpowersource.cpp \
    $$PWD/ioDialog.cpp \
    $$PWD/frmsettings.cpp \
    $$PWD/simulator.cpp


