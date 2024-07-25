#include "bmuTestWorker.h"
#include <qthread.h>
#include <QDebug>
#include <QMenu>
#include <QMetaType>
#include <QSettings>
#include <QShortcut>
#include <Qlist>
#include "can_protocol.h"
#include "config.h"
#include "JLink_Driver.h"
#include "mustache.h"
#include "myhelper.h"
#include "balsettingdialog.h"
#include "FirmwareManager.h"

#ifndef MIN
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#endif

#ifndef MAX
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#endif
TestWorker::TestWorker(QObject* parent) {
    Q_UNUSED(parent)
    m_can = new ECanClass();
    batSim = new Bat_Simulator;
    batSimRequire = false;
}
TestWorker::~TestWorker() {
    qDebug()<<"~TestWorker entry";
    if (m_can) delete m_can;
    m_can = nullptr;
    disconnect_bat_sim();
    if (batSim) delete batSim;
    batSim = nullptr;
    qDebug()<<"~TestWorker leave";
}
static uint32_t gen_id(uint32_t proto_no = 0x60, uint8_t saddr = 0xF0, uint8_t daddr = 0, uint8_t err_type = 0x0, bool cnt = 0x0, bool ptp = 0x1) {
    daddr = ptp == 0 ? 0xFF : daddr;
    return (((proto_no & 0xFF) << 21) | ((err_type & 0x07) << 18) | ((ptp & 0x01) << 17) | ((cnt & 0x01) << 16) | ((saddr & 0xFF) << 8) | (daddr & 0xFF));
}
static uint32_t gen_request(uint8_t daddr = 0, bool ptp = 0x1) {
    daddr = ptp == 0 ? 0xFF : daddr;
    return (((0x60 & 0xFF) << 21) | ((ptp & 0x01) << 17) | ((0xF0 & 0xFF) << 8) | (daddr & 0xFF));
}

static uint32_t gen_id_a00(uint8_t msgType = 0xD0, uint8_t saddr = 0xF1, uint8_t daddr = 0, bool cnt = 0x0, bool ptp = 0x1) {
    daddr = ptp == 0 ? 0xFF : daddr;
    union
    {
        uint32_t u32Word;
        struct
        {
            unsigned da   :8;
            unsigned sa   :8;
            unsigned pdu  :8;
            unsigned dp   :1;
            unsigned exten:1;
            unsigned prior:3;
            unsigned unuse:3;
        } a00Bits;
    }temp;
    temp.u32Word = 0x00000000;
    temp.a00Bits.prior        = 0x06;
    temp.a00Bits.exten        = 0x00;
    temp.a00Bits.dp           = cnt;
    temp.a00Bits.pdu          = msgType;
    temp.a00Bits.sa           = saddr;
    temp.a00Bits.da           = daddr;

    return temp.u32Word;
}
static uint32_t gen_request_a00(uint8_t daddr = 0, bool ptp = 0x1) {
    daddr = ptp == 0 ? 0xFF : daddr;
    union
    {
        uint32_t u32Word;
        struct
        {
            unsigned da   :8;
            unsigned sa   :8;
            unsigned pdu  :8;
            unsigned dp   :1;
            unsigned exten:1;
            unsigned prior:3;
            unsigned unuse:3;
        } a00Bits;
    }temp;
    temp.u32Word = 0x00000000;
    temp.a00Bits.prior        = 0x06;
    temp.a00Bits.exten        = 0x00;
    temp.a00Bits.dp           = 0x00;
    temp.a00Bits.pdu          = 0x00;
    temp.a00Bits.sa           = 0xF0;
    temp.a00Bits.da           = daddr;

    return temp.u32Word;
}

static int16_t pu8ToI16(uint8_t* u8data) {
    int16_t v = 0;
    if (!u8data) return 0;
    v = (int16_t)((uint16_t)u8data[1] | (uint16_t)u8data[0] << 8);
    return v;
}
static uint16_t pu8ToU16(uint8_t* u8data) {
    uint16_t v = 0;
    if (!u8data) return 0;
    v = ((uint16_t)u8data[1] | (uint16_t)u8data[0] << 8);
    return v;
}
static uint32_t pu8ToU32(uint8_t* u8data) {
    uint32_t v = 0;
    if (!u8data) return 0;
    int i = 0;
    do {
        v = v << 8 | u8data[i++];
    } while (i < sizeof(v));
    return v;
}

int TestWorker::gen_report() {
    QVariantHash data;
    data["time"] = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    data["operator"] = cfg.test.user;
    data["uuid"] = cpuids.toHex();
    data["uniNO"] = this->sn;
    data["timecost"] = QString::number(timecost.elapsed() / 1000.0);
    // 模拟量测试结果
    data["TABLE"] = this->table.join("");
    int is_error = 0;
    foreach (QString result, table) {
        if (result.indexOf("FAIL") != -1) {
            is_error = 1;
        }
    }
    if (table.size() == 0) is_error = 1;
    data["result"] = is_error ? "FAIL" : "PASS";

    data["max_u_cluster"] = QString::number(cfg.max_u_cluster);
    data["min_u_cluster"] = QString::number(cfg.min_u_cluster);
    data["diff_u_cluster"] = QString::number(cfg.diff_u_cluster);
    data["max_u_cell"] = QString::number(cfg.max_u_cell);
    data["min_u_cell"] = QString::number(cfg.min_u_cell);
    data["diff_u_cell"] = QString::number(cfg.diff_u_cell);
    data["max_t_cell"] = QString::number(cfg.max_t_cell);
    data["min_t_cell"] = QString::number(cfg.min_t_cell);
    data["diff_t_cell"] = QString::number(cfg.diff_t_cell);
    data["min_balance_i"] = QString::number(cfg.min_balance_i);
    data["max_balance_i"] = QString::number(cfg.max_balance_i);
    data["set_balance_i"] = QString::number(cfg.set_balance_i);

    Mustache::Renderer renderer;
    Mustache::QtVariantContext context(data);
    // 读取模板
    QFile templ_file;  //("data/template.html");
    QString locale = myHelper::GetAppValue("locale", "zh_TW").toString();
    if (locale == "zh_TW") {
        templ_file.setFileName("data/template_zh_TW.html");
    } else {
        templ_file.setFileName("data/template.html");
    }

    if (!templ_file.exists()) {  // 文件不存在
        myHelper::ShowMessageBoxError(tr("报告模板不存在！"));
        return 1;
    }
    if (!templ_file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        myHelper::ShowMessageBoxError(tr("报告模板打开失败！"));
        return 1;
    }
    QTextStream aStream(&templ_file);  // 用文本流读取文件
    aStream.setCodec("UTF-8");
    QString templ = aStream.readAll();
    templ_file.close();
    // 输出文件
    int i = 0;
    if (this->sn.length() == 0) {
        if (cpuids.toHex().length() == 0) {
            this->sn = QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss");
        } else {
            this->sn = cpuids.toHex();
        }
    }
    QString pathBase = QString("report/%1/%2").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd"), is_error ? tr("Unqualified") : tr("Qualified"));
    // 检查目录是否存在，若不存在则新建
    QDir dir;
    if (!dir.exists(pathBase)) {
        bool res = dir.mkpath(pathBase);
        qDebug() << "new dir:" << pathBase << res;
    }
    QString fileBaseName = QString("%1/%2%3").arg(pathBase, is_error ? "[FAILED]" : "", this->sn);
    QString fileName;
    do {
        if (0 == i) {
            fileName = fileBaseName + ".html";
        } else {
            fileName = QString("%1_%2.html").arg(fileBaseName).arg(i, 3, 10, QChar('0'));
        }
        qDebug() << fileName;
        if (QFileInfo::exists(fileName) == false) break;
        i++;
    } while (true);
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        myHelper::ShowMessageBoxError(tr("输出报告失败！"));
        return 1;
    }
    QTextStream output(&file);
    output.setCodec("UTF-8");
    output << renderer.render(templ, &context);
    file.close();
    return is_error;
}
QByteArray TestWorker::sn_check(QString sn) {
    QByteArray sn_decode;
    //QRegExp r(QString("A([0-9]{4})S([0-9]{11})$"));
    QRegExp r(QString("B([0-9]{8}) ([0-9]{11})$"));
    //    sn = "B03020096 24030600091";
    int pos = r.indexIn(sn);
    if (pos >= 0) {
                qDebug() << r.matchedLength();  // 17

        qDebug() << r.capturedTexts();  //("A0320S19080701949", "0320", "19080701949")

//                qDebug() << r.cap(0);           //"A0320S19080701949"
//                qDebug() << r.cap(1);           //"0320"
//                qDebug() << r.cap(2);           //"19080701949"
//                qDebug() << r.pos(0);           // 9
//                qDebug() << r.pos(1);           // 10
//                qDebug() << r.pos(2);           // 15

        //4bits大版本号 - 1bytes小版本号 - 4bits编码大类 - 2bytes流水编号
        int ver = 0xB0000000;
        ver |= r.cap(1).midRef(0,2).toInt()<<20;
        ver |= r.cap(1).midRef(3,1).toInt()<<16;
        ver |= r.cap(1).midRef(4,4).toInt(nullptr, 16);
        sn_decode.append(char(ver>>24));
        sn_decode.append(char(ver>>16));
        sn_decode.append(char(ver>>8));
        sn_decode.append(char(ver>>0));

        int year = r.cap(2).midRef(1, 1).toInt(nullptr, 16);
        int month = r.cap(2).midRef(3, 1).toInt(nullptr, 16);
        int day = r.cap(2).midRef(4, 2).toInt();
        int count = r.cap(2).midRef(6, 5).toInt();
        if (year >= 0xA) {
            year = 0xA;
        }
        sn_decode.append(char((year << 4) | (month & 0xF)));
        sn_decode.append(char(day));
        sn_decode.append(char(count >> 8));
        sn_decode.append(char(count));
    }
    qDebug() << sn_decode.toHex();

    if (sn_decode.length() != 8) sn_decode.clear();
    return sn_decode;
}
int TestWorker::open_can() {
    if (cfg.can.baudrate == "500K") {
        m_can->canSetBaudRate(CAN_500K);
    } else {
        m_can->canSetBaudRate(CAN_125K);
    }
    m_can->canSetMode(VCI_MODE_NORMAL);
    int status = m_can->Initialize(USBCAN2, 0, 0);
    if (status == STATUS_OK) {
        return 1;
    } else {
        return -1;
    }
}
int TestWorker::close_can() {
    m_can->Uninitialize();
    return 0;
}


int TestWorker::connect_bat_sim(){

    //避免重复连接
    if(batSim->batBoxRunStat == true){
        msg_send(tr("模拟电池已成功启动"),0);
        return BatSim_Err_OK;
    }

    //尝试激活和连接
    batSim->voltSet = int(cfg.bsCellVoltSet*1000);
    batSim->currSet = int(cfg.bsCellCurrSet*1000);
    batSim->resId1 = cfg.bsResIdx1Set;
    batSim->resId2 = cfg.bsResIdx2Set;
    batSim->bsResChk = cfg.bsResChk;
    batSim->batNum = cfg.n_cell;
    batSim->resSet = cfg.bsResSet*1000;
    batSim->lfPath = cfg.bSLicenseDir;
    batSim->faultVolt = 0;
    msg_send(tr("连接和配置模拟电池..."),0);
    BatSim_Err errCode = batSim->InitBatSim();

    //故障处理
    switch(errCode){
    case BatSim_Err_OK:
        msg_send(tr("成功连接%1串模拟电池！配置电压：%2 mV，电流：%3 mA").arg(cfg.n_cell).arg(batSim->voltSet).arg(batSim->currSet),0);
        batSim->batBoxRunStat = true;
        if(batSim->resConnectedFlag){
            msg_send(tr("模拟电阻成功启用！配置箱号：%1-%2 为 %3 kΩ，参考温度为：%4 ℃")
                     .arg(cfg.bsResIdx1Set).arg(cfg.bsResIdx2Set).arg(cfg.bsResSet).arg(cfg.bsTempSet),0);
        }else{
            msg_send(tr("模拟电阻没有被启用，使用定值电阻！"),1);
        }
        break;

    case BatSim_Err_License_Not_Found:
        is_error = 1;
        msg_send(tr("模拟电池连接失败！请检查。\n error:授权文件不存在"),is_error);
        return errCode;

    case BatSim_Err_License_CanNot_Open:
        is_error = 1;
        msg_send(tr("模拟电池连接失败！请检查。\n error:打开授权文件失败"),is_error);
        return errCode;

    case BatSim_Err_License_Not_Correct:
        is_error = 1;
        msg_send(tr("模拟电池连接失败！请检查。\n error:授权码不正确"),is_error);
        return errCode;

    case BatSim_Err_Uart_Cannot_Connect:
        is_error = 1;
        msg_send(tr("模拟电池连接失败！请检查。\n error:串口连接失败"),is_error);
        return errCode;

    case BatSim_Err_VBat_Cannot_Connect:
        is_error = 1;
        msg_send(tr("模拟电池连接失败！请检查。\n error:未正确连接到所有的模拟电池"),is_error);
        return errCode;

    case BatSim_Err_VBat_Volt_Set_Error:
        is_error = 1;
        if(batSim->faultVolt!=0){
            msg_send( tr("模拟电池初始电压配置失败，\n电池箱%1，配置电压为 %2 mV，回读电压为 %3 mV")
                         .arg(batSim->faultIdx).arg(batSim->faultVoltSet).arg(batSim->faultVolt),is_error);
        }else{
            msg_send( tr("模拟电池初始电压配置失败，请检查连线"),is_error);
        }

        return errCode;

    case BatSim_Err_ResBox_Cannot_Connect:
        msg_send(tr("模拟电阻连接失败，请检查。"),1);
        return BatSim_Err_OK;

    case BatSim_Err_ResBox_Res_Set_Error:
        msg_send(tr("模拟电阻配置失败，请检查。"),1);
        return BatSim_Err_OK;

    case BatSim_Err_ResBox_OutPut_Error:
        msg_send(tr("模拟电阻输出失败，请检查。"),1);
        return BatSim_Err_OK;

    default:
        is_error = 1;
       msg_send(tr("模拟电池连接失败！\n error:其他未知错误"),1);
        break;
    }

    msg_send(tr("模拟电池初始化耗时:"));
    QString str[7];
    str[0] = tr("注册：%1ms").arg(batSim->timeCache[1] - batSim->timeCache[0]);
    str[1] = tr("串口连接：%1ms").arg(batSim->timeCache[2] - batSim->timeCache[1]);
    str[2] = tr("电池连接：%1ms").arg(batSim->timeCache[3] - batSim->timeCache[2]);
    str[3] = tr("电池配置：%1ms").arg(batSim->timeCache[4] - batSim->timeCache[3]);
    str[4] = tr("电阻连接：%1ms").arg(batSim->timeCache[5] - batSim->timeCache[4]);
    str[5] = tr("电阻配置：%1ms").arg(batSim->timeCache[6] - batSim->timeCache[5]);
    str[6] = tr("电阻输出：%1ms").arg(batSim->timeCache[7] - batSim->timeCache[6]);
    for(int i = 0; i<7; i++){
        if((batSim->timeCache[i+1] - batSim->timeCache[i])>0){
            msg_send(str[i]);
        }
    }

    return errCode;
}

int TestWorker::close_bat_sim(){
    int res = 0;
    if(batSim && batSim->BatBoxClose != nullptr){
        batSim->batBoxRunStat = false;
        for(int idx = 1; idx <= batSim->batNum; idx++){
            if(!batSim->BatBoxClose(idx)){
                res = BatSim_Err_VBat_Closs_Error;
                break;
            }
        }
    }
    return res;
}

int TestWorker::disconnect_bat_sim(){
    if(batSim){
        batSim->batBoxRunStat = false;
        if(batSim->DeInitBatSim() == BatSim_Err_OK){
            msg_send(tr("模拟电池关闭成功。"),0);
        }else{
            msg_send(tr("模拟电池关闭失败，请检查线路。"),1);
        }
    }
    return 0;
}



