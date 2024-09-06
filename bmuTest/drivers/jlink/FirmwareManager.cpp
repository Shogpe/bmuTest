#include "FirmwareManager.h"
//#include <QtSql>
#include "md5_encrypt.h"
#include "myhelper.h"
#include "version.h"
#include <QObject>
#include <QCoreApplication>

#ifdef Q_OS_IOS
//#include <QtPlugin>
//Q_IMPORT_PLUGIN(SqliteCipherDriverPlugin)
#endif


#define IN_THREAD   1

#if IN_THREAD
#include <QThread>
#include <QApplication>
#include <QtConcurrent/QtConcurrent>
#endif


FirmwareManager::FirmwareManager(){
    jlink = new JLink_Driver();
    qDebug()<<"FirmwareManager()";
}

FirmwareManager::~FirmwareManager() {
    if (jlink != nullptr) delete jlink;
    qDebug()<<"~FirmwareManager()";
}

int FirmwareManager::SignAndFlash(QString device, QByteArray data) {
    uint32_t ids[3] = {0};
    if (!jlink->Init(device, ids)) return -1;
    //    uint8_t encryptd[16] = {0};
    //    encrypt((const char*)ids, sizeof(ids), encryptd);
    //    if (data.size() <= 0x8000) {
    //        data.resize(0x8000);
    //    }
    //    data.replace(0x7ff0, sizeof(encryptd), (const char*)encryptd, sizeof(encryptd));
    jlink->flashFirmware(0x8000000, data);
    return data.size();
}

void FirmwareManager::SignAndFlash(QString device) {
    uint32_t ids[3] = {0};
    if (!jlink->Init(device, ids)) return;
    QByteArray ba = GetFirmwareFromFile();
    if (ba.size() <= 0x8000) {
        //myHelper::ShowMessageBoxError(QObject::tr("固件大小错误，取消烧录！"));
        jlink->errorInfor = QObject::tr("固件大小错误，取消烧录！");
        return;
    }
    uint8_t encryptd[16] = {0};
    encrypt((const char *)ids, sizeof(ids), encryptd);
    ba.replace(0x7ff0, sizeof(encryptd), (const char *)encryptd, sizeof(encryptd));
    jlink->flashFirmware(0x8000000, ba);
}


bool FirmwareManager::ReadUUID(QString device, QByteArray &cpuid) {
#if IN_THREAD
    cpuid.clear();
    uint32_t ids[3] = {0};
    future = QtConcurrent::run([this,device,&ids, &cpuid](){
        if (!jlink->Init(device, ids)) {
            qDebug()<<"失败1111111";
            return false;
        }
        cpuid.append((const char *)ids, sizeof(ids));
        jlink->probe_Disconnect();
        return true;
    });

    return waitJLinkProcess();
#else
    cpuid.clear();
    uint32_t ids[3] = {0};
    qDebug()<<"-------------"<<device;
    if (!jlink->Init(device, ids)) {
        return false;
    }
    cpuid.append((const char *)ids, sizeof(ids));
    jlink->probe_Disconnect();
    return false;
#endif
}
bool FirmwareManager::ReadUUID(QString device, QByteArray &cpuid, QString sn) {
#if IN_THREAD
    cpuid.clear();
    uint32_t ids[3] = {0};
    future = QtConcurrent::run([this,device,&ids, &cpuid, sn](){
        if (!jlink->Init(device, ids, sn.toUInt())) {
            return false;
        }
        cpuid.append((const char *)ids, sizeof(ids));
        jlink->probe_Disconnect();
        return true;
    });

    return waitJLinkProcess();
#else
    cpuid.clear();
    uint32_t ids[3] = {0};
    qDebug()<<"-------------"<< device  << sn;
    if (!jlink->Init(device, ids, sn.toUInt())) {
        return false;
    }
    cpuid.append((const char *)ids, sizeof(ids));
    jlink->probe_Disconnect();
    return false;
#endif
}

