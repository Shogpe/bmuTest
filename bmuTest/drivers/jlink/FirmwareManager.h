#ifndef FIRMWARE_MANAGER_H
#define FIRMWARE_MANAGER_H
#include <QByteArray>
#include "JLink_Driver.h"
#include "singleton.h"
class FirmwareManager {
    SINGLETON(FirmwareManager)
   private:
    //
    JLink_Driver *jlink;

   public:
//    FirmwareManager();
//    ~FirmwareManager();
    void SignAndFlash(QString device);
    int SignAndFlash(QString device, QByteArray data);
    bool ReadUUID(QString device, QByteArray &cpuid);
    bool ReadUUID(QString device, QByteArray &cpuid, QString sn);
    bool ReadAndFlash(QString device, QString fileName, QByteArray &cpuid);
    bool ReadAndFlash(QString device, QString fileName, QByteArray &cpuid, QString sn);
    QByteArray GetFirmwareFromFile();
    QByteArray GetFirmwareFromDb();
};

#endif  // FIRMWARE_MANAGER_H
