CONFIG += serialport
INCLUDEPATH += $$PWD/
INCLUDEPATH += $$PWD/
HEADERS  += $$PWD/Ymodem/Ymodem.h \
    $$PWD/Ymodem/YmodemFileReceive.h \
    $$PWD/Ymodem/YmodemFileTransmit.h
SOURCES  += $$PWD/Ymodem/YmodemFileReceive.cpp \
    $$PWD/Ymodem/Ymodem.cpp \
    $$PWD/Ymodem/YmodemFileTransmit.cpp
#include($$PWD/pbms/pbms.pri)