bool FirmwareManager::ReadAndFlash(QString device, QString fileName, QByteArray &cpuid) {
#if IN_THREAD
    cpuid.clear();
    uint32_t ids[3] = {0};
    future = QtConcurrent::run([this,device,&ids, &cpuid, fileName](){
        if (!jlink->Init(device, ids)) {
            return false;
        }

        cpuid.append((const char *)ids, sizeof(ids));
        if (!fileName.isEmpty()) {
            QFile file(fileName);
            if (file.open(QFile::ReadOnly)) {
                QByteArray data = file.readAll();
                file.close();
                jlink->target_Reset();
                jlink->target_Erase();
                jlink->flashFirmware(0x8000000, data);

                data.clear();
                jlink->probe_Disconnect();
                return true;
            }
        }

        jlink->probe_Disconnect();
        return true;
    });

    return waitJLinkProcess();
#else
    cpuid.clear();
    uint32_t ids[3] = {0};
    if (!jlink->Init(device, ids)) {
        //        myHelper::ShowMessageBoxError("");
        return false;
    }

    cpuid.append((const char *)ids, sizeof(ids));
    if (!fileName.isEmpty()) {
        QFile file(fileName);
        if (file.open(QFile::ReadOnly)) {
            QByteArray data = file.readAll();
            file.close();
            jlink->target_Reset();
            jlink->target_Erase();
            jlink->flashFirmware(0x8000000, data);

            data.clear();
            jlink->probe_Disconnect();
            return true;
        }
    }

    jlink->probe_Disconnect();
    return false;
#endif
}

bool FirmwareManager::ReadAndFlash(QString device, QString fileName, QByteArray &cpuid, QString sn) {
#if IN_THREAD
    cpuid.clear();
    uint32_t ids[3] = {0};
    future = QtConcurrent::run([this,device,&ids, &cpuid, fileName, sn](){
        if (!jlink->Init(device, ids, sn.toUInt())) {
            return false;
        }

        cpuid.append((const char *)ids, sizeof(ids));
        qDebug()<< "-----------------";
        if (!fileName.isEmpty()) {
            QFile file(fileName);
            if (file.open(QFile::ReadOnly)) {
                QByteArray data = file.readAll();
                QByteArray dataRead(data.size(),'0');

                file.close();
                jlink->target_Reset();

                jlink->target_Erase();

                jlink->target_Reset();

                jlink->flashFirmware(0x8000000, data);

                jlink->target_ReadMemory_8(0x8000000, data.size(), dataRead.data(), 0);
                qDebug()<< "read back data size: "<< dataRead.size();

                for(int idx = 0; idx < data.size(); idx++){
                    if(data.at(idx)!=dataRead.at(idx)){
                        qDebug()<<"flash data diffrent in idx" << idx << ": "<< data.at(idx) << "-" << dataRead.at(idx);
                        jlink->target_Erase();
                        jlink->probe_Disconnect();
                        data.clear();
                        dataRead.clear();
                        return false;
                    }
                }

                data.clear();
                dataRead.clear();

                if(device.startsWith("STM32G03")){
                    uint32_t pr=0;
                    char buf[20];
                    jlink->target_ReadMemory_32(0x40022000,1,&pr,(uint8_t*)buf);
                    qDebug()<< "read FLASH_ACR of STM32G03 "<<"status:"<<buf<<"value:0x"<<QString::number(pr,16);
                    pr &=~(1<<16);
                    jlink->target_WriteMemory_32(0x40022000,pr);
                    qDebug()<< "write FLASH_ACR of STM32G03 "<<"value:0x"<<QString::number(pr,16);
                    pr=0;
                    jlink->target_ReadMemory_32(0x40022000,1,&pr,(uint8_t*)buf);
                    qDebug()<< "read FLASH_ACR of STM32G03 "<<"status:"<<buf<<"value:0x"<<QString::number(pr,16);
                }

                jlink->target_ResetAndRun();
                jlink->probe_Disconnect();
                return true;
            }
        }
        jlink->target_Reset();
        jlink->probe_Disconnect();
        return true;
    });

    return waitJLinkProcess();
#else
    cpuid.clear();
    uint32_t ids[3] = {0};

    if (!jlink->Init(device, ids, sn.toUInt())) {
        return false;
    }

    cpuid.append((const char *)ids, sizeof(ids));
    qDebug()<< "-----------------";
    if (!fileName.isEmpty()) {
        QFile file(fileName);
        if (file.open(QFile::ReadOnly)) {
            QByteArray data = file.readAll();
            QByteArray dataRead(data.size(),'0');

            file.close();
            jlink->target_Reset();

            jlink->target_Erase();

            jlink->target_Reset();

            jlink->flashFirmware(0x8000000, data);

            jlink->target_ReadMemory_8(0x8000000, data.size(), dataRead.data(), 0);
            qDebug()<< "read back data size: "<< dataRead.size();

            for(int idx = 0; idx < data.size(); idx++){
                if(data.at(idx)!=dataRead.at(idx)){
                    qDebug()<<"flash data diffrent in idx" << idx << ": "<< data.at(idx) << "-" << dataRead.at(idx);
                    jlink->target_Erase();
                    jlink->probe_Disconnect();
                    data.clear();
                    dataRead.clear();
                    return false;
                }
            }

            data.clear();
            dataRead.clear();

            if(device.startsWith("STM32G03")){
                uint32_t pr=0;
                char buf[20];
                jlink->target_ReadMemory_32(0x40022000,1,&pr,(uint8_t*)buf);
                qDebug()<< "read FLASH_ACR of STM32G03 "<<"status:"<<buf<<"value:0x"<<QString::number(pr,16);
                pr &=~(1<<16);
                jlink->target_WriteMemory_32(0x40022000,pr);
                qDebug()<< "write FLASH_ACR of STM32G03 "<<"value:0x"<<QString::number(pr,16);
                pr=0;
                jlink->target_ReadMemory_32(0x40022000,1,&pr,(uint8_t*)buf);
                qDebug()<< "read FLASH_ACR of STM32G03 "<<"status:"<<buf<<"value:0x"<<QString::number(pr,16);
            }

            jlink->target_ResetAndRun();
            jlink->probe_Disconnect();           
            return true;
        }
    }
    jlink->target_Reset();
    jlink->probe_Disconnect();

    return false;
#endif
}