void TestWorker::msg_send(QString text, int error) { emit LogMsg(text, error); }
/**
 * @brief 广播获取指拨及地址
 * @param addrs
 * @return
 */
int TestWorker::get_all_addr(std::vector<board_addr>& addrs) {

    addrs.clear();
    can_message_t msg;


    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);
    //读标准板
    if(!cfg.test.batSimEn){
        qDebug() << "get all addr";

        msg.id = gen_request(0, 0);
        msg.data[0] = 0x3F;
        msg.data[1] = 0xE0;
        m_mutex.lock();
        if (m_can->Write(msg) == STATUS_OK) {
            do {
                // 读数据，直到失败才返回
                QElapsedTimer t;
                t.start();
                if (m_can->Read(msg, 500) == 1) {
                    Packet_Typedef CanPacket;
                    dv_BMSProtocol.packet_unpack(&msg, &CanPacket);
                    if (CanPacket.u16ValueType == BMSP_VALUE_READ_ADDR_TRIGGER) {
                        board_addr addr;
                        addr.boma = pu8ToU16(&CanPacket.u8Data[0]);
                        addr.addr = pu8ToU16(&CanPacket.u8Data[2]);
                        addrs.push_back(addr);
                    }
                    continue;
                }
                qDebug() << "read stander cost：" << t.elapsed();
                break;
            } while (true);
        }
        m_mutex.unlock();
    }

    //追加读取待测板
    if(cfg.test.bmuHwVer.startsWith("BMU-KB16SA+A00")||cfg.test.bmuHwVer.startsWith("BMU-KB52SA")){
        msg.id = gen_id_a00(0xfe,0xf1,0xff,0x00,0x00);//fe指令，读拨码
        memset(msg.data, 0, msg.dlc);
        msg.data[0] = BMSP_CMD_GET_CAN_ADDR;
        m_mutex.lock();
        if (m_can->Write(msg) == STATUS_OK) {
            do {
                // 读数据，直到失败才返回
                QElapsedTimer t;
                t.start();
                if (m_can->Read(msg, 500) == 1) {
                    PacketA00_Typedef CanPacket;
                    dv_BMSProtocolA00.packet_unpack(&msg, &CanPacket);
                    if (CanPacket.idMsgType == BMSP_MSG_BMU_ADDR_CMD) {
                        board_addr addr;
                        addr.boma = CanPacket.u8Data[0];
                        addr.addr = CanPacket.u8Data[1];
                        addrs.push_back(addr);
                    }
                    continue;
                }
                qDebug() << "read test cost：" << t.elapsed();
                break;
            } while (true);
        }
        m_mutex.unlock();

    }

    return 0;
}
/**
 * @brief 获取目标板 版本号字串
 * @param addr
 * @return
 */
QString TestWorker::get_version(uint8_t addr) {
    QString version;

    can_message_t msg;
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    msg.id = gen_request(addr, 1);
    memset(msg.data, 0, msg.dlc);

    m_mutex.lock();
    if(cfg.test.bmuHwVer.startsWith("BMU-KB16SA+A00")||cfg.test.bmuHwVer.startsWith("BMU-KB52SA")){
        msg.id = gen_id_a00(0xd0,0xf1,addr,0x00,0x01);//D0指令，A1读信息
        memset(msg.data, 0, msg.dlc);
        msg.data[0] = 0xA1;
        msg.data[3] = 0x10;
        if (m_can->Write(msg) == STATUS_OK) {
            do {
                // 读数据，直到失败才返回
                if (m_can->Read(msg, 500) == 1) {
                    PacketA00_Typedef CanPacket;
                    dv_BMSProtocolA00.packet_unpack(&msg, &CanPacket);
                    if (CanPacket.idMsgType == BMSP_MSG_BMU_VERSION) {

                        QString bighv   = QString("%1").arg(CanPacket.u8Data[0]-10+"A");
                        QString smallhv = QString::number(CanPacket.u8Data[1], 10).rightJustified(2, '0');
                        QString bigpv   = QString::number(CanPacket.u8Data[2], 10).rightJustified(2, '0');
                        QString smallpv = QString::number(CanPacket.u8Data[3], 10).rightJustified(2, '0');
                        QString bigsv   = QString::number(CanPacket.u8Data[4], 10).rightJustified(2, '0');
                        QString smallsv = QString::number(CanPacket.u8Data[5], 10).rightJustified(2, '0');

                        version = bighv + smallhv + "." + bigpv + "." + smallpv + "." + bigsv + "." + smallsv;
                    }
                }
                if (m_can->GetBufferLen() > 0) continue;
                break;  // 处理完毕退出循环
            } while (1);
        }
    }else{
        uint16_t command = (BMSP_MSGTYPE_BYTE_READ << 12) | BMSP_VALUE_BMU_VERSION;
        msg.id = gen_request(addr, 1);
        memset(msg.data, 0, msg.dlc);
        msg.data[0] = (command >> 8) & 0xFF;
        msg.data[1] = command & 0xFF;
        if (m_can->Write(msg) == STATUS_OK) {
            do {
                // 读数据，直到失败才返回
                if (m_can->Read(msg, 500) == 1) {
                    Packet_Typedef CanPacket;
                    dv_BMSProtocol.packet_unpack(&msg, &CanPacket);
                    if (CanPacket.u16ValueType == BMSP_VALUE_BMU_VERSION) {
                        // uint32_t ver = pu8ToU32(&CanPacket.u8Data[2]);

                        // version =
                        //     QString("%1,%2").arg(QString::number(pu8ToU16(&CanPacket.u8Data[0]), 16).toUpper()).arg(myHelper::IntegerToHexString(ver).toUpper());

                        QString bigpv = QString::number(CanPacket.u8Data[2], 10).rightJustified(2, '0');
                        QString smallpv = QString::number(CanPacket.u8Data[3], 10).rightJustified(2, '0');
                        QString bigsv = QString::number(CanPacket.u8Data[4], 10).rightJustified(2, '0');
                        QString smallsv = QString::number(CanPacket.u8Data[5], 10).rightJustified(2, '0');

                        version = bigpv + "." + smallpv + "." + bigsv + "." + smallsv;
                    }
                }
                if (m_can->GetBufferLen() > 0) continue;
                break;  // 处理完毕退出循环
            } while (1);
        }
    }

    m_mutex.unlock();
    return version;
}

bool TestWorker::a00_Write_Sn(uint8_t addr){
    can_message_t msg;

    uint8_t temp[8] = {0};
    int retryCnt = 0;

    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;

    while(retryCnt++ <= 3){
        qDebug()<<"----第"<<retryCnt<<"次写入条码信息";
        //写入条码
        msg.id = gen_id_a00(0xd8,0xf1,addr,0x00,0x01);//D8指令，条码写入指令
        memset(msg.data, 0, msg.dlc);
        for(int i = 0; i < msg.dlc; i++){
            msg.data[i] = sn_code.at(i);
        }
        m_mutex.lock();
        m_can->Write(msg);
        m_mutex.unlock();

        msg.id = gen_id_a00(0xd0,0xf1,addr,0x00,0x01);//D0指令，读信息
        memset(msg.data, 0, msg.dlc);
        msg.data[0] = 0xA1;
        msg.data[3] = 0x20;
        m_mutex.lock();
        if (m_can->Write(msg) == STATUS_OK) {
            do {
                // 读数据，直到失败才返回
                QElapsedTimer t;
                t.start();
                if (m_can->Read(msg, 500) == 1) {
                    PacketA00_Typedef CanPacket;
                    dv_BMSProtocolA00.packet_unpack(&msg, &CanPacket);
                    if (CanPacket.idMsgType == BMSP_MSG_GET_BMU_SN) {
                        for(int i = 0; i < msg.dlc; i++){
                            temp[i] = CanPacket.u8Data[i];
                            qDebug()<<i<<"===="<< CanPacket.u8Data[i] << uint8_t(sn_code.at(i));
                        }
                    }
                    continue;
                }
                break;
            } while (true);
        }
        m_mutex.unlock();

        uint8_t allMatch = 1;
        for(int i = 0; i < msg.dlc; i++){
            if(uint8_t(sn_code.at(i)) != temp[i]) allMatch = 0;
        }

        if(allMatch) return true;
    }






    return false;
}

/**
 * @brief 获取目标板 value
 * @param addr
 * @param type
 * @return
 */
std::vector<uint16_t> TestWorker::get_u16_value(uint8_t addr, uint16_t type) {
    std::vector<uint16_t> value;
    value.clear();
    can_message_t msg;
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;

    m_mutex.lock();
    if(cfg.test.bmuHwVer.startsWith("BMU-KB16SA+A00")||cfg.test.bmuHwVer.startsWith("BMU-KB52SA")){
        if(type == BMSP_VALUE_VOLTAGE_NUM)
        {
            msg.id = gen_id_a00(0xd0,0xf1,addr,0x00,0x01);//D0指令，A1读信息
            memset(msg.data, 0, msg.dlc);
            msg.data[0] = 0xA1;
            msg.data[3] = 0x02;
            if (m_can->Write(msg) == STATUS_OK) {
                do {
                    if (m_can->Read(msg, 500) == 1) {
                        PacketA00_Typedef CanPacket;
                        dv_BMSProtocolA00.packet_unpack(&msg, &CanPacket);
                        if (CanPacket.idMsgType == (BMSP_MSG_CELL_SUMMARY_INFO)) {
                            value.push_back(CanPacket.u8Data[6]);
                        }
                    }
                    if (m_can->GetBufferLen() > 0) continue;
                    break;  // 处理完毕退出循环
                } while (true);
            }
        }
        else if(type == BMSP_VALUE_TEMP_NUM)
        {
            msg.id = gen_id_a00(0xd0,0xf1,addr,0x00,0x01);//D0指令，A1读信息
            memset(msg.data, 0, msg.dlc);
            msg.data[0] = 0xA1;
            msg.data[3] = 0x04;
            if (m_can->Write(msg) == STATUS_OK) {
                do {
                    if (m_can->Read(msg, 500) == 1) {
                        PacketA00_Typedef CanPacket;
                        dv_BMSProtocolA00.packet_unpack(&msg, &CanPacket);
                        if (CanPacket.idMsgType == (BMSP_MSG_TEMP_SUMMARY_INFO)) {
                            value.push_back(CanPacket.u8Data[6]);
                        }
                    }
                    if (m_can->GetBufferLen() > 0) continue;
                    break;  // 处理完毕退出循环
                } while (true);
            }
        }



    }else{
        uint16_t command = (BMSP_MSGTYPE_BYTE_READ << 12) | (type & 0xFFF);

        msg.id = gen_request(addr, 1);

        memset(msg.data, 0, msg.dlc);
        msg.data[0] = (command >> 8) & 0xFF;
        msg.data[1] = command & 0xFF;


        if (m_can->Write(msg) == STATUS_OK) {
            do {
                if (m_can->Read(msg, 500) == 1) {
                    Packet_Typedef CanPacket;
                    dv_BMSProtocol.packet_unpack(&msg, &CanPacket);
                    if (CanPacket.u16ValueType == (type & 0xFFF)) {
                        value.push_back(pu8ToU16(&CanPacket.u8Data[0]));
                        value.push_back(pu8ToU16(&CanPacket.u8Data[2]));
                        value.push_back(pu8ToU16(&CanPacket.u8Data[4]));
                    }
                }
                if (m_can->GetBufferLen() > 0) continue;
                break;  // 处理完毕退出循环
            } while (true);
        }
    }

    m_mutex.unlock();
    return value;
}

std::vector<uint16_t> TestWorker::set_A00_fan_ctrl(uint8_t addr,uint8_t mode, bool ptp) {
    std::vector<uint16_t> value;
    value.clear();
    can_message_t msg;
    //清均衡故障
    msg.id = gen_id_a00(0xD0,0xf1,addr,0x00,ptp);//ptp,A1指令，配置风扇状态
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);
    msg.data[0] = 0xA1;
    if(mode == 0x55){
        msg.data[5] = 0x55;
        msg.data[6] = 100U;
    }else{
        msg.data[5] = 0x44;
        msg.data[6] = 0U;
    }

    m_mutex.lock();
    m_can->Write(msg);//no replay
    m_mutex.unlock();
    return value;
}

std::vector<uint16_t> TestWorker::set_52_Addr_Out_ctrl(uint8_t addr,bool mode, bool ptp) {
    std::vector<uint16_t> value;
    value.clear();
    can_message_t msg;
    //清均衡故障
    msg.id = gen_id_a00(0xD0,0xf1,addr,0x00,ptp);//ptp,A1指令，配置风扇状态
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);
    msg.data[0] = 0xc8;
    msg.data[1] = 0x02;
    if(mode == true){
        msg.data[2] = 0x01;

    }else{
        msg.data[2] = 0x02;

    }

    m_mutex.lock();
    m_can->Write(msg);//no replay
    m_mutex.unlock();
    return value;
}

std::vector<uint16_t> TestWorker::set_52_bal_mode(uint8_t addr, uint16_t mode, bmu52BalIdx_T idxT, bmu52Baldrc_T drcT) {
    std::vector<uint16_t> value;
    value.clear();
    can_message_t msg;
    //清均衡故障
    msg.id = gen_id_a00(0xd0,0xf1,addr,0x00,1);//ptp,D0指令，清均衡故障
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);
    msg.data[0] = 0xC0;
    msg.data[1] = 0xAA;
    msg.data[2] = 0x55;
    m_mutex.lock();
    m_can->Write(msg);//no replay
    m_mutex.unlock();

    //均衡指令
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);
    if(mode == 0x00){
        qDebug()<<"发送液冷均衡命令，停止均衡";
        msg.id = gen_id_a00(0xd2,0xf1,0xff,0x00,1);//广播,D2指令，均衡指令
    }else{
        mode = 0x88;
        msg.data[0] = mode;
        msg.data[1] = idxT.bytes[1];
        msg.data[2] = idxT.bytes[0];
        msg.data[3] = drcT.bytes;
        msg.data[4] = 0x22;
        msg.data[5] = 0x22;
        msg.data[6] = 0xFF;
        msg.data[7] = 0xFF;

        qDebug()<<QString("发送液冷手动均衡命令：A-%1-%2、B-%3-%4、C-%5-%6、D-%7-%8")
                  .arg(idxT.bits.idxA).arg(drcT.bits.drcA==0x01?"放电":"充电")
                  .arg(idxT.bits.idxB).arg(drcT.bits.drcB==0x01?"放电":"充电")
                  .arg(idxT.bits.idxC).arg(drcT.bits.drcC==0x01?"放电":"充电")
                  .arg(idxT.bits.idxD).arg(drcT.bits.drcD==0x01?"放电":"充电");
        msg.id = gen_id_a00(0xd2,0xf1,addr,0x00,1);//ptp,D2指令，均衡指令
    }
    m_mutex.lock();
    m_can->Write(msg);//no replay
//    QString aa;
//    aa = QString::number(msg.id,16) + ":" +" "
//            +QString::number(msg.data[0],16)+" "
//            +QString::number(msg.data[1],16)+" "
//            +QString::number(msg.data[2],16)+" "
//            +QString::number(msg.data[3],16)+" "
//            +QString::number(msg.data[4],16)+" "
//            +QString::number(msg.data[5],16)+" "
//            +QString::number(msg.data[6],16)+" "
//            +QString::number(msg.data[7],16)+" ";
//    msg_send(aa,0);
    m_mutex.unlock();
    return value;
}

