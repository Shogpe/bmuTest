#include "JLink_Driver.h"
#include <QDebug>
#include <QFileDialog>
#include "myhelper.h"

JLink_Driver::JLink_Driver() {
    m_Library = new QLibrary("JLinkARM.dll");
    m_Library->load();

    if (m_Library && m_Library->isLoaded()) {
        qDebug() << ("JLink_Driver[{0}] Load function pointers");
        LoadFunctionPointers();
    } else {
        if (m_Library) {
            qDebug() << QString("JLink_Driver[{0}] Driver initialization failed: {%1}").arg(m_Library->errorString());
        } else {
            qDebug() << QString("JLink_Driver[{0}] Driver initialization failed - could not allocate QLibrary");
        }
    }
    qDebug()<<"JLink_Driver()";
}

JLink_Driver::~JLink_Driver() {
    if (m_Library) {
        m_Library->unload();
        delete m_Library;
    }
    qDebug()<<"~JLink_Driver()";
}

int _UnsecureDialog(const char* title, const char* message, uint32_t flags) {
    Q_UNUSED(flags);
    Q_UNUSED(title);
    if (myHelper::ShowMessageBoxQuesion(message) == QDialog::Accepted) {
        return 1;
    }
    return 0;
}
//static void _LogHandler(const char* sLog) { qDebug() << "_LogHandler" << sLog; }
static void _ErrorOutHandler(const char* sError) { myHelper::ShowMessageBoxError(sError, QObject::tr("J-Link 连接错误")); }
bool JLink_Driver::Init(QString device, uint32_t* ids ) {
    if (!m_Library) {
        //myHelper::ShowMessageBoxError(QObject::tr("下载器无法初始化：内存错误！"));
        errorInfor = QObject::tr("下载器无法初始化：内存错误！");
        return false;
    }
    if (!m_Library->isLoaded()) {
        m_Library->load();
        if (!m_Library->isLoaded()) {
            //myHelper::ShowMessageBoxError(QObject::tr("下载器无法初始化:") + m_Library->errorString());
            errorInfor = QObject::tr("下载器无法初始化:") + m_Library->errorString();
            return false;
        }
    }
    disableDialog();
    int sError;


//    sError = probe_ConnectEx(_LogHandler, _ErrorOutHandler);
    sError = probe_Connect();
    if (sError<0) {
        return false;
    }

    target_SetInterfaceSpeed(JLINK_SWD_SPEED);

    probe_SetErrorCallback(_ErrorOutHandler);
    probe_SetWarningCallback(_ErrorOutHandler);
    probe_SetHookUnsecureDialog(_UnsecureDialog);
    if (probe_IsConnected()) {
        qDebug() << probe_GetSerialNumber();
        JLink_Types::ErrorCode rc;
        char buf[1024];
        rc = target_SelectInterface(JLink_Types::TargetInterface::SWD);
        if (rc != JLink_Types::ErrorCode::OK) {
            qDebug() << ErrorCodeToString(rc);
            //myHelper::ShowMessageBoxError(QObject::tr("下载器无法初始化(SWD):") + ErrorCodeToString(rc));
            errorInfor = QObject::tr("下载器无法初始化(SWD):") + ErrorCodeToString(rc);
        }
        rc = probe_ExecuteCommand((const char*)QString("device ").append(device).toLatin1(), buf, sizeof(buf));
        if (rc != JLink_Types::ErrorCode::OK) {
            qDebug() << ErrorCodeToString(rc) << buf;
            //myHelper::ShowMessageBoxError(QObject::tr("下载器无法初始化:") + ErrorCodeToString(rc));
            errorInfor = QObject::tr("下载器无法初始化:") + ErrorCodeToString(rc);
            return false;
        }
        qDebug() << device;

        uint32_t uid_addr = GetUidAddr(device);
        int rc1 = target_ReadMemory_32(uid_addr, 3, ids, (uint8_t*)buf);
        qDebug() << rc1 << " status:" << buf << Qt::hex << ids[0] << ids[1] << ids[2];
        if (rc1 != 3 || uid_addr == 0) {
            //myHelper::ShowMessageBoxError(QObject::tr("无法完成初始化:无法识别MCU"), QObject::tr("下载器"));
            errorInfor = QObject::tr("无法完成初始化:无法识别MCU"), QObject::tr("下载器");
            return false;
        }
    }
    return true;
}

