#ifndef FIRMWARE_MANAGER_H
#define FIRMWARE_MANAGER_H
#include <QByteArray>
#include "JLink_Driver.h"
#include "qelapsedtimer.h"
#include "qfuture.h"
#include "singleton.h"

#define JLINK_TIME_OUT_MS   (12*1000)

class FirmwareManager {
    SINGLETON(FirmwareManager)
   private:
    //
    JLink_Driver *jlink;
    QFuture<bool> future;
    QElapsedTimer  tms;

   public:
//    FirmwareManager();
//    ~FirmwareManager();
    void SignAndFlash(QString device);  //not use
    int SignAndFlash(QString device, QByteArray data);  //not use
    bool ReadUUID(QString device, QByteArray &cpuid);
    bool ReadUUID(QString device, QByteArray &cpuid, QString sn);
    bool ReadAndFlash(QString device, QString fileName, QByteArray &cpuid);
    bool ReadAndFlash(QString device, QString fileName, QByteArray &cpuid, QString sn);
    QByteArray GetFirmwareFromFile();   //not use
    QByteArray GetFirmwareFromDb();   //not use

    bool isJLinkOnRunning();
    bool waitJLinkProcess();



};

#endif  // FIRMWARE_MANAGER_H