bool TestWorker::set_52_calibration(uint8_t addr, uint16_t ch, double tarVolt) {

    union
    {
        uint16_t word;
        uint8_t  buf[2];
    } u16Temp;
    u16Temp.word = uint16_t(tarVolt*1000);

    //配置模拟电池
//    batSim->BatBoxSetVolt(ch+1, int(u16Temp.word));


    can_message_t msg;

    msg.id = gen_id_a00(0xd0,0xf1,addr,0x00,1);
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);
    msg.data[0] = 0xB2;
    msg.data[1] = 0xAA;
    if(ch == 0xff){
        msg.data[2] = 0x55;
    }else{
        msg.data[2] = ch;
    }


    msg.data[3] = u16Temp.buf[1];
    msg.data[4] = u16Temp.buf[0];

    int retryCnt = 5;
    float volt,curr;

    while(retryCnt-->0){
        BatBoxGetVoltAndCurrAndDelay(ch+1,volt,curr,tarVolt);
        if(fabs(tarVolt-double(volt))<=0.001){
            //电压稳定
            break;
        }
    }
    if(retryCnt <= 0){
        //电池配置失败
        return false;
    }else{
        QElapsedTimer  tms;
        tms.start();
        double delayTimeCache = (double)tms.elapsed();
        while(tms.elapsed()-delayTimeCache<100);
        //电池配置成功
        m_mutex.lock();
        m_can->Write(msg);//no replay
        //------------------------------------
//        QString aa;
//        aa = QString::number(msg.id,16) + ":" +" "
//                +QString::number(msg.data[0],16)+" "
//                +QString::number(msg.data[1],16)+" "
//                +QString::number(msg.data[2],16)+" "
//                +QString::number(msg.data[3],16)+" "
//                +QString::number(msg.data[4],16)+" "
//                +QString::number(msg.data[5],16)+" "
//                +QString::number(msg.data[6],16)+" "
//                +QString::number(msg.data[7],16)+" ";
//        msg_send(tr("通道：%1 ，基准电压回读值：%2").arg(ch+1).arg(double(volt)),0);
//        msg_send("下发指令-->" + aa,0);
        //------------------------------------

        m_mutex.unlock();
        return true;
    }
}

bool TestWorker::set_52_calibration(uint8_t addr, double tarVolt) {

    union
    {
        uint16_t word;
        uint8_t  buf[2];
    } u16Temp;
    u16Temp.word = uint16_t(tarVolt*1000);

    //配置模拟电池
//    batSim->BatBoxSetVolt(ch+1, int(u16Temp.word));


    can_message_t msg;

    msg.id = gen_id_a00(0xd0,0xf1,addr,0x00,1);
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);
    msg.data[0] = 0xB2;
    msg.data[1] = 0xAA;
    msg.data[2] = 0x55;


    msg.data[3] = u16Temp.buf[1];
    msg.data[4] = u16Temp.buf[0];

    int retryCnt = 5;
    float volt,curr;

    while(retryCnt-->0){
        BatBoxGetVoltAndCurrAndDelay(1,volt,curr,tarVolt);
        if(fabs(tarVolt-double(volt))<=0.001){
            //电压稳定
            break;
        }        
        msg_send(tr("差值：tarVolt:%1 volt%2").arg(double(tarVolt)).arg(double(volt)));
    }
    if(retryCnt <= 0){
        //电池配置失败
        return false;
    }else{


        //电池配置成功
        m_mutex.lock();
        m_can->Write(msg);//no replay
        m_mutex.unlock();
        //------------------------------------
        QString aa;
        aa = QString::number(msg.id,16) + ":" +" "
                +QString::number(msg.data[0],16)+" "
                +QString::number(msg.data[1],16)+" "
                +QString::number(msg.data[2],16)+" "
                +QString::number(msg.data[3],16)+" "
                +QString::number(msg.data[4],16)+" "
                +QString::number(msg.data[5],16)+" "
                +QString::number(msg.data[6],16)+" "
                +QString::number(msg.data[7],16)+" ";
        msg_send(tr("通道：全通道 ，基准电压回读值：%1").arg(double(volt)),0);
        msg_send("下发指令-->" + aa,0);
        //------------------------------------



        return true;
    }
}

bool TestWorker::BatBoxGetVoltAndCurrAndDelay(int nBoxID, float &fVolt, float &fCurrent,double stdVol)
{
    bool res = false;
    fVolt = 0;
    fCurrent = 0;
    //int stdv = (int)(stdVol*1000);
    QThread::msleep(50);
    if(batSim->BatBoxGetVoltAndCurr(nBoxID,fVolt,fCurrent) == false){
        batSim->BatBoxClose(nBoxID);
        batSim->BatBoxOpen(nBoxID);
        batSim->BatBoxConnect(nBoxID);
        batSim->BatBoxSetVoltAndCurr(nBoxID,stdVol,3000);
        QThread::msleep(100);
        res = batSim->BatBoxGetVoltAndCurr(nBoxID,fVolt,fCurrent);
    }else{
        res = true;
    }
    return res;
}

bool TestWorker::BatBoxGetVoltAndCurrAndDelay(int nBoxID, float &fVolt, float &fCurrent)
{
    QThread::msleep(20);
    return batSim->BatBoxGetVoltAndCurr(nBoxID,fVolt,fCurrent);
}

std::vector<uint16_t> TestWorker::set_A00_bal_mode(uint8_t addr, uint16_t chBit , uint8_t mode, bool ptp) {
    std::vector<uint16_t> value;
    value.clear();
    can_message_t msg;
    //清均衡故障
    msg.id = gen_id_a00(0xd0,0xf1,addr,0x00,ptp);//ptp,D0指令，清均衡故障
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);
    msg.data[0] = 0xC0;
    msg.data[1] = 0xAA;
    msg.data[2] = 0x55;
    m_mutex.lock();
    m_can->Write(msg);//no replay
    m_mutex.unlock();

    //均衡指令
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);
    if(mode == 0x00){
        qDebug()<<"发送A00均衡命令，停止均衡";
        msg.id = gen_id_a00(0xd3,0xf1,0xff,0x00,0x00);//广播,D3指令，均衡指令
    }else if(mode == 0x88){
        msg.data[0] = mode;
        msg.data[1] = 0x02;
        msg.data[3] = uint8_t(chBit>>8);
        msg.data[4] = uint8_t(chBit>>0);
        msg.data[5] = 0xff;
        qDebug()<<"发送A00均衡命令，手动均衡";
        msg.id = gen_id_a00(0xd3,0xf1,addr,0x00,ptp);//ptp,D3指令，均衡指令
    }else if(mode == 0xAA){
        msg.data[0] = mode;
        msg.data[1] = 0x02;
        msg.data[3] = uint8_t(chBit>>8);
        msg.data[4] = uint8_t(chBit>>0);
        msg.data[5] = uint8_t(3600U>>8);
        msg.data[6] = uint8_t(3600U>>0);
        msg.data[7] = 0U;
        qDebug()<<"发送A00均衡命令，自动均衡";
        msg.id = gen_id_a00(0xd3,0xf1,addr,0x00,ptp);//ptp,D3指令，均衡指令
    }
    m_mutex.lock();
    m_can->Write(msg);//no replay
    m_mutex.unlock();
    return value;
}




/**
 * @brief 设置目标板 value
 * @param addr
 * @param type
 * @param cmd
 * @return
 */
std::vector<uint16_t> TestWorker::set1_u16_value(uint8_t addr, uint16_t type, std::vector<uint16_t> cmd, bool ptp) {
    std::vector<uint16_t> value;
    value.clear();
    uint16_t command = (BMSP_MSGTYPE_BIT_GET << 12) | (type & 0xFFF);
    can_message_t msg;
    msg.id = gen_request(addr, ptp);
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);
    msg.data[0] = (command >> 8) & 0xFF;
    msg.data[1] = command & 0xFF;
    msg.data[2] = (cmd.at(0) >> 8) & 0xFF;
    msg.data[3] = cmd.at(0) & 0xFF;
    msg.data[4] = (cmd.at(1) >> 8) & 0xFF;
    msg.data[5] = cmd.at(1) & 0xFF;
    msg.data[6] = (cmd.at(2) >> 8) & 0xFF;
    msg.data[7] = cmd.at(2) & 0xFF;
    m_mutex.lock();
    if (m_can->Write(msg) == STATUS_OK) {
        do {
            if (m_can->Read(msg, 500) == 1) {
                Packet_Typedef CanPacket;
                dv_BMSProtocol.packet_unpack(&msg, &CanPacket);
                if (CanPacket.u16ValueType == (type & 0xFFF)) {
                    value.push_back(pu8ToU16(&CanPacket.u8Data[0]));
                    value.push_back(pu8ToU16(&CanPacket.u8Data[2]));
                    value.push_back(pu8ToU16(&CanPacket.u8Data[4]));
                }
            }
            if (m_can->GetBufferLen() > 0) continue;
            break;  // 处理完毕退出循环
        } while (true);
    }
    m_mutex.unlock();
    return value;
}
/**
 * @brief 设置目标板 value,0x2 功能码
 * @param addr
 * @param type
 * @param cmd
 * @return
 */
std::vector<uint16_t> TestWorker::set_u16_value(uint8_t addr, uint16_t type, std::vector<uint16_t> cmd, bool ptp) {
    std::vector<uint16_t> value;
    value.clear();
    uint16_t command = type;
    can_message_t msg;
    msg.id = gen_request(addr, ptp);
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);
    msg.data[0] = (command >> 8) & 0xFF;
    msg.data[1] = command & 0xFF;
    msg.data[2] = (cmd.at(0) >> 8) & 0xFF;
    msg.data[3] = cmd.at(0) & 0xFF;
    msg.data[4] = (cmd.at(1) >> 8) & 0xFF;
    msg.data[5] = cmd.at(1) & 0xFF;
    msg.data[6] = (cmd.at(2) >> 8) & 0xFF;
    msg.data[7] = cmd.at(2) & 0xFF;
    m_mutex.lock();
    if (m_can->Write(msg) == STATUS_OK) {
        do {
            if (m_can->Read(msg, 500) == 1) {
                Packet_Typedef CanPacket;
                dv_BMSProtocol.packet_unpack(&msg, &CanPacket);
                if (CanPacket.u16ValueType == (type & 0xFFF)) {
                    value.push_back(pu8ToU16(&CanPacket.u8Data[0]));
                    value.push_back(pu8ToU16(&CanPacket.u8Data[2]));
                    value.push_back(pu8ToU16(&CanPacket.u8Data[4]));
                }
            }
            if (m_can->GetBufferLen() > 0) continue;
            break;  // 处理完毕退出循环
        } while (true);
    }
    m_mutex.unlock();
    return value;
}
bool TestWorker::ReadALL(uint8_t addr, uint16_t type, BMU_DATA_T& data) {
    bool ok = false;

    can_message_t msg;

    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);

    m_mutex.lock();

    if((cfg.test.bmuHwVer.startsWith("BMU-KB16SA+A00")||cfg.test.bmuHwVer.startsWith("BMU-KB52SA"))
            && (&test_data == &data)){
        msg.id = gen_id_a00(0xd0,0xf1,addr,0x00,0x01);//D0指令，A1读信息
        memset(msg.data, 0, msg.dlc);
        msg.data[0] = 0xA1;
        msg.data[3] = 0x0f;
        msg.data[4] = 0x0f;


        if (m_can->Write(msg) == STATUS_OK) {
            do {
                if (m_can->Read(msg, 500) == 1) {
                    ok = true;
                    if (parseA00Data(msg, data)) {
                        continue;
                    }
                }
                if (m_can->GetBufferLen() > 0) continue;
                break;
            } while (true);
        }

    }else{

        uint16_t command = (BMSP_MSGTYPE_BYTE_GET << 12) | (type & 0xFFF);
        msg.id = gen_request(addr, 1);
        msg.data[0] = command >> 8;
        msg.data[1] = command & 0xFF;

        if (m_can->Write(msg) == STATUS_OK) {
            do {
                if (m_can->Read(msg, 500) == 1) {
                    ok = true;
                    if (parseData(msg, data)) {
                        continue;
                    }
                }
                if (m_can->GetBufferLen() > 0) continue;
                break;
            } while (true);
        }

    }

    m_mutex.unlock();
    return ok;
}



// 解析报文函数
// 无下一帧报文时返回false
bool TestWorker::parseData(can_message_t& msg, BMU_DATA_T& data) {
    // 解压包
    Packet_Typedef CanPacket;
    //uint8_t BmuOffsetAddr;  // BMU偏移地址
    do {
        if (true == dv_BMSProtocol.packet_unpack(&msg, &CanPacket)) {
            if (CanPacket.id.ProtoNo != BMSP_PROTNO) continue;  // 非BMU数据下一循环
            if (CanPacket.id.ErrType != BMSP_ERR_OK) continue;  // 有错误下一循环
            // 回应类型不对或BMU地址超范围均结束本次循环
            if (CanPacket.u8MsgType != BMSP_MSGTYPE_BYTE_GET_REPLY && CanPacket.u8MsgType != BMSP_MSGTYPE_BYTE_SET_REPLY &&
                CanPacket.u8MsgType != BMSP_MSGTYPE_BYTE_READ_REPLY) {
                continue;
            }
            // 双CAN模式下,0-SYS_MAX_CANxBmuNum-1U为CAN1数据
            //  SYS_MAX_CANxBmuNum为CAN2数据
            // 单CAN
            if (CanPacket.id.SrcAddr >= SYS_MAX_BmuNum) continue;
            //BmuOffsetAddr = CanPacket.id.SrcAddr;

            BMU_DATA_T* pBmuData = &data;
            uint16_t value_type = CanPacket.u16ValueType;
            switch (value_type) {
                case BMSP_VALUE_BUS_VOLT_POLE:  // 0x001总电压和极柱温度
                    pBmuData->Udc = pu8ToU16(&CanPacket.u8Data[0]) / 1000.0;
                    pBmuData->Tpole[0] = pu8ToI16(&CanPacket.u8Data[2]) / 10.0;
                    pBmuData->Tpole[1] = pu8ToI16(&CanPacket.u8Data[4]) / 10.0;
                    break;
                case BMSP_VALUE_TEMP1_3:  // 0x002电池包温度1-3
                case BMSP_VALUE_TEMP4_6:  // 0x003电池包温度4-6
                case BMSP_VALUE_TEMP7_9:  // 0x004电池包温度7-9
                case BMSP_VALUE_TEMP10_12:  // 0x004电池包温度10-12
                {
                    uint16_t offset_id = (value_type - BMSP_VALUE_TEMP1_3) * 3U;
                    uint16_t loop = MIN(SYS_MAX_BMU_PackTNum - offset_id, 3);
                    for (uint8_t i = 0; i < loop; i++) {
                        pBmuData->Tcell[i + offset_id] = pu8ToI16(&CanPacket.u8Data[2 * i]) / 10.0;
                    };
                } break;
                case BMSP_VALUE_BMU_OW_STATUS:  // 0x006断线状态和温升
                    pBmuData->Ubreak = pu8ToU16(&CanPacket.u8Data[0]);
                    pBmuData->Trise = pu8ToU16(&CanPacket.u8Data[2]) / 10.0;
                    pBmuData->TriseID = pu8ToU16(&CanPacket.u8Data[4]);
                    break;
                case BMSP_VALUE_V_CELL1_3:    // 0x007单体1-3电压
                case BMSP_VALUE_V_CELL4_6:    // 0x008单体4-6电压
                case BMSP_VALUE_V_CELL7_9:    // 0x009单体7-9电压
                case BMSP_VALUE_V_CELL10_12:  // 0x00A单体10-12电压
                case BMSP_VALUE_V_CELL13_15:  // 0x00B单体13-15电压
                case BMSP_VALUE_V_CELL16_18:  // 0x00C单体16-18电压/@SYS_MAX_BMU_CellNum
                {
                    uint16_t offset_id = (value_type - BMSP_VALUE_V_CELL1_3) * 3U;
                    uint16_t loop = MIN(SYS_MAX_BMU_CellNum - offset_id, 3);
                    for (uint8_t i = 0; i < loop; i++) {
                        if (i + offset_id >= SYS_MAX_BMU_CellNum) break;
                        pBmuData->Ucell[i + offset_id] = pu8ToU16(&CanPacket.u8Data[2 * i]) / 10000.0;
                    };
                } break;
                case BMSP_VALUE_CHG_CELL1_3:
                case BMSP_VALUE_CHG_CELL4_6:
                case BMSP_VALUE_CHG_CELL7_9:
                case BMSP_VALUE_CHG_CELL10_12:
                case BMSP_VALUE_CHG_CELL13_15:
                case BMSP_VALUE_CHG_CELL16_18: {
                    uint16_t offset_id = (value_type - BMSP_VALUE_CHG_CELL1_3) * 3U;
                    uint16_t loop = MIN(SYS_MAX_BMU_CellNum - offset_id, 3);
                    for (uint8_t i = 0; i < loop; i++) {
                        if (i + offset_id >= SYS_MAX_BMU_CellNum) break;
                        pBmuData->Echg[i + offset_id] = pu8ToU16(&CanPacket.u8Data[2 * i]);
                    };
                } break;
                case BMSP_VALUE_DISCHG_CELL1_3:
                case BMSP_VALUE_DISCHG_CELL4_6:
                case BMSP_VALUE_DISCHG_CELL7_9:
                case BMSP_VALUE_DISCHG_CELL10_12:
                case BMSP_VALUE_DISCHG_CELL13_15:
                case BMSP_VALUE_DISCHG_CELL16_18: {
                    uint16_t offset_id = (value_type - BMSP_VALUE_CHG_CELL1_3) * 3U;
                    uint16_t loop = MIN(SYS_MAX_BMU_CellNum - offset_id, 3);
                    for (uint8_t i = 0; i < loop; i++) {
                        if (i + offset_id >= SYS_MAX_BMU_CellNum) break;
                        pBmuData->Edischg[i + offset_id] = pu8ToU16(&CanPacket.u8Data[2 * i]);
                    };
                } break;
                case BMSP_VALUE_BALANCE_STATUS:  // 0x101均衡状态
                    // BMU运行状态-均衡
                    pBmuData->BalanceMode = CanPacket.u8Data[0];
                    pBmuData->BalanceIset = int8_t(CanPacket.u8Data[1]);
                    pBmuData->BalanceNchg = CanPacket.u8Data[2];
                    pBmuData->BalanceNdischg = CanPacket.u8Data[3];
                    pBmuData->BalanceStatus = pu8ToU16(&CanPacket.u8Data[4]);
                    break;
                case BMSP_VALUE_BMU_VERSION:  // 0x102BMU软硬件版本
                    pBmuData->HardVer = pu8ToU16(&CanPacket.u8Data[0]);
                    pBmuData->SoftVer = ((uint32_t)pu8ToU16(&CanPacket.u8Data[2])) | ((uint32_t)pu8ToU16(&CanPacket.u8Data[4]) << 16);
                    break;
                case BMSP_VALUE_BMU_RUN_STATE:  // 0x103BMU运行状态
                    pBmuData->Err = pu8ToU16(&CanPacket.u8Data[0]);
                    pBmuData->Ubreak2 = pu8ToU16(&CanPacket.u8Data[2]);
                    pBmuData->Status = pu8ToU16(&CanPacket.u8Data[4]);
                    break;
                case 0x104:  // 均衡信息
                    pBmuData->BalanceIa = pu8ToI16(&CanPacket.u8Data[0]) / 1000.0;
                    pBmuData->Balance24 = pu8ToU16(&CanPacket.u8Data[2]) / 1000.0;
                    pBmuData->BalanceErr = pu8ToU16(&CanPacket.u8Data[4]);
                    break;
                case BMSP_VALUE_READ_ADDR_TRIGGER:  // 0xFE0 读指拨+地址
                    pBmuData->boma = pu8ToU16(&CanPacket.u8Data[0]);
                    pBmuData->addr = pu8ToU16(&CanPacket.u8Data[2]);
                    break;
                default:
                    break;
            }
        }
    } while (0);
    return CanPacket.id.CNT;
}