bool JLink_Driver::Init(QString device, uint32_t* ids, uint32_t sn ) {
    if (!m_Library) {
        //myHelper::ShowMessageBoxError(QObject::tr("下载器无法初始化：内存错误！"));
        errorInfor = QObject::tr("下载器无法初始化：内存错误！");
        return false;
    }
    if (!m_Library->isLoaded()) {
        m_Library->load();
        if (!m_Library->isLoaded()) {
            // myHelper::ShowMessageBoxError(QObject::tr("下载器无法初始化:") + m_Library->errorString());
            errorInfor = QObject::tr("下载器无法初始化:") + m_Library->errorString();
            return false;
        }
    }
    disableDialog();
    int sError;
    //---------------------------
    JLink_Types::ErrorCode temp;
    bool snError = false;

    probe_Disconnect();
    for(int cnt = 0;cnt < 2;cnt++){
        temp = probe_SelectBySerialNumber_USB(sn);
        if(int(temp) >= 0 ){
            snError = true;
            break;
        }
    }

    if(snError == false){
        qDebug()<<"选用不可用的序列号"<<sn<<":"<<int(temp);
        // myHelper::ShowMessageBoxError(QObject::tr("下载器选用失败:") + sn + QString::number(int(temp)));
        errorInfor = QObject::tr("下载器选用失败:") + sn + QString::number(int(temp));
        return false;
    }else{
        qDebug()<<"选用正常的序列号"<<sn<<":"<<int(temp);;
    }

    //----------------------
//    sError = probe_ConnectEx(_LogHandler, _ErrorOutHandler);
    qDebug()<<"J-Link 连接...";
    sError = probe_Connect();
    if (sError<0) {
        return false;
    }else{

    }

    target_SetInterfaceSpeed(JLINK_SWD_SPEED);

    if (probe_IsConnected()) {

        JLink_Types::ErrorCode rc;
        char buf[1024];
        rc = target_SelectInterface(JLink_Types::TargetInterface::SWD);

        if (rc != JLink_Types::ErrorCode::OK) {
            qDebug() << ErrorCodeToString(rc);
        }
        rc = probe_ExecuteCommand((const char*)QString("device ").append(device).toLatin1(), buf, sizeof(buf));

        if (rc != JLink_Types::ErrorCode::OK) {
            qDebug() << ErrorCodeToString(rc) << buf;
            return false;
        }
        qDebug() << device;

        uint32_t uid_addr = GetUidAddr(device);
        int rc1 = target_ReadMemory_32(uid_addr, 3, ids, (uint8_t*)buf);
        qDebug() << rc1 << " status:" << buf << Qt::hex << ids[0] << ids[1] << ids[2];
        if (rc1 != 3 || uid_addr == 0) {
            return false;
        }
    }
    return true;
}

uint32_t JLink_Driver::GetUidAddr(QString device) {
    if (device == "AT32F403AVGT7") {
        return AT32F403AVGT7;
    } else if (device.startsWith("STM32F4")) {
        return idAddr[STM32F4];
    } else if (device.startsWith("STM32F1")) {
        return idAddr[STM32F1];
    } else if (device.startsWith("GD32F1")) {
        return idAddr[STM32F1];
    } else if (device.startsWith("GD32F3")) {
        return idAddr[STM32F1];
    }else if (device.startsWith("STM32G0")) {
        return idAddr[STM32G0];
    }else{
        return 0;
    }
}


void JLink_Driver::setIOLevel(bool set){
    if(set){
        target_SelectInterface(JLink_Types::TargetInterface::JTAG);
        io_set_tck();
        io_set_tms();

        QElapsedTimer  ms;
        ms.start();
        double timeCache = ms.elapsed();
        while(ms.elapsed()-timeCache<500);

        target_SelectInterface(JLink_Types::TargetInterface::SWD);

    }else{
        target_SelectInterface(JLink_Types::TargetInterface::JTAG);
        io_reset_tck();
        io_reset_tms();

        QElapsedTimer  ms;
        ms.start();
        double timeCache = ms.elapsed();
        while(ms.elapsed()-timeCache<500);

        target_SelectInterface(JLink_Types::TargetInterface::SWD);
    }


}


void JLink_Driver::test() {
    qDebug() << IsLoaded();
    QString device = "AT32F403AVGT7";
    uint32_t uid_addr = AT32F403AVGT7;

    //    QString device = "STM32F407VG";
    //    uint32_t uid_addr = STM32F407VG;
    if (IsLoaded()) {
        probe_SetErrorCallback(_ErrorOutHandler);
        probe_SetWarningCallback(_ErrorOutHandler);
        //        probe_SetHookUnsecureDialog(cb_dialog);
        qDebug() << QString(probe_Connect());
        qDebug() << int(probe_IsConnected());
        disableDialog();
        if (probe_IsConnected()) {
            qDebug() << probe_GetSerialNumber();
            char buf[1024];
            JLink_Types::ErrorCode rc;
            rc = target_SelectInterface(JLink_Types::TargetInterface::SWD);
            if (rc != JLink_Types::ErrorCode::OK) {
                qDebug() << ErrorCodeToString(rc) << buf;
            }
            rc = probe_ExecuteCommand((const char*)QString("device ").append(device).toLatin1(), buf, sizeof(buf));
            if (rc != JLink_Types::ErrorCode::OK) {
                qDebug() << ErrorCodeToString(rc) << buf;
            }
            uint32_t cpuId = target_Get_CPU_ID();
            qDebug() << Qt::hex << cpuId;
            JLink_Types::DeviceCore core = target_GetDeviceCore();
            qDebug() << DeviceCoreToString(core);
            uint32_t uid[3] = {0};
            int rc1 = target_ReadMemory_32(uid_addr, 3, uid, (uint8_t*)buf);
            qDebug() << rc1 << " status:" << buf << Qt::hex << uid[0] << uid[1] << uid[2];

            // 烧写
            QString fileName = QFileDialog::getOpenFileName(nullptr, QObject::tr("Read "), "", "(*.bin)");
            if (fileName.isEmpty()) {
                return;
            }
            QFile file(fileName);
            if (!file.open(QFile::ReadOnly)) {
                qDebug() << "Error: Cannot write file: " << qPrintable(file.errorString());
                return;
            }
            QByteArray data = file.readAll();
            flashFirmware(0x8000000, data);
        }
    }
    qDebug() << "test finish";
}
/*
 * 关闭自带弹窗提示
 * DisableAutoUpdateFW
 * SetBatchMode = 1
 *
 * # SuppressControlPanel
 * HideDeviceSelection = 1
 * SuppressControlPanel
 * # Hide Flash Windows
 * DisableInfoWinFlashDL
 * DisableInfoWinFlashBPs
 */