QByteArray FirmwareManager::GetFirmwareFromFile() {
    QByteArray data;
    // 烧写
    QString fileName = QFileDialog::getOpenFileName(nullptr, QObject::tr("Read "), "", "(*.bin)");
    if (fileName.isEmpty()) {
        return data;
    }
    QFile file(fileName);
    if (!file.open(QFile::ReadOnly)) {
        qDebug() << "Error: Cannot read file: " << qPrintable(file.errorString());
        return data;
    }
    data = file.readAll();
    file.close();
    return data;
}
QByteArray FirmwareManager::GetFirmwareFromDb() {
    QByteArray file;
#if 0
    qDebug() << QSqlDatabase::drivers();

    Q_ASSERT(QSqlDatabase::isDriverAvailable("QSQLITE"));       // from Qt
    Q_ASSERT(QSqlDatabase::isDriverAvailable("SQLITECIPHER"));  // from our plugin

    QString DB_FILE_PATH = "data.dat";
    qDebug() << "DB File Path is:" << DB_FILE_PATH;

    QSqlDatabase dbconn = QSqlDatabase::addDatabase("SQLITECIPHER");
    dbconn.setDatabaseName(DB_FILE_PATH);  // localDB.db is already existing before running the application
    dbconn.setPassword("ligy");
    dbconn.setConnectOptions("QSQLITE_USE_CIPHER=sqlcipher;");

    bool open = dbconn.open();
    qDebug() << "open: " << open;
    qDebug() << "isOpen(): " << dbconn.isOpen() << dbconn.isOpenError();
    qDebug() << "last Error: " << dbconn.lastError();

    if (!dbconn.isOpen()) {
        qDebug() << "Connection failed: " << dbconn.lastError().driverText();
        return "";
    }
    //    QFile file("cmu.bin");
    //    if (!file.open(QFile::ReadOnly)) {
    //        qDebug() << "Error: Cannot write file: " << qPrintable(file.errorString());
    //        dbconn.close();
    //        return "";
    //    }
    //    QByteArray data = file.readAll();
    QSqlQuery query;

    if (!query.exec("SELECT id, name, file FROM firmware ORDER BY -id limit 1")) {
        qDebug() << "SELECT failed" << query.lastError();
        dbconn.close();
        return "";
    }
    QByteArray file;
    while (query.next()) {
        qDebug() << query.value(0).toInt() << ": " << query.value(1).toString();
        file = query.value(2).toByteArray();
    }
    dbconn.close();
#endif
    return file;
}


bool FirmwareManager::isJLinkOnRunning()
{
    if(future.isRunning())
    {
        qDebug()<<"jlink is running";
        return true;
    }
    else
    {
        return false;
    }
}

bool FirmwareManager::waitJLinkProcess()
{
    tms.start();
    while(1)
    {
        int timeout = tms.elapsed();
        myHelper::Sleep(100);
        if(future.isFinished()&&future.result() == true){
            return future.result();
        }
        if(timeout > JLINK_TIME_OUT_MS ||((future.isFinished()&&future.result() == false)))
        {
            if (myHelper::ShowMessageBoxQuesion(QObject::tr("Jlink 响应超时或操作失败，请断开JLink连线，等待几秒后重新连接，并重新启动。\n"
                                                        "[详细信息：")+ jlink->errorInfor +
                                                QObject::tr("]\n点击确定彻底关闭bmutest")) == QDialog::Accepted) {
                QString c = "taskkill /im " + QString("bmuTest.exe") + " /f";
                int pInt = QProcess::execute(c);

                return false;
            }
        }
    }
}