// 解析报文函数
// 无下一帧报文时返回false
bool TestWorker::parseA00Data(can_message_t& msg, BMU_DATA_T& data) {
    // 解压包
    PacketA00_Typedef CanPacket;
    uint8_t BmuOffsetAddr;  // BMU偏移地址
    do {
        if (true == dv_BMSProtocolA00.packet_unpack(&msg, &CanPacket)) {
            if (CanPacket.idHeader != 25U
              &&CanPacket.idHeader != 24U) continue;  // 非A00数据下一循环
            // 回应类型不对或BMU地址超范围均结束本次循环

            // 双CAN模式下,0-SYS_MAX_CANxBmuNum-1U为CAN1数据
            //  SYS_MAX_CANxBmuNum为CAN2数据
            // 单CAN
            if (CanPacket.idSrcAddr >= SYS_MAX_BmuNum) continue;
            BmuOffsetAddr = CanPacket.idSrcAddr;

            BMU_DATA_T* pBmuData = &data;
            uint16_t value_type = CanPacket.idMsgType;
            switch (value_type) {

                // 0x00 总电压和极柱温度
                case BMSP_MSG_PACK_SUMMARY_INFO_1:
                    pBmuData->Udc = pu8ToU16(&CanPacket.u8Data[0]) / 100.0;
                    pBmuData->Tpole[0] = (pu8ToI16(&CanPacket.u8Data[2])-500) / 10.0;
                    pBmuData->Tpole[1] = (pu8ToI16(&CanPacket.u8Data[4])-500) / 10.0;
                    //qDebug()<<"收到A00总压";
                break;

                // 0x01 状态信息
                case BMSP_MSG_PACK_SUMMARY_INFO_2:
                    pBmuData->Status = pu8ToU16(&CanPacket.u8Data[0]);
                    //qDebug()<<QString("收到A00状态 %1").arg(pBmuData->Status);
                break;

                // 0x0A-0x0B 通道电流
                case BMSP_MSG_BALANCE_SUMMARY_STATUS_3:
                if(cfg.test.bmuHwVer.startsWith("BMU-KB16SA+A00"))
                {
                    uint16_t offset_id = (value_type - BMSP_MSG_BALANCE_SUMMARY_STATUS_3) * 8U;
                    uint16_t loop = MIN(SYS_MAX_BMU_CellNum - offset_id, 8);
    //                    qDebug()<<QString("收到A00通道电流 %1 - %2").arg(offset_id).arg(offset_id+8);

                    for (uint8_t i = 0; i < loop; i++) {
                        if (i + offset_id >= current_vol_num) break;
                        pBmuData->BalIchA00[i + offset_id] = double((CanPacket.u8Data[i] - 100)) / 10.0;
    //                        qDebug()<< i+offset_id << pBmuData->BalIchA00[i + offset_id];
                    };
                }
                if(cfg.test.bmuHwVer.startsWith("BMU-KB52SA"))
                {
                    for (uint8_t i = 0; i < 4; i++) {
                        pBmuData->BalI52[i] = double((CanPacket.u8Data[i] - 100)) / 10.0;
    //                  qDebug()<< i << pBmuData->BalI52[i];
                    };
                }
                break;

                case BMSP_MSG_BALANCE_SUMMARY_STATUS_4:
                if(cfg.test.bmuHwVer.startsWith("BMU-KB16SA+A00"))
                {
                    uint16_t offset_id = (value_type - BMSP_MSG_BALANCE_SUMMARY_STATUS_3) * 8U;
                    uint16_t loop = MIN(SYS_MAX_BMU_CellNum - offset_id, 8);
    //                    qDebug()<<QString("收到A00通道电流 %1 - %2").arg(offset_id).arg(offset_id+8);

                    for (uint8_t i = 0; i < loop; i++) {
                        if (i + offset_id >= current_vol_num) break;
                        pBmuData->BalIchA00[i + offset_id] = double((CanPacket.u8Data[i] - 100)) / 10.0;
    //                        qDebug()<< i+offset_id << pBmuData->BalIchA00[i + offset_id];
                    };
                }
                break;

                // 0x28-0x2F电池包温度1-32
                case BMSP_MSG_TEMP1_4:
                case BMSP_MSG_TEMP5_8:
                case BMSP_MSG_TEMP9_12:
                case BMSP_MSG_TEMP13_16:
                case BMSP_MSG_TEMP17_20:
                case BMSP_MSG_TEMP21_24:
                case BMSP_MSG_TEMP25_28:
                case BMSP_MSG_TEMP29_32:
                {
                    uint16_t offset_id = (value_type - BMSP_MSG_TEMP1_4) * 4U;
                    uint16_t loop = MIN(SYS_MAX_BMU_PackTNum - offset_id, 4);
                    for (uint8_t i = 0; i < loop; i++) {
                        if (i + offset_id >= current_temp_num) break;
                        pBmuData->Tcell[i + offset_id] = (pu8ToI16(&CanPacket.u8Data[2 * i]) - 500) / 10.0;
                    };
                //qDebug()<<QString("收到A00pack 温度 %1 - %2").arg(offset_id).arg(offset_id+4);
                }
                break;

                // 0x41断线状态
                case BMSP_VALUE_BMU_OW_STATUS:
                    pBmuData->Ubreak = 0;
                    pBmuData->Ubreak |= ((uint64_t)pu8ToU16(&CanPacket.u8Data[0])&0xff)<<0;
                    pBmuData->Ubreak |= ((uint64_t)pu8ToU16(&CanPacket.u8Data[2])&0xff)<<16;
                    pBmuData->Ubreak |= ((uint64_t)pu8ToU16(&CanPacket.u8Data[4])&0xff)<<32;
                    pBmuData->Ubreak |= ((uint64_t)pu8ToU16(&CanPacket.u8Data[6])&0x0f)<<48;
                    //qDebug()<<"收到断线状态";
                break;

                // 0x10-0x1f电池包电压1-64
                case BMSP_MSG_V_CELL1_4:
                case BMSP_MSG_V_CELL5_8:
                case BMSP_MSG_V_CELL9_12:
                case BMSP_MSG_V_CELL13_16:
                case BMSP_MSG_V_CELL17_20:
                case BMSP_MSG_V_CELL21_24:
                case BMSP_MSG_V_CELL25_28:
                case BMSP_MSG_V_CELL29_32:
                case BMSP_MSG_V_CELL33_36:
                case BMSP_MSG_V_CELL37_40:
                case BMSP_MSG_V_CELL41_44:
                case BMSP_MSG_V_CELL45_48:
                case BMSP_MSG_V_CELL49_52:
                case BMSP_MSG_V_CELL53_56:
                case BMSP_MSG_V_CELL57_60:
                case BMSP_MSG_V_CELL61_64:
                {
                    uint16_t offset_id = (value_type - BMSP_MSG_V_CELL1_4) * 4U;
                    uint16_t loop = MIN(SYS_MAX_BMU_CellNum - offset_id, 4);
                    for (uint8_t i = 0; i < loop; i++) {
                        if (i + offset_id >= current_vol_num) break;
                        pBmuData->Ucell[i + offset_id] = pu8ToU16(&CanPacket.u8Data[2 * i]) / 1000.0;
                    };
                //qDebug()<<QString("收到A00pack 电压 %1 - %2").arg(offset_id).arg(offset_id+4);
                }
                break;
            }
        }
    } while (0);
    return CanPacket.idNext;
}
void TestWorker::slotInit(QString serial_no) {
    frmSettings::load_config(cfg);
    memset(&test_data, 0, sizeof(BMU_DATA_T));
    table.clear();
    timecost.start();
    this->sn = serial_no;
    sn_code = sn_check(serial_no);
    if (sn_code.length() == 0) {
        // 序列号警告
        is_error = 1;
        if (is_error) {
            if (cfg.test.snTips) {
                emit showMsg(0, tr("序列号不合格！"));
            } else {
                is_error = 0;
            }
        }
    } else {
        is_error = 0;
    }
    qDebug() << "条码：" << serial_no << ",序列号:" << sn_code.toHex();

    //版本限定
    if(cfg.test.bmuHwVer.startsWith("BMU-KB52SA")&&(!cfg.test.batSimEn)){
        emit showMsg(0, tr("当前版本液冷测试仅支持模拟电池，请启用模拟电池"));
        is_error = 1;
    }

//    if(cfg.test.batSimEn&&batSimRequire){
//        msg_send(tr("当前在模拟电池环境下测试。"),0);
//        if(connect_bat_sim()!= BatSim_Err::BatSim_Err_OK){
//            is_error = 1;
//        }
//    }

    if (open_can() < 0) {
        is_error = 1;
        emit showMsg(0, tr("CAN 接口打开失败！请检查。"));
    }

    while (m_can->GetBufferLen()) {
        qDebug() << "clear...";
        can_message_t msg;
        m_can->Read(msg, 1);
    }

    emit done(T_INIT, is_error);
}
int TestWorker::slotFlash() {
    is_error = 0;
    if (cfg.test.autoFlash) {
        if(cfg.test.flashx2){
            doFlashx2();
        }else{
            if (QFile::exists(cfg.binDir)) {
                if (!FirmwareManager::instance().ReadAndFlash(cfg.test.type, cfg.binDir, cpuids)) {
                    is_error = 1;
                    msg_send(tr("烧录出错!!!"), is_error);
                } else {
                    msg_send(tr("完成，等待启动..."));
                    myHelper::Sleep(2 * 1000);
                }
            } else {
                is_error = 1;
                msg_send(tr("烧录文件不存在!!!"), is_error);
            }
        }
    } else {
    }
    emit done(T_FLASH, is_error);
    return is_error;
}

int TestWorker::slotFlashOnly() {
    is_error = 0;

    if(cfg.test.flashx2){
        doFlashx2();
    }else{
        if (QFile::exists(cfg.binDir)) {
            if (!FirmwareManager::instance().ReadAndFlash(cfg.test.type, cfg.binDir, cpuids)) {
                is_error = 1;
                msg_send(tr("烧录出错!!!"), is_error);
            } else {
                msg_send(tr("完成，等待启动..."));
                myHelper::Sleep(2 * 1000);
            }
        } else {
            is_error = 1;
            msg_send(tr("烧录文件不存在!!!"), is_error);
        }
    }

//    emit done(T_FLASHONLY, is_error);
    return is_error;
}


void TestWorker::doFlashx2(){
    //检查jlink
    if(cfg.jlinkSn2.startsWith(cfg.jlinkSn1)){
        is_error = 1;
        msg_send(tr("未进行烧录，请不要将两块板配置为同一个jlink"), is_error);
    }
    //烧录底板
    if (QFile::exists(cfg.binDir2)) {
        msg_send("--->烧录底板...");
        msg_send(tr("芯片类型:%1,jlink序列号:%2,速率%3k")
                 .arg(cfg.test.type2)
                 .arg(cfg.jlinkSn2)
                 .arg(JLINK_SWD_SPEED));
        if (!FirmwareManager::instance().ReadAndFlash(cfg.test.type2, cfg.binDir2, cpuids2, cfg.jlinkSn2)) {
            is_error = 1;
            msg_send(tr("底板烧录出错!!!\n请检查jlink序列号选择、芯片型号、固件选取和连线后重试"), is_error);
        } else {
            msg_send(tr("底板烧录完成！"));
            myHelper::Sleep(2 * 1000);
        }
    } else {
        is_error = 1;
        msg_send(tr("烧录文件不存在!!!"), is_error);
    }

    //烧录上板
    if(!is_error){
        if (QFile::exists(cfg.binDir)) {
            msg_send("--->烧录上板...");
            msg_send(tr("芯片类型:%1,jlink序列号:%2,速率%3k")
                     .arg(cfg.test.type)
                     .arg(cfg.jlinkSn1)
                     .arg(JLINK_SWD_SPEED));
            if (!FirmwareManager::instance().ReadAndFlash(cfg.test.type, cfg.binDir, cpuids, cfg.jlinkSn1)) {
                is_error = 1;
                msg_send(tr("上板烧录出错!!!\n请检查jlink序列号选择、芯片型号、固件选取和连线后重试"), is_error);
            } else {
                msg_send(tr("上板烧录完成！"));
                myHelper::Sleep(2 * 1000);
            }
        } else {
            is_error = 1;
            msg_send(tr("烧录文件不存在!!!"), is_error);
        }
    }
}