void JLink_Driver::disableDialog() {
    if (IsLoaded()) {
        char buf[1024];
        JLink_Types::ErrorCode rc;
        rc = probe_ExecuteCommand("SuppressInfoUpdateFW", buf, sizeof(buf));
        if (rc != JLink_Types::ErrorCode::OK) {
            qDebug() << ErrorCodeToString(rc) << buf;
        }
        rc = probe_ExecuteCommand("DisableAutoUpdateFW", buf, sizeof(buf));
        if (rc != JLink_Types::ErrorCode::OK) {
            qDebug() << ErrorCodeToString(rc) << buf;
        }
        rc = probe_ExecuteCommand("SetBatchMode = 1", buf, sizeof(buf));
        if (rc != JLink_Types::ErrorCode::OK) {
            qDebug() << ErrorCodeToString(rc) << buf;
        }
        rc = probe_ExecuteCommand("HideDeviceSelection = 1", buf, sizeof(buf));
        if (rc != JLink_Types::ErrorCode::OK) {
            qDebug() << ErrorCodeToString(rc) << buf;
        }
        rc = probe_ExecuteCommand("SuppressControlPanel", buf, sizeof(buf));
        if (rc != JLink_Types::ErrorCode::OK) {
            qDebug() << ErrorCodeToString(rc) << buf;
        }
    }
}
/*
 * 开启自带弹窗提示
 * SetBatchMode = 0
 *
 * # SuppressControlPanel
 * HideDeviceSelection = 0
 * # Hide Flash Windows
 * EnableInfoWinFlashDL
 * EnableInfoWinFlashBPs
 */
void JLink_Driver::enableDialog() {
    if (IsLoaded()) {
        if (probe_IsConnected()) {
            char buf[1024];
            JLink_Types::ErrorCode rc;
            rc = probe_ExecuteCommand("SetBatchMode = 0", buf, sizeof(buf));
            if (rc != JLink_Types::ErrorCode::OK) {
                qDebug() << ErrorCodeToString(rc) << buf;
            }
            rc = probe_ExecuteCommand("HideDeviceSelection = 0", buf, sizeof(buf));
            if (rc != JLink_Types::ErrorCode::OK) {
                qDebug() << ErrorCodeToString(rc) << buf;
            }
            rc = probe_ExecuteCommand("EnableInfoWinFlashDL", buf, sizeof(buf));
            if (rc != JLink_Types::ErrorCode::OK) {
                qDebug() << ErrorCodeToString(rc) << buf;
            }
            rc = probe_ExecuteCommand("EnableInfoWinFlashBPs", buf, sizeof(buf));
            if (rc != JLink_Types::ErrorCode::OK) {
                qDebug() << ErrorCodeToString(rc) << buf;
            }
        }
    }
}
/*
 * 下载程序
 *
 */
void JLink_Driver::flashFirmware(uint32_t addr, QByteArray data) {
    if (IsLoaded()) {
        if (probe_IsConnected()) {
            JLink_Types::ErrorCode rc = target_Reset();
            if (rc != JLink_Types::ErrorCode::OK) {
                qDebug() << ErrorCodeToString(rc);
            }
            //烧写
            target_BeginDownload(0);  // Indicates start of flash download

            //            rc = target_WriteProgram(addr, data.size(), data.constData());  // Download file (into flash).
            rc = (JLink_Types::ErrorCode)target_WriteVerifyMemory(addr, data.size(), data.constData(), 0);  // Download file (into flash).
            target_EndDownload();                                                                           // Indicates end of flash download
            if (data.size() == int(rc)) {
                qDebug() << "data size:" << data.size();
                rc = target_Reset();
                if (rc != JLink_Types::ErrorCode::OK) {
                    qDebug() << "download error" << ErrorCodeToString(rc);
                }
                target_Run();
                return;
            }
        }
    }
    // myHelper::ShowMessageBoxError(QObject::tr("下载失败！"));
    errorInfor = QObject::tr("下载失败！");
}