void TestWorker::slotAIcheck() {

    if(cfg.test.batSimEn&&batSimRequire){
        msg_send(tr("当前在模拟电池环境下测试。"),0);
        if(connect_bat_sim()!= BatSim_Err::BatSim_Err_OK){
            is_error = 1;
            // 输出
            emit done(T_EXIT, is_error);
            return;
        }
    }

    if(cfg.test.calibration){
        msg_send(tr("校准开始..."));
        int index = table.size();
        is_error = 0;

        int retryCnt = 10;
        msg_send(tr("等待afe芯片启动和采样稳定，%1s...").arg(retryCnt));
        while(retryCnt-->0){
            // 读取待测板 模拟量数据
            Sleep(1000);
//            memset(&test_data, 0, sizeof(test_data));
//            ReadALL(current_addr, BMSP_VALUE_BATT_CURR, test_data);
        }

//        for(int idx = 0; idx < current_vol_num; idx++){
//            msg_send(tr("液冷板读数，%1-----%2").arg(idx+1).arg(test_data.Ucell[idx]));
//        }

        double stdVolt = double(batSim->voltSet)/1000;
        double testVolt[2] = {3.0,3.6};
        double diff = 0;

        msg_send(tr("配置基准电压 %1V，下发校准指令...").arg(stdVolt),is_error);
        // 校准
//        for(int idx = 0; idx < current_vol_num; idx++){
//            if(!set_52_calibration(current_addr,idx,stdVolt)){
//                is_error = 1;
//                break;
//            }
//        }
        if(!set_52_calibration(current_addr,stdVolt)){
            is_error = 1;
        }

        if(is_error){
            msg_send(tr("校准失败..."),is_error);
            emit done(T_EXIT, is_error);
            return;
        }else{
            // 读取待测板 模拟量数据
            int retryCnt = 5;
            while(retryCnt-->0){
                // 读取待测板 模拟量数据
                Sleep(500);
                memset(&test_data, 0, sizeof(test_data));
                ReadALL(current_addr, BMSP_VALUE_BATT_CURR, test_data);
            }

            double voltAvg = 0;
            for(int idx = 0; idx < current_vol_num; idx++){
                voltAvg += test_data.Ucell[idx];
            }
            voltAvg = voltAvg/current_vol_num;
            if(fabs(voltAvg - stdVolt) > 0.005){
                is_error = 1;
                msg_send(tr("校准失败 校准后回读平均值%1").arg(QString::number(voltAvg,'f',4)),is_error);
                emit done(T_EXIT, is_error);
                return;
            }else{
                msg_send(tr("校准完成 校准后回读平均值%1").arg(QString::number(voltAvg,'f',4)),is_error);
            }

        }

        msg_send(tr("模拟量测试开始..."));

        //电压相关内容测区间内的最高电压和最低电压,包含0则重测校准电压
        for(int testCnt = 0; testCnt<2; testCnt++){

            memset(&bmu2_data, 0, sizeof(bmu2_data));

            for(int idx = 0; idx < current_vol_num; idx++){

                float volt,curr;
                QThread::msleep(50);
                batSim->BatBoxSetVolt(idx+1,int(testVolt[testCnt]*1000));

                int retryCnt = 5;
                while(retryCnt-->0){
                    BatBoxGetVoltAndCurrAndDelay(idx+1,volt,curr,testVolt[testCnt]);
                    if(fabs(testVolt[testCnt]-double(volt))<=0.002){
                        //电压稳定
                        //BatBoxGetVoltAndCurrAndDelay(idx+1,volt,curr,testVolt[testCnt]);
                        bmu2_data.Ucell[idx] = QString::number(volt,'f',4).toDouble();
                        bmu2_data.Udc += bmu2_data.Ucell[idx];
                        //msg_send(tr("正常 retryCnt:%1 id:%2 abs:%3").arg(retryCnt).arg(idx+1).arg(fabs(testVolt[testCnt]-double(volt))),1);
                        break;
                    }
                    msg_send(tr("延迟 retryCnt:%1 id:%2 abs:%3").arg(retryCnt).arg(idx+1).arg(fabs(testVolt[testCnt]-double(volt))));
                    //Sleep(1000);
                }
                if(retryCnt <= 0){
                    is_error = 1;
                    msg_send(tr("电压配置失败，配置为%1V，回读为%2V无法正常进行模拟量测试").arg(testVolt[testCnt]).arg(volt),is_error);
                    emit done(T_AI_CHK, is_error);
                    return;
                }
            }

            msg_send(tr("模拟电池电压配置为：%1mV,回读平均值：%2mV").arg(testVolt[testCnt]*1000).arg(bmu2_data.Udc/current_vol_num));
            msg_send(tr("待测板读取模拟量..."));


            int retryCnt = 5;
            while(retryCnt-->0){
                // 读取待测板 模拟量数据
                Sleep(500);
                memset(&test_data, 0, sizeof(test_data));
                ReadALL(current_addr, BMSP_VALUE_BATT_CURR, test_data);
            }

            // 二者比较是否在合格范围
            diff = fabs(test_data.Udc - bmu2_data.Udc);
            do {
                if ((test_data.Udc < cfg.min_u_cluster) || (test_data.Udc > cfg.max_u_cluster)) {
                    is_error = 1;
                    break;
                }
                if (diff < cfg.diff_u_cluster) {
                    is_error = 0;
                    msg_send(tr("总压合格：%1, %2,差值：%3").arg(test_data.Udc).arg(bmu2_data.Udc).arg(diff));
                } else {
                    is_error = 1;
                    msg_send(tr("总压[异常]：%1, %2,差值：%3").arg(test_data.Udc).arg(bmu2_data.Udc).arg(diff), is_error);
                }
            } while (0);
            table << QString("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td title=%5>%6</td></tr>")
                         .arg(++index)
                         .arg(tr("总电压"))
                         .arg(bmu2_data.Udc)
                         .arg(test_data.Udc)
                         .arg(diff)
                         .arg(is_error ? "FAIL" : "PASS");

            // 电压判定 1.范围合格，2.差值合格
            for (int i = 0; i < current_vol_num; i++) {
                do {
                    if ((test_data.Ucell[i] < cfg.min_u_cell) || (test_data.Ucell[i] > cfg.max_u_cell)) {
                        is_error = 1;
                        msg_send(tr("电压%1[不在范围内]: 待测值%2, 标准值%3")
                                 .arg(i+1, 2, 10, QChar('0'))
                                 .arg(QString::number(test_data.Ucell[i],'f',3))
                                 .arg(QString::number(bmu2_data.Ucell[i],'f',4)), is_error);
                        break;
                    }
                    diff = fabs(test_data.Ucell[i] - bmu2_data.Ucell[i]);
                    if (diff > cfg.diff_u_cell) {
                        is_error = 1;
                        msg_send(tr("电压%1[异常]: 待测值%2, 标准值%3,差值 %4")
                                 .arg(i+1, 2, 10, QChar('0'))
                                 .arg(QString::number(test_data.Ucell[i],'f',3))
                                 .arg(QString::number(bmu2_data.Ucell[i],'f',4))
                                 .arg(QString::number(diff,'f',4)), is_error);
                        break;
                    }
                    msg_send(tr("电压%1合格：待测值%2, 标准值%3,差值 %4")
                             .arg(i+1, 2, 10, QChar('0'))
                             .arg(QString::number(test_data.Ucell[i],'f',3))
                             .arg(QString::number(bmu2_data.Ucell[i],'f',4))
                             .arg(QString::number(diff,'f',4)));
                    is_error = 0;
                } while (0);
                table << QString("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td title=%5>%6</td></tr>")
                             .arg(++index)
                             .arg(tr("%1#电压").arg(i + 1))
                             .arg(QString::number(bmu2_data.Ucell[i],'f',3))
                             .arg(QString::number(test_data.Ucell[i],'f',3))
                             .arg(diff)
                             .arg(is_error ? "FAIL" : "PASS");
            }
        }

        // 温度判定 1.范围合格，2.差值合格
        bmu2_data.Tpole[0] = 25;
        bmu2_data.Tpole[1] = 25;
        for(int idx = 0; idx < current_temp_num; idx++){
            bmu2_data.Tcell[idx] = cfg.bsTempSet;
        }
        for (int i = 0; i < current_temp_num; i++) {
            do {
    //            bmu2_data.Tcell[i] = 25.0f;
                if ((test_data.Tcell[i] < cfg.min_t_cell) || (test_data.Tcell[i] > cfg.max_t_cell)) {
                    is_error = 1;
                    msg_send(tr("温度%1[不在范围内]: 待测值%2, 标准值%3")
                             .arg(i+1, 2, 10, QChar('0'))
                             .arg(QString::number(test_data.Tcell[i],'f',2))
                             .arg(QString::number(bmu2_data.Tcell[i],'f',2)), is_error);
                    break;
                }
                diff = fabs(test_data.Tcell[i] - bmu2_data.Tcell[i]);
                if (diff > cfg.diff_t_cell) {
                    is_error = 1;
                    msg_send(tr("电芯温度%1[异常]: 待测值%2, 标准值%3,差值 %4")
                             .arg(i+1, 2, 10, QChar('0'))
                             .arg(QString::number(test_data.Tcell[i],'f',2))
                             .arg(QString::number(bmu2_data.Tcell[i],'f',2))
                             .arg(QString::number(diff,'f',2)), is_error);
                    break;
                }
                is_error = 0;
                msg_send(tr("电芯温度%1合格：待测值%2, 标准值%3, 差值 %4")
                         .arg(i+1, 2, 10, QChar('0'))
                         .arg(QString::number(test_data.Tcell[i],'f',2))
                         .arg(QString::number(bmu2_data.Tcell[i],'f',2))
                         .arg(QString::number(diff,'f',2)));
            } while (0);
            table << QString("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td title=%5>%6</td></tr>")
                         .arg(++index)
                         .arg(tr("%1#温度").arg(i + 1))
                         .arg(QString::number(bmu2_data.Tcell[i],'f',1))
                         .arg(QString::number(test_data.Tcell[i],'f',1))
                         .arg(diff)
                         .arg(is_error ? "FAIL" : "PASS");
        }
        for (int i = 0; i < 2; i++) {
            do {
                bmu2_data.Tpole[i] = 25.0f;
                diff = fabs(test_data.Tpole[i] - bmu2_data.Tpole[i]);
                if (diff > cfg.diff_t_cell) {
                    is_error = 1;
                    msg_send(tr("极柱温度%1[异常]:%2,%3,差值 %4")
                             .arg(i+1, 2, 10, QChar('0'))
                             .arg(QString::number(test_data.Tpole[i],'f',2))
                             .arg(QString::number(bmu2_data.Tpole[i],'f',2))
                             .arg(QString::number(diff,'f',2)), is_error);
                    break;
                }
                is_error = 0;
                msg_send(tr("极柱温度%1合格:%2,%3,差值 %4")
                         .arg(i+1, 2, 10, QChar('0'))
                         .arg(QString::number(test_data.Tpole[i],'f',2))
                         .arg(QString::number(bmu2_data.Tpole[i],'f',2))
                         .arg(QString::number(diff,'f',2)));
            } while (0);
            table << QString("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td title=%5>%6</td></tr>")
                         .arg(++index)
                         .arg(tr("%1#极柱").arg(i + 1))
                         .arg(QString::number(bmu2_data.Tpole[i],'f',1))
                         .arg(QString::number(test_data.Tpole[i],'f',1))
                         .arg(diff)
                         .arg(is_error ? "FAIL" : "PASS");
        }
        // 输出
        emit done(T_AI_CHK, is_error);
    }else{
        msg_send(tr("模拟量测试开始..."));
        int index = table.size();
        is_error = 0;

        double stdVolt = double(batSim->voltSet)/1000;

        msg_send(tr("配置基准电压 %1V...").arg(stdVolt),is_error);

        for(int idx = 0; idx < current_vol_num; idx++){

            float volt,curr;
            QThread::msleep(50);
            batSim->BatBoxSetVolt(idx+1,int(stdVolt*1000));

            int retryCnt = 5;
            while(retryCnt-->0){
                BatBoxGetVoltAndCurrAndDelay(idx+1,volt,curr,stdVolt);
                if(fabs(stdVolt-double(volt))<=0.002){
                    //电压稳定
                    //BatBoxGetVoltAndCurrAndDelay(idx+1,volt,curr,stdVolt);
                    bmu2_data.Ucell[idx] = QString::number(volt,'f',4).toDouble();
                    bmu2_data.Udc += bmu2_data.Ucell[idx];
                    break;
                }
            }
            if(retryCnt <= 0){
                is_error = 1;
                msg_send(tr("电压配置失败，配置为%1V，回读为%2V无法正常进行模拟量测试").arg(stdVolt).arg(volt),is_error);
                emit done(T_AI_CHK, is_error);
                return;
            }
        }


//

        // 读取待测板 模拟量数据
        memset(&test_data, 0, sizeof(test_data));
        memset(&bmu2_data, 0, sizeof(bmu2_data));
        ReadALL(current_addr, BMSP_VALUE_BATT_CURR, test_data);

        int retryCnt = 100;
        int sleeptime = 100;
        msg_send(tr("等待afe芯片启动和采样稳定，%1s...").arg(retryCnt*sleeptime /1000 ));
        while(retryCnt-->0){
            // 读取待测板 模拟量数据
            Sleep(sleeptime);
            memset(&test_data, 0, sizeof(test_data));
            ReadALL(current_addr, BMSP_VALUE_BATT_CURR, test_data);
        }

        // 读取标准板2 模拟量数据
        if(cfg.test.batSimEn){
            //模拟电池数据代替标准板2
            for(int idx = 0; idx < current_vol_num; idx++){
                float volt = 0;
                float curr = 0;
                BatBoxGetVoltAndCurrAndDelay(idx+1,volt,curr);
                bmu2_data.Ucell[idx] = QString::number(volt,'f',4).toDouble();
                bmu2_data.Udc += bmu2_data.Ucell[idx];
            }

            bmu2_data.Tpole[0] = 25;
            bmu2_data.Tpole[1] = 25;
            for(int idx = 0; idx < current_temp_num; idx++){
                bmu2_data.Tcell[idx] = cfg.bsTempSet;
            }


        }else{
            ReadALL(0x02, BMSP_VALUE_BATT_CURR, bmu2_data);
        }
        // 二者比较是否在合格范围
        double diff = fabs(test_data.Udc - bmu2_data.Udc);
        do {
            if ((test_data.Udc < cfg.min_u_cluster) || (test_data.Udc > cfg.max_u_cluster)) {
                is_error = 1;
                break;
            }
            if (diff < cfg.diff_u_cluster) {
                is_error = 0;
                msg_send(tr("总压合格：%1, %2,差值：%3").arg(test_data.Udc).arg(bmu2_data.Udc).arg(diff));
            } else {
                is_error = 1;
                msg_send(tr("总压[异常]：%1, %2,差值：%3").arg(test_data.Udc).arg(bmu2_data.Udc).arg(diff), is_error);
            }
        } while (0);
        table << QString("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td title=%5>%6</td></tr>")
                     .arg(++index)
                     .arg(tr("总电压"))
                     .arg(bmu2_data.Udc)
                     .arg(test_data.Udc)
                     .arg(diff)
                     .arg(is_error ? "FAIL" : "PASS");

        // 电压判定 1.范围合格，2.差值合格
        for (int i = 0; i < current_vol_num; i++) {
            do {
                if ((test_data.Ucell[i] < cfg.min_u_cell) || (test_data.Ucell[i] > cfg.max_u_cell)) {
                    is_error = 1;
                    msg_send(tr("电压%1[不在范围内]: 待测值%2, 标准值%3").arg(i + 1).arg(test_data.Ucell[i]).arg(bmu2_data.Ucell[i]), is_error);
                    break;
                }
                diff = fabs(test_data.Ucell[i] - bmu2_data.Ucell[i]);
                if (diff > cfg.diff_u_cell) {
                    is_error = 1;
                    msg_send(tr("电压%1[异常]: 待测值%2, 标准值%3,差值 %4").arg(i + 1).arg(test_data.Ucell[i]).arg(bmu2_data.Ucell[i]).arg(diff), is_error);
                    break;
                }
                msg_send(tr("电压%1合格：待测值%2, 标准值%3,差值 %4").arg(i + 1).arg(test_data.Ucell[i]).arg(bmu2_data.Ucell[i]).arg(diff));
                is_error = 0;
            } while (0);
            table << QString("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td title=%5>%6</td></tr>")
                         .arg(++index)
                         .arg(tr("%1#电压").arg(i + 1))
                         .arg(QString::number(bmu2_data.Ucell[i],'f',3))
                         .arg(QString::number(test_data.Ucell[i],'f',3))
                         .arg(diff)
                         .arg(is_error ? "FAIL" : "PASS");
        }
        for (int i = 0; i < current_temp_num; i++) {
            do {
    //            bmu2_data.Tcell[i] = 25.0f;
                if ((test_data.Tcell[i] < cfg.min_t_cell) || (test_data.Tcell[i] > cfg.max_t_cell)) {
                    is_error = 1;
                    msg_send(tr("温度%1[不在范围内]: 待测值%2, 标准值%3").arg(i + 1).arg(test_data.Tcell[i]).arg(bmu2_data.Tcell[i]), is_error);
                    break;
                }
                diff = fabs(test_data.Tcell[i] - bmu2_data.Tcell[i]);
                if (diff > cfg.diff_t_cell) {
                    is_error = 1;
                    msg_send(tr("电芯温度%1[异常]: 待测值%2, 标准值%3,差值 %4").arg(i + 1).arg(test_data.Tcell[i]).arg(bmu2_data.Tcell[i]).arg(diff), is_error);
                    break;
                }
                is_error = 0;
                msg_send(tr("电芯温度%1合格：待测值%2, 标准值%3, 差值 %4").arg(i + 1).arg(test_data.Tcell[i]).arg(bmu2_data.Tcell[i]).arg(diff));
            } while (0);
            table << QString("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td title=%5>%6</td></tr>")
                         .arg(++index)
                         .arg(tr("%1#温度").arg(i + 1))
                         .arg(QString::number(bmu2_data.Tcell[i],'f',1))
                         .arg(QString::number(test_data.Tcell[i],'f',1))
                         .arg(diff)
                         .arg(is_error ? "FAIL" : "PASS");
        }
        for (int i = 0; i < 2; i++) {
            do {
                bmu2_data.Tpole[i] = 25.0f;
                diff = fabs(test_data.Tpole[i] - bmu2_data.Tpole[i]);
                if (diff > cfg.diff_t_cell) {
                    is_error = 1;
                    msg_send(tr("极柱温度%1[异常]:%2,%3,差值 %4").arg(i + 1).arg(test_data.Tpole[i]).arg(bmu2_data.Tpole[i]).arg(diff), is_error);
                    break;
                }
                is_error = 0;
                msg_send(tr("极柱温度%1合格:%2,%3,差值 %4").arg(i + 1).arg(test_data.Tpole[i]).arg(bmu2_data.Tpole[i]).arg(diff));
            } while (0);
            table << QString("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td title=%5>%6</td></tr>")
                         .arg(++index)
                         .arg(tr("%1#极柱").arg(i + 1))
                         .arg(QString::number(bmu2_data.Tpole[i],'f',1))
                         .arg(QString::number(test_data.Tpole[i],'f',1))
                         .arg(diff)
                         .arg(is_error ? "FAIL" : "PASS");
        }
        // 输出
        emit done(T_AI_CHK, is_error);
    }

}
int TestWorker::slotEnvCheck() {
    // 读取版本号
    is_error = 1;
    current_vol_num = cfg.n_cell;
    current_temp_num = cfg.t_cell;
    current_boma = 0;
    current_addr = 0;
    std::vector<board_addr> addrs;
    time_t test_start = time(nullptr) + cfg.test.delayFlash;
    time_t test_timeout = test_start + cfg.test.delayFlash;
    int flag = 0x0;  // 3bit
    msg_send(tr("BMU硬体版本：%1").arg(cfg.test.bmuHwVer));
    do {
        if (time(nullptr) > test_start) {
            get_all_addr(addrs);
            if(cfg.test.batSimEn){
                flag = 0x3;  // 3bit
            }else{
                flag = 0x0;  // 3bit
            }
            for (int i = 0; i < addrs.size(); i++) {
                if (!(flag & 0x01) && (addrs.at(i).addr == 0x01)) {
                    flag |= 0x01;
                }
                if (!(flag & 0x02) && (addrs.at(i).addr == 0x02)) {
                    flag |= 0x02;
                }
                if (((addrs.at(i).addr != 0x01) && (addrs.at(i).addr != 0x02))||cfg.test.batSimEn) {
                    msg_send(tr("待测板指拨:%1,地址：%2").arg(addrs.at(i).boma).arg(addrs.at(i).addr));
                    is_error = 0;
                    current_boma = addrs.at(i).boma;
                    current_addr = addrs.at(i).addr;
                    flag |= 0x04;
                }
            }

            init_boma = current_boma;
            if (flag == 0b111) {
                current_ver = get_version(current_addr);
                msg_send(tr("待测板版本号：%1,指拨：%2").arg(current_ver).arg(init_boma));
                std::vector<uint16_t> values = get_u16_value(current_addr, BMSP_VALUE_VOLTAGE_NUM);
                if (values.size() > 0) {
                    current_vol_num = values.at(0);
                } else {
                    qDebug() << "读取单体数量错误";
                    // is_error = 1;
                }
                values.clear();
                values = get_u16_value(current_addr, BMSP_VALUE_TEMP_NUM);
                if (values.size() > 0) {
                    current_temp_num = values.at(0);
                } else {
                    qDebug() << "读取温度数量错误";
                    //            is_error = 1;
                }
                msg_send(tr("电压数量：%1，温度数量：%2").arg(current_vol_num).arg(current_temp_num));
                break;
            }
        } else {
            _sleep(200);
        }
    } while (!isStop && (time(nullptr) < test_timeout));
    if (flag != 0b111) {
        is_error = 1;
        if (!(flag & 0x01)) {
            msg_send(tr("标准板1不存在"), 1);
        }
        if (!(flag & 0x02)) {
            msg_send(tr("标准板2不存在"), 1);
        }
        if (!(flag & 0x04)) {
            msg_send(tr("待测板不存在"), 1);
        }
    }

    if((cfg.test.bmuHwVer.startsWith("BMU-KB16SA+A00")||cfg.test.bmuHwVer.startsWith("BMU-KB52SA"))
            &&(sn_code.length() != 0)){
        if(!is_error){
            //写条码
            if(a00_Write_Sn(current_addr)){
                msg_send(tr("条码写入成功"), 0);
            }else{
                msg_send(tr("未写入条码"), 1);
            }

        }
    }

    emit done(T_COM_CHK, is_error);
    return is_error;
}
void TestWorker::slotBALANCE_CHK() {

    if(cfg.test.batSimEn&&batSimRequire){
        msg_send(tr("当前在模拟电池环境下测试。"),0);
        if(connect_bat_sim()!= BatSim_Err::BatSim_Err_OK){
            is_error = 1;
            // 输出
            emit done(T_EXIT, is_error);
            return;
        }
    }

    if(cfg.test.bmuHwVer.startsWith("BMU-KB52SA")){
        int index = table.size();
        balCmdList = balSettingDialog::loadBalCmdLis(cfg.balSetDir);
        if(balCmdList->isEmpty()){
            msg_send("加载液冷均衡配置失败，或配置为空",1);
        }

        double test_current[4] = {0};
        //double test_volt[4] = {0};
        QList<double> CountCurList[4];
        QList<double> CheckSelfCurList[4];

        QList<double> CountCurListTemp[4];
        QList<double> CheckSelfCurListTemp[4];

        double CheckCurSlefSum[4];
        double CountCurSum[4];

        double CheckCurSlefAvg[4];
        double CountCurAvg[4];

        int idxErrorFlag[4];
        uint16_t FilterNum = 10;
        //int tmpIdxCnt[4];
        bmu52BalIdx_T idX_t;
        bmu52Baldrc_T drX_t;


        for(int i = 0;i<balCmdList->count();i++){
            idX_t.bits.idxA = QByteArray(balCmdList->at(i)).at(0);
            drX_t.bits.drcA = QByteArray(balCmdList->at(i)).at(1);
            idX_t.bits.idxB = QByteArray(balCmdList->at(i)).at(2);
            drX_t.bits.drcB = QByteArray(balCmdList->at(i)).at(3);
            idX_t.bits.idxC = QByteArray(balCmdList->at(i)).at(4);
            drX_t.bits.drcC = QByteArray(balCmdList->at(i)).at(5);
            idX_t.bits.idxD = QByteArray(balCmdList->at(i)).at(6);
            drX_t.bits.drcD = QByteArray(balCmdList->at(i)).at(7);

            set_52_bal_mode(current_addr, 0x00, idX_t, drX_t);
            Sleep(200);

            msg_send(tr("-->第%1组均衡开启：通道A-%2 %3、通道B-%4 %5、通道C-%6 %7、通道D-%8 %9...")
                     .arg(i+1, 2, 10, QChar('0'))
                     .arg(idX_t.bits.idxA+1,2).arg(drX_t.bits.drcA==1?"放电":"充电")
                     .arg(idX_t.bits.idxB+1,2).arg(drX_t.bits.drcB==1?"放电":"充电")
                     .arg(idX_t.bits.idxC+1,2).arg(drX_t.bits.drcC==1?"放电":"充电")
                     .arg(idX_t.bits.idxD+1,2).arg(drX_t.bits.drcD==1?"放电":"充电"),0);
            QElapsedTimer  tms;
            tms.start();
            int cnt = cfg.cnt_balance;

            do{
                for(int idx = 0; idx < 4; idx++){
                   CountCurList[idx].clear();
                   CheckSelfCurList[idx].clear();
                   CheckCurSlefAvg[idx] = 0;
                   CountCurAvg[idx] = 0;
                   CheckCurSlefSum[idx] = 0;
                   CountCurSum[idx] = 0;
                   idxErrorFlag[idx] = 1;
                }

                time_t test_timeout = time(nullptr) + cfg.test.delayBalance;


                set_52_bal_mode(current_addr, 0x88, idX_t, drX_t);
                while (!isStop && (time(nullptr) < test_timeout)){

                    is_error = 0;
                    float fVolt[4];
                    float fCurrent[4];

                    memset(&test_data, 0, sizeof(test_data));
                    memset(&test_current, 0, sizeof(test_current));

                    // 读取待测板 模拟量数据
                    ReadALL(current_addr, BMSP_VALUE_BATT_CURR, test_data);
                    if(test_data.BalI52[0]==0
                     &&test_data.BalI52[1]==0
                     &&test_data.BalI52[2]==0
                     &&test_data.BalI52[3]==0){
                        //无效读取
                        continue;
                    }

                    for(int idx = 0; idx < 4; idx++){

                        if(idxErrorFlag[idx] == 0){
                            continue;
                        }
                        int chId = (1 + idx*13 + ((idX_t.word>>(idx*4))&0x0f));
                        int chgMd  = (drX_t.bytes>>(idx*2))&0x03;
                        int retryCnt = 5;
                        while(retryCnt-->0){
                            //读模拟电池电流
                            if((BatBoxGetVoltAndCurrAndDelay(chId , fVolt[idx], fCurrent[idx]))
                                    && fabs(fCurrent[idx])>=0.2){
                                break;
                            }
                        }
                        if(retryCnt <= 0){
                            is_error = 1;
                            msg_send(tr("读取模拟电池电流失败-->通道%1,测量电流 %2,自检电流：%3")
                                                                 .arg(chId)
                                                                 .arg(QString::number(fCurrent[idx]/1000,'f',2).toDouble())
                                                                 .arg(test_data.BalI52[idx]),1);
                            emit done(T_EXIT, is_error);
                            return;
                        }


                        test_current[idx] = QString::number(fCurrent[idx]/1000,'f',2).toDouble();
//                        msg_send(tr("-->通道%1,测量电流 %2,自检电流：%3")
//                                     .arg(chId)
//                                     .arg(test_current[idx])
//                                     .arg(test_data.BalI52[idx]),0);

                        if (fabs(test_data.BalI52[idx]) > 0.5
                         && fabs(test_current[idx]) > 0.5
                         && fabs(test_data.BalI52[idx]) < 5
                         && fabs(test_current[idx]) < 5) {

                            CountCurList[idx].append(test_current[idx]);
                            CheckSelfCurList[idx].append(test_data.BalI52[idx]);

                            if (CountCurList[idx].count() >= FilterNum) {
                                std::sort(CountCurList[idx].begin(), CountCurList[idx].end());
                                std::sort(CheckSelfCurList[idx].begin(), CheckSelfCurList[idx].end());

                                CheckCurSlefSum[idx] = 0;
                                CountCurSum[idx] = 0;

                                for (int i = 0; i < (FilterNum/2); ++i) {
                                    CountCurSum[idx] += CountCurList[idx][i + (FilterNum/4)];
                                    CheckCurSlefSum[idx] += CheckSelfCurList[idx][i + (FilterNum/4)];
                                }

                                CheckCurSlefAvg[idx] = CheckCurSlefSum[idx] / (FilterNum/2);
                                CountCurAvg[idx] = CountCurSum[idx] / (FilterNum/2);

                                idxErrorFlag[idx] = 0;

                                if (0x01 == chgMd) {
                                    // 放电
                                    if ((CountCurAvg[idx] < cfg.min_balance_i) || (CountCurAvg[idx] > (cfg.max_balance_i))) {
                                        //qDebug() << (QString("通道%1 充电均衡[异常],测量电流 %2").arg(chId).arg(CountCurAvg[idx]));
                                        idxErrorFlag[idx] = 1;
                                    }
                                    // 待测板本身检测 均衡通道为1,均衡电流>3A;
                                    if (CheckCurSlefAvg[idx] < cfg.min_balance_i) {
                                        //qDebug() << (QString("通道%1 充电均衡自检[异常],自检电流 %2").arg(chId).arg(CheckCurSlefAvg[idx]));
                                        idxErrorFlag[idx] = 1;
                                    }
                                }else if (0x02 == chgMd){
                                    // 充电
                                    if ((CountCurAvg[idx] > -cfg.min_balance_i) || (CountCurAvg[idx] < (-cfg.max_balance_i))) {
                                        //qDebug() << (QString("通道%1 放电均衡[异常],测量电流 %2").arg(chId).arg(CountCurAvg[idx]));
                                        idxErrorFlag[idx] = 1;
                                    }
                                    // 待测板本身检测 均衡通道为1,均衡电流>3A;
                                    if (CheckCurSlefAvg[idx] > -cfg.min_balance_i) {
                                        //qDebug() << (QString("通道%1 充电均衡自检[异常],自检电流 %2").arg(chId).arg(CheckCurSlefAvg[idx]));
                                        idxErrorFlag[idx] = 1;
                                    }
                                }


                                if(idxErrorFlag[idx]){
                                    qDebug() << QString("通道%1").arg (chId);
                                    qDebug() << "计算电流_40" << CountCurList[idx];
                                    qDebug() << "自检电流_40" << CheckSelfCurList[idx];
                                }else{
                                    qDebug() << (QString("---------通道%1 充电均衡[合格]").arg(chId));
                                }

                                CountCurList[idx].clear();
                                CheckSelfCurList[idx].clear();
                            }

                        }else{
//                            msg_send(tr("------通道%1,测量电流 %2,自检电流：%3")
//                                         .arg(chId)
//                                         .arg(test_current[idx])
//                                         .arg(test_data.BalI52[idx]),0);
                        }
                        is_error |= idxErrorFlag[idx];
                    }
                    if (is_error == 0) break;


                }
            } while (--cnt);

            for(int idx = 0; idx < 4; idx++){

                int chId = (1 + idx*13 + ((idX_t.word>>(idx*4))&0x0f));
                int chgMd  = (drX_t.bytes>>(idx*2))&0x03;
                msg_send(tr("通道%1 %2均衡%3,测量电流 %4A,自检电流：%5A")
                             .arg(chId, 2, 10, QChar('0'))
                             .arg((chgMd == 0x01 ? tr("放电") : tr("充电")))
                             .arg((idxErrorFlag[idx] ? tr("[异常]") : tr("合格")))
                             .arg(QString::number(CountCurAvg[idx],'f',4))
                             .arg(QString::number(CheckCurSlefAvg[idx],'f',2)),idxErrorFlag[idx]);


                table << QString("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td>%5</td></tr>")
                             .arg(++index)
                             .arg(tr("%1#%2均衡").arg(chId).arg((chgMd == 0x01 ? tr("放电") : tr("充电"))))
                             .arg(QString::number(CountCurAvg[idx],'f',3))
                             .arg(QString::number(CheckCurSlefAvg[idx],'f',3))
                             .arg(idxErrorFlag[idx] ? "FAIL" : "PASS");
            }
            msg_send(tr("第%1组均衡测试结束，%2,耗时%3ms<--")
                         .arg(i+1, 2, 10, QChar('0'))
                         .arg((is_error ? tr("[异常]") : tr("合格")))
                         .arg(tms.elapsed())
                     ,is_error);


            if (isStop) break;
        }
        set_52_bal_mode(current_addr, 0x00, idX_t, drX_t);



    }else if(cfg.test.bmuHwVer.startsWith("BMU-KB16SA+A00")){
        int index = table.size();
        QList<double> CountCurList[16];
        QList<double> CheckSelfCurList[16];

        QList<double> CountCurListTemp[16];
        QList<double> CheckSelfCurListTemp[16];

        double CheckCurSlefSum[16];
        double CountCurSum[16];

        double CheckCurSlefAvg[16];
        double CountCurAvg[16];

        uint16_t FilterNum = 10;

        int idxErrorFlag[16];

        uint16_t oddCh  = 0x5555;
        uint16_t eveCh  = 0xAAAA;
        uint16_t testCh = 0x0000;

        for(int i = 0; i < 2; i++){
            if(i == 0){
                testCh = oddCh;//测试奇数通道
                msg_send(tr("通道：1、3、5、7、9、11、13、15  奇数通道，并充均衡测试开始..."));
            }
            else if(i == 1){
                testCh = eveCh;//测试偶数通道
                msg_send(tr("通道：2、4、6、8、10、12、14、16 偶数通道，并充均衡测试开始..."));
            }
            else{
                qDebug()<<"不正常";
            }
            time_t test_timeout = time(nullptr) + cfg.test.delayBalance;

            int cnt = cfg.cnt_balance;
            double test_current[16] = {0};

            do {
                qDebug()<<QString("第 %1 次均衡测试开始===").arg(cfg.cnt_balance+1-cnt);
                for(int idx = 0; idx < 16; idx++){
                   CountCurList[idx].clear();
                   CheckSelfCurList[idx].clear();
                   CheckCurSlefAvg[idx] = 0;
                   CountCurAvg[idx] = 0;
                   CheckCurSlefSum[idx] = 0;
                   CountCurSum[idx] = 0;
                   idxErrorFlag[idx] = 1;
                }



                test_timeout = time(nullptr) + cfg.test.delayBalance;

                set_A00_bal_mode(current_addr,testCh,0x88,1U);

                do {

                    is_error = 0;
                    memset(&test_data, 0, sizeof(test_data));
                    memset(&bmu1_data, 0, sizeof(bmu1_data));
                    memset(&bmu2_data, 0, sizeof(bmu2_data));
                    // 读取待测板 模拟量数据
                    ReadALL(current_addr, BMSP_VALUE_BATT_CURR, test_data);
                    // 读取标准板1 模拟量数据
                    ReadALL(0x01, BMSP_VALUE_BATT_CURR, bmu1_data);
                    // 读取标准板2 模拟量数据
                    ReadALL(0x02, BMSP_VALUE_BATT_CURR, bmu2_data);

                    QThread::msleep(50);

                    //qDebug()<<QString("---------------第 %1 组数据：").arg(CountCurList[i].count());
                    for(int idx = i; idx < current_vol_num; idx+=2){
                        if(idxErrorFlag[idx] == 0){
                            continue;
                        }
                        int chId = (1 + idx);
                        if(cfg.test.batSimEn){
                            float fVolt = 0;
                            float fCurrent = 0;
                            //读模拟电池电流
                            BatBoxGetVoltAndCurrAndDelay(chId , fVolt, fCurrent);
                            test_current[idx] = QString::number(fCurrent/1000,'f',2).toDouble();
                        }else{
                            test_current[idx] = (bmu2_data.Ucell[idx] - bmu1_data.Ucell[idx]) * 1000 / (cfg.test.resFixValue);
                        }

                        //qDebug()<<bmu2_data.Ucell[idx] << "-" << bmu1_data.Ucell[idx] << "/" << cfg.test.resFixValue;
                        //qDebug()<< idx+1 <<" 测量电流 = "<<test_current[idx] <<" 自检电流 = "<<test_data.BalIchA00[idx];
                        if (test_data.BalIchA00[idx] > 0.5 && test_current[idx] > 0.5 && test_data.BalIchA00[idx] < 5 && test_current[idx] < 5) {
                            CountCurList[idx].append(test_current[idx]);
                            CheckSelfCurList[idx].append(test_data.BalIchA00[idx]);

                            if (CountCurList[idx].count() >= FilterNum) {
                                std::sort(CountCurList[idx].begin(), CountCurList[idx].end());
                                std::sort(CheckSelfCurList[idx].begin(), CheckSelfCurList[idx].end());

                                CheckCurSlefSum[idx] = 0;
                                CountCurSum[idx] = 0;

                                for (int i = 0; i < (FilterNum/2); ++i) {
                                    CountCurSum[idx] += CountCurList[idx][i + (FilterNum/4)];
                                    CheckCurSlefSum[idx] += CheckSelfCurList[idx][i + (FilterNum/4)];
                                }

                                CheckCurSlefAvg[idx] = CheckCurSlefSum[idx] / (FilterNum/2);
                                CountCurAvg[idx] = CountCurSum[idx] / (FilterNum/2);


                                qDebug() << " 平均计算电流" << CountCurAvg[idx] << "  平均自检电流" << CheckCurSlefAvg[idx];

                                idxErrorFlag[idx] = 0;
                                // 充电
                                if ((CountCurAvg[idx] < cfg.min_balance_i) || (CountCurAvg[idx] > (cfg.max_balance_i))) {
                                    qDebug() << (QString("通道%1 充电均衡[异常],测量电流 %2").arg(idx + 1).arg(CountCurAvg[idx]));
                                    idxErrorFlag[idx] = 1;
                                }
                                // 待测板本身检测 均衡通道为1,均衡电流>3A;
                                if (CheckCurSlefAvg[idx] < cfg.min_balance_i) {
                                    qDebug() << (QString("通道%1 充电均衡自检[异常],自检电流 %2").arg(idx + 1).arg(CheckCurSlefAvg[idx]));
                                    idxErrorFlag[idx] = 1;
                                }

                                if(idxErrorFlag[idx]){
                                    qDebug() << QString("通道%1").arg (idx+1);
                                    qDebug() << "计算电流_40" << CountCurList[idx];
                                    qDebug() << "自检电流_40" << CheckSelfCurList[idx];
                                }else{
                                    qDebug() << (QString("---------通道%1 充电均衡[合格]").arg(idx + 1));
                                }


                                CountCurList[idx].clear();
                                CheckSelfCurList[idx].clear();
                            }

                        }
                        is_error |= idxErrorFlag[idx];
                    }
                    if (is_error == 0) break;


                } while (!isStop && (time(nullptr) < test_timeout));
                set_A00_bal_mode(current_addr,testCh,0x00,1U);

                qDebug()<<tr("============该轮测试总结果：%1==========").arg((is_error ? tr("[异常]") : tr("合格")));
                // 中断
                if (isStop) break;
                // 成功则不再尝试
                if (is_error == 0) break;

            } while (--cnt);

            for(int idx = i; idx < current_vol_num; idx+=2){
                msg_send(tr("通道%1 %2均衡%3,测量电流 %4,自检电流：%5")
                             .arg(i+1, 2, 10, QChar('0'))
                             .arg("充电")
                             .arg((idxErrorFlag[idx] ? tr("[异常]") : tr("合格")))
                             .arg(QString::number(CountCurAvg[idx],'f',4))
                             .arg(QString::number(CheckCurSlefAvg[idx],'f',2))
                         ,idxErrorFlag[idx]);
                table << QString("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td>%5</td></tr>")
                             .arg(++index)
                             .arg(tr("%1#%2均衡").arg(idx + 1).arg("充电"))
                             .arg(QString::number(CountCurAvg[idx],'f',3))
                             .arg(QString::number(CheckCurSlefAvg[idx],'f',3))
                             .arg(idxErrorFlag[idx] ? "FAIL" : "PASS");
            }

            msg_send(tr("%1通道 并充均衡测试结果:%2")
                         .arg(i==0?tr("奇数") : tr("偶数"))
                         .arg(is_error ? tr("[异常]") : tr("合格"))
                     ,is_error);


            set_A00_bal_mode(current_addr,testCh,0x00,1U);
            if (isStop) break;
        }
    }else{
        is_error = 1;
        int index = table.size();
        QList<double> CountCurList;
        QList<double> CheckSelfCurList;

        QList<double> CountCurListTemp;
        QList<double> CheckSelfCurListTemp;

        double CheckCurSlefSum = 0;
        double CountCurSum = 0;

        double CheckCurSlefAvg = 0;
        double CountCurAvg = 0;

        uint16_t FilterNum = 10;
        // 发送均衡指令 -> 读取标准板1 模拟量数据 -> 读取标准板2 模拟量数据 -> 二者电压比较是否在合格范围
        for (int i = 0; i < current_vol_num * 2; i++) {
            time_t test_timeout = time(nullptr) + cfg.test.delayBalance;
            std::vector<uint16_t> cmd;
            uint8_t test_index = i / 2;

            uint8_t charge_mode = (i % 2) ? 1 : 2;  // 1:放 2:充

            msg_send(tr("通道%1 %2均衡测试开始...").arg(test_index + 1).arg(charge_mode == 1 ? tr("放电") : tr("充电")));
            int cnt = cfg.cnt_balance;
            double test_current = 0;

            do {
                qDebug() << "cnt" << cnt;

                test_current = 0;

                CountCurList.clear();
                CheckSelfCurList.clear();

                CheckCurSlefAvg = 0;
                CountCurAvg = 0;

                test_timeout = time(nullptr) + cfg.test.delayBalance;
                is_error = 1;
                cmd.clear();
                cmd.push_back(uint16_t(0xAA55));
                cmd.push_back(uint16_t(0));
                cmd.push_back(uint16_t(0));
                set1_u16_value(current_addr, BMSP_VALUE_BALANCE_CLEAR, cmd, 0);

                cmd.clear();
                cmd.push_back(uint16_t(0x8800 | current_addr));
                cmd.push_back(uint16_t(test_index << 8) | charge_mode);
                cmd.push_back((uint16_t(cfg.set_balance_i) << 8) | 0x0A);
                set1_u16_value(current_addr, BMSP_VALUE_BALANCE_MODE_SETUP, cmd, 0);

                do {
                    memset(&test_data, 0, sizeof(test_data));
                    memset(&bmu1_data, 0, sizeof(bmu1_data));
                    memset(&bmu2_data, 0, sizeof(bmu2_data));
                    // 读取待测板 模拟量数据
                    ReadALL(current_addr, BMSP_VALUE_BATT_CURR, test_data);
                    // 读取标准板1 模拟量数据
                    ReadALL(0x01, BMSP_VALUE_BATT_CURR, bmu1_data);
                    // 读取标准板2 模拟量数据
                    ReadALL(0x02, BMSP_VALUE_BATT_CURR, bmu2_data);

                    QThread::msleep(50);

                    // 电流检测，1-2，充电为正,线阻40mΩ
                    // test_current = (bmu2_data.Ucell[test_index] - bmu1_data.Ucell[test_index]) * 1000 / (fixResValue);
                    // test_current = (bmu2_data.Ucell[test_index] - bmu1_data.Ucell[test_index]) * 1000 / (48.5);
                    test_current = (bmu2_data.Ucell[test_index] - bmu1_data.Ucell[test_index]) * 1000 / (cfg.test.resFixValue);

                    if (fabs(test_data.BalanceIa) > 0.5 && fabs(test_current) > 0.5 && fabs(test_data.BalanceIa) < 5 && fabs(test_current) < 5) {
                        CountCurList.append(test_current);
                        CheckSelfCurList.append(test_data.BalanceIa);

                        if (CountCurList.count() >= FilterNum) {
                            std::sort(CountCurList.begin(), CountCurList.end());
                            std::sort(CheckSelfCurList.begin(), CheckSelfCurList.end());

                            CountCurListTemp.clear();
                            CheckSelfCurListTemp.clear();

                            CheckCurSlefSum = 0;
                            CountCurSum = 0;

                            for (int i = 0; i < (FilterNum/2); ++i) {
                                CountCurListTemp.append(CountCurList[i + (FilterNum/4)]);
                                CheckSelfCurListTemp.append(CheckSelfCurList[i + (FilterNum/4)]);

                                CountCurSum += CountCurList[i + (FilterNum/4)];
                                CheckCurSlefSum += CheckSelfCurList[i + (FilterNum/4)];
                            }

                            qDebug() << "计算电流_40" << CountCurList;
                            qDebug() << "自检电流_40" << CheckSelfCurList;

                            qDebug() << "计算电流_20" << CountCurListTemp;
                            qDebug() << "自检电流_20" << CheckSelfCurListTemp;

                            CountCurList.clear();
                            CheckSelfCurList.clear();

                            CheckCurSlefAvg = CheckCurSlefSum / (FilterNum/2);
                            CountCurAvg = CountCurSum / (FilterNum/2);
                        } else {
                            continue;
                        }

                    } else {
                        continue;
                    }

                    qDebug() << " 平均计算电流" << CountCurAvg << "  平均自检电流" << CheckCurSlefAvg;

                    if (1 == charge_mode) {
                        // 放电,上限不超过下限2A
                        if ((CountCurAvg > -cfg.min_balance_i) || (CountCurAvg < -(cfg.max_balance_i))) {
                            qDebug() << (QString("通道%1 放电均衡[异常],测量电流 %2").arg(test_index + 1).arg(CountCurAvg));
                            is_error = 1;
                            continue;
                        }
                        // 待测板本身检测 均衡通道为1,均衡电流>3A;
                        if ((1 != test_data.BalanceNdischg) || (CheckCurSlefAvg > -cfg.min_balance_i)) {
                            qDebug() << (QString("通道%1 放电均衡自检[异常],自检电流 %2").arg(test_index + 1).arg(CheckCurSlefAvg));
                            is_error = 1;
                            continue;
                        }
                        is_error = 0;
                        break;
                    } else {
                        // 充电
                        if ((CountCurAvg < cfg.min_balance_i) || (CountCurAvg > (cfg.max_balance_i))) {
                            qDebug() << (QString("通道%1 充电均衡[异常],测量电流 %2").arg(test_index + 1).arg(CountCurAvg));
                            is_error = 1;
                            continue;
                        }
                        // 待测板本身检测 均衡通道为1,均衡电流>3A;
                        if ((1 != test_data.BalanceNchg) || (CheckCurSlefAvg < cfg.min_balance_i)) {
                            qDebug() << (QString("通道%1 充电均衡自检[异常],自检电流 %2").arg(test_index + 1).arg(CheckCurSlefAvg));
                            is_error = 1;
                            continue;
                        }
                        is_error = 0;
                        break;
                    }

                } while (!isStop && (time(nullptr) < test_timeout));

                cmd.clear();
                cmd.push_back(uint16_t(0xAA55));
                cmd.push_back(uint16_t(0));
                cmd.push_back(uint16_t(0));
                set1_u16_value(current_addr, BMSP_VALUE_BALANCE_CLEAR, cmd, 0);

                // 中断
                if (isStop) break;
                // 成功则不再尝试
                if (is_error == 0) break;
            } while (--cnt);
            msg_send(tr("通道%1 %2均衡%3,测量电流 %4,自检电流：%5")
                         .arg(test_index + 1)
                         .arg((1 == charge_mode) ? tr("放电") : tr("充电"))
                         .arg((is_error ? tr("[异常]") : tr("合格")))
                         .arg(CountCurAvg)
                         .arg(CheckCurSlefAvg),
                     is_error);
            table << QString("<tr><td>%1</td><td>%2</td><td>-</td><td>%3</td><td>%4</td></tr>")
                         .arg(++index)
                         .arg(tr("%1#%2均衡").arg(test_index + 1).arg(((1 == charge_mode) ? tr("放电") : tr("充电"))))
                         //                     .arg(test_current)
                         .arg(QString::number(CheckCurSlefAvg,'f',3))
                         .arg(is_error ? "FAIL" : "PASS");
            cmd.clear();
            cmd.push_back(uint16_t(0x0000 | current_addr));
            cmd.push_back(0);
            cmd.push_back(0);
            set1_u16_value(current_addr, BMSP_VALUE_BALANCE_MODE_SETUP, cmd, 0);
            if (isStop) break;
        }

    }

    // 输出
    emit done(T_BALANCE_CHK, is_error);
}

void TestWorker::slotBOMA_CHK() {
    //
    if(cfg.test.bmuHwVer.startsWith("BMU-KB52SA")){
        is_error = 0;
        emit done(T_BOMA_CHK, is_error);
        return;
    }

    int index = table.size();
    uint8_t target_boma = (~init_boma) & 0x1F;
    qDebug() << "目标指拨：" << QString::number(target_boma, 16);
    const int wait = cfg.test.delayAct;
    time_t test_timeout = time(nullptr) + wait;

    std::vector<board_addr> addrs;
    this->is_boma_ok = false;
    is_error = 1;
    msg_send(tr("指拨测试启动..."));
    msg_send(tr("目标指拨:%1").arg(target_boma));
    emit update_data(0, this->current_boma, wait);
    do {
        addrs.clear();
        get_all_addr(addrs);
        for (int i = 0; i < addrs.size(); i++) {
            if ((0x01 != addrs.at(i).boma) && (0x02 != addrs.at(i).boma)) {
                this->current_boma = addrs.at(i).boma;
            }
        }
        emit update_data(1, this->current_boma, test_timeout - time(nullptr));
        if (this->current_boma == target_boma) {
            this->is_boma_ok = true;
            is_error = 0;
            break;
        }
    } while (!isStop && (time(nullptr) < test_timeout));
    emit update_data(2, this->current_boma, 0);
    msg_send(tr("实际指拨：%2,测试结果：%3").arg(current_boma).arg(is_boma_ok ? tr("成功") : tr("失败")), is_error);
    table << QString("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td>%5</td></tr>")
                 .arg(++index)
                 .arg(tr("指拨测试"))
                 .arg(current_boma)
                 .arg(init_boma)
                 .arg(is_error ? "FAIL" : "PASS");
    emit done(T_BOMA_CHK, is_error);
}
void TestWorker::slotIO_CHK() {
    if(cfg.test.bmuHwVer.startsWith("BMU-KB52SA")){
        int index = table.size();
        memset(&test_data, 0, sizeof(test_data));
        ReadALL(current_addr, BMSP_VALUE_BATT_CURR, test_data);
        init_status = (test_data.Status >> 2) & 0x3;

        uint8_t target_status = (~init_status) & 0x3;
        qDebug() << tr("init_status %1 test_data.Status %2 target_status %3").arg(init_status, 2, 16).arg(test_data.Status, 4, 16).arg(target_status, 2, 16);
        // qDebug() << "目标状态：" << QString::number(target_status, 16);
        const int wait = cfg.test.delayAct;
        time_t test_timeout = time(nullptr) + wait;

        is_error = 1;
        msg_send(tr("IO测试启动..."));
        msg_send(tr("当前IO状态:%1 ,目标状态:%2").arg(init_status).arg(target_status));
        emit update_data(3, this->init_status, wait);
        do {
            if ((init_status & 0b10) != 0b10) {  // ADDR OUT 当前为L
                set_52_Addr_Out_ctrl(current_addr, true, 1);
//                msg_send(tr("控制ADDR OUT输出H"));
            } else {  // ADDR OUT 当前为H
                set_52_Addr_Out_ctrl(current_addr, false, 1);
//                msg_send(tr("控制ADDR OUT输出L"));
            }
            // 读取待测板 模拟量数据
            memset(&test_data, 0, sizeof(test_data));
            ReadALL(current_addr, BMSP_VALUE_BATT_CURR, test_data);

            this->current_status = (test_data.Status >> 2) & 0x3;
            // qDebug()<< tr("current_status %1 test_data.Status %2").arg(current_status,4,16).arg(test_data.Status,4,16);

            emit update_data(4, this->current_status, test_timeout - time(nullptr));
            // qDebug()<< tr("current_status %1 test_data.Status %2").arg(current_status,4,16).arg(test_data.Status,4,16);
            if (this->current_status == target_status) {
                is_error = 0;
                break;
            }
        } while (!isStop && (time(nullptr) < test_timeout));
        emit update_data(5, this->current_status, 0);
        msg_send(tr("当前IO状态：%2,测试结果：%3").arg(current_status).arg(is_error ? tr("失败") : tr("成功")), is_error);
        table << QString("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td>%5</td></tr>")
                     .arg(++index)
                     .arg(tr("IO测试"))
                     .arg(current_status)
                     .arg(init_status)
                     .arg(is_error ? "FAIL" : "PASS");
        emit done(T_IO_CHK, is_error);


    }else if (cfg.test.bmuHwVer.startsWith("BMU-KB16SA+A00")) {
        /* 改用 风扇输出PWM控制气溶胶DI口
         * 1.读取当前状态
         * 2.控制风扇开启，读取状态
         * 3.控制风扇关闭，读取状态
         */
        int index = table.size();
        memset(&test_data, 0, sizeof(test_data));
        ReadALL(current_addr, BMSP_VALUE_BATT_CURR, test_data);
        init_status = (test_data.Status >> 2) & 0x3;
        if(init_status != 0x0&&init_status != 0x3)
        {
            msg_send(tr("IO状态初始化..."));
            set_A00_fan_ctrl(current_addr,0x55,1);
            memset(&test_data, 0, sizeof(test_data));
            Sleep(100);
            ReadALL(current_addr, BMSP_VALUE_BATT_CURR, test_data);

        }
        msg_send(tr("IO状态初始化成功"));
        init_status = (test_data.Status >> 2) & 0x3;
        uint8_t target_status = (~init_status) & 0x3;
        qDebug() << tr("init_status %1 test_data.Status %2 target_status %3").arg(init_status, 2, 16).arg(test_data.Status, 4, 16).arg(target_status, 2, 16);
        // qDebug() << "目标状态：" << QString::number(target_status, 16);
        const int wait = cfg.test.delayAct;
        time_t test_timeout = time(nullptr) + wait;

        is_error = 1;
        msg_send(tr("IO测试启动..."));
        msg_send(tr("当前IO状态:%1 ,目标状态:%2").arg(init_status).arg(target_status));
        emit update_data(3, this->init_status, wait);
        do {
            if ((init_status & 0b10) == 0b10) {  // 风扇已开启
                set_A00_fan_ctrl(current_addr,0x44,1);
            } else {  // 风扇已关闭
                set_A00_fan_ctrl(current_addr,0x55,1);
            }
            // 读取待测板 模拟量数据
            memset(&test_data, 0, sizeof(test_data));
            ReadALL(current_addr, BMSP_VALUE_BATT_CURR, test_data);

            this->current_status = (test_data.Status >> 2) & 0x3;
            // qDebug()<< tr("current_status %1 test_data.Status %2").arg(current_status,4,16).arg(test_data.Status,4,16);

            emit update_data(4, this->current_status, test_timeout - time(nullptr));
            // qDebug()<< tr("current_status %1 test_data.Status %2").arg(current_status,4,16).arg(test_data.Status,4,16);
            if (this->current_status == target_status) {
                is_error = 0;
                break;
            }
        } while (!isStop && (time(nullptr) < test_timeout));
        emit update_data(5, this->current_status, 0);
        msg_send(tr("当前IO状态：%2,测试结果：%3").arg(current_status).arg(is_error ? tr("失败") : tr("成功")), is_error);
        table << QString("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td>%5</td></tr>")
                     .arg(++index)
                     .arg(tr("IO测试"))
                     .arg(current_status)
                     .arg(init_status)
                     .arg(is_error ? "FAIL" : "PASS");
        emit done(T_IO_CHK, is_error);


    }else if (cfg.test.bmuHwVer.startsWith("BMU4")) {
        /* 改用 风扇输出DO控制气溶胶DI口
         * 1.读取当前状态
         * 2.控制风扇开启，读取状态
         * 3.控制风扇关闭，读取状态
         */
        int index = table.size();
        // memset(&test_data, 0, sizeof(test_data));
        // ReadALL(current_addr, BMSP_VALUE_BATT_CURR, test_data);
        init_status = (test_data.Status >> 2) & 0x3;
        uint8_t target_status = (~init_status) & 0x3;
        qDebug() << tr("init_status %1 test_data.Status %2 target_status %3").arg(init_status, 2, 16).arg(test_data.Status, 4, 16).arg(target_status, 2, 16);
        // qDebug() << "目标状态：" << QString::number(target_status, 16);
        const int wait = cfg.test.delayAct;
        time_t test_timeout = time(nullptr) + wait;

        is_error = 1;
        msg_send(tr("IO测试启动..."));
        msg_send(tr("当前IO状态:%1 ,目标状态:%2").arg(init_status).arg(target_status));
        emit update_data(3, this->init_status, wait);
        do {
            if ((init_status & 0b10) == 0b10) {  // 风扇已开启
                std::vector<uint16_t> cmd;
                cmd.clear();
                cmd.push_back(uint16_t(0x0));
                cmd.push_back(uint16_t(0x44));
                cmd.push_back(uint16_t(0));
                set_u16_value(current_addr, (BMSP_MSGTYPE_BYTE_GET << 12) | BMSP_VALUE_BATT_CURR, cmd, 1);
            } else {  // 风扇已关闭
                std::vector<uint16_t> cmd;
                cmd.clear();
                cmd.push_back(uint16_t(0x0));
                cmd.push_back(uint16_t(0x55));
                cmd.push_back(uint16_t(100));
                set_u16_value(current_addr, (BMSP_MSGTYPE_BYTE_GET << 12) | BMSP_VALUE_BATT_CURR, cmd, 1);
            }
            // 读取待测板 模拟量数据
            memset(&test_data, 0, sizeof(test_data));
            ReadALL(current_addr, BMSP_VALUE_BATT_CURR, test_data);

            this->current_status = (test_data.Status >> 2) & 0x3;
            // qDebug()<< tr("current_status %1 test_data.Status %2").arg(current_status,4,16).arg(test_data.Status,4,16);

            emit update_data(4, this->current_status, test_timeout - time(nullptr));
            // qDebug()<< tr("current_status %1 test_data.Status %2").arg(current_status,4,16).arg(test_data.Status,4,16);
            if (this->current_status == target_status) {
                is_error = 0;
                break;
            }
        } while (!isStop && (time(nullptr) < test_timeout));
        emit update_data(5, this->current_status, 0);
        msg_send(tr("当前IO状态：%2,测试结果：%3").arg(current_status).arg(is_error ? tr("失败") : tr("成功")), is_error);
        table << QString("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td>%5</td></tr>")
                     .arg(++index)
                     .arg(tr("IO测试"))
                     .arg(current_status)
                     .arg(init_status)
                     .arg(is_error ? "FAIL" : "PASS");
        emit done(T_IO_CHK, is_error);
    } else {
        int index = table.size();
        init_status = (test_data.Status >> 2) & 0x3;
        uint8_t target_status = (~init_status) & 0x3;
        qDebug() << "目标状态：" << QString::number(target_status, 16);
        const int wait = cfg.test.delayAct;
        time_t test_timeout = time(nullptr) + wait;

        is_error = 1;
        msg_send(tr("IO测试启动..."));
        msg_send(tr("目标状态:%1").arg(target_status));
        emit update_data(3, this->init_status, wait);
        do {
            // 读取待测板 模拟量数据
            memset(&test_data, 0, sizeof(test_data));
            ReadALL(current_addr, BMSP_VALUE_BATT_CURR, test_data);

            this->current_status = (test_data.Status >> 2) & 0x3;

            emit update_data(4, this->current_status, test_timeout - time(nullptr));
            if (this->current_status == target_status) {
                is_error = 0;
                break;
            }
        } while (!isStop && (time(nullptr) < test_timeout));
        emit update_data(5, this->current_status, 0);
        msg_send(tr("当前IO状态：%2,测试结果：%3").arg(current_status).arg(is_error ? tr("失败") : tr("成功")), is_error);
        table << QString("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td>%5</td></tr>")
                     .arg(++index)
                     .arg(tr("IO测试"))
                     .arg(current_status)
                     .arg(init_status)
                     .arg(is_error ? "FAIL" : "PASS");
        emit done(T_IO_CHK, is_error);
    }
}
int TestWorker::slotExit(int do_report) {
    int is_error = 0;
    if (!do_report) {
        is_error = gen_report();
    } else {
        foreach (QString result, table) {
            if (result.indexOf("FAIL") != -1) {
                is_error = 1;
            }
        }
        if (table.size() == 0) is_error = 1;
        msg_send(tr("未输出报告文件!!!"), 1);
    }
    msg_send(tr("关闭接口"));
    close_can();

    msg_send(tr("关闭模拟电池..."));
    close_bat_sim();
    //disconnect_bat_sim();

    emit done(T_EXIT, is_error);
    return is_error;
}

void TestWorker::stopTest() {
    qDebug() << "stop";
    isStop = true;
}
void TestWorker::startTest() {
    qDebug() << "start";
    isStop = false;
}
void TestWorker::doTest(int state) {
    qDebug() << "do" << state;
    qDebug() << "cfg.test.resFixValue:" << cfg.test.resFixValue;
    if (isStop) state = TestWorker::T_IDLE;
    switch (state) {
        case TestWorker::T_INIT: {
            this->slotInit(this->sn);
        } break;
        case TestWorker::T_FLASH: {
            this->slotFlash();
        } break;
        case TestWorker::T_COM_CHK: {
            this->slotEnvCheck();
        } break;
        case TestWorker::T_AI_CHK: {
            this->slotAIcheck();
        } break;
        case TestWorker::T_BALANCE_CHK: {
            this->slotBALANCE_CHK();
        } break;
        case TestWorker::T_BOMA_CHK: {
            this->slotBOMA_CHK();
        } break;
        case TestWorker::T_IO_CHK: {
            this->slotIO_CHK();
        } break;
        case TestWorker::T_EXIT: {
            this->slotExit(0);
        } break;
        default: {
            emit done(T_IDLE, 0);
        } break;
    };
}

void TestWorker::doFlashOnly(){
    frmSettings::load_config(cfg);
    this->slotFlashOnly();
}
