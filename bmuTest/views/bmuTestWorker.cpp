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
#include "mustache.h"
#include "myhelper.h"
#ifndef MIN
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#endif

#ifndef MAX
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#endif
TestWorker::TestWorker(QObject* parent) {
    Q_UNUSED(parent)
    m_can = new ECanClass();
}
TestWorker::~TestWorker() {
    if (m_can) delete m_can;
    m_can = nullptr;
}
static uint32_t gen_id(uint32_t proto_no = 0x60, uint8_t saddr = 0xF0, uint8_t daddr = 0, uint8_t err_type = 0x0, bool cnt = 0x0, bool ptp = 0x1) {
    daddr = ptp == 0 ? 0xFF : daddr;
    return (((proto_no & 0xFF) << 21) | ((err_type & 0x07) << 18) | ((ptp & 0x01) << 17) | ((cnt & 0x01) << 16) | ((saddr & 0xFF) << 8) | (daddr & 0xFF));
}
static uint32_t gen_request(uint8_t daddr = 0, bool ptp = 0x1) {
    daddr = ptp == 0 ? 0xFF : daddr;
    return (((0x60 & 0xFF) << 21) | ((ptp & 0x01) << 17) | ((0xF0 & 0xFF) << 8) | (daddr & 0xFF));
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
    QRegExp r(QString("A([0-9]{4})S([0-9]{11})$"));
    //    sn = "BMU-KB12SA0320S19080701949";
    int pos = r.indexIn(sn);
    if (pos >= 0) {
        //        qDebug() << r.matchedLength();  // 17

        qDebug() << r.capturedTexts();  //("A0320S19080701949", "0320", "19080701949")

        //        qDebug() << r.cap(0);           //"A0320S19080701949"
        //        qDebug() << r.cap(1);           //"0320"
        //        qDebug() << r.cap(2);           //"19080701949"
        //        qDebug() << r.pos(0);           // 9
        //        qDebug() << r.pos(1);           // 10
        //        qDebug() << r.pos(2);           // 15

        int ver = r.cap(1).toInt(nullptr, 16);
        sn_decode.append(char(ver >> 8));
        sn_decode.append(char(ver));
        int year = r.cap(2).midRef(0, 2).toInt();
        int month = r.cap(2).midRef(2, 2).toInt();
        int day = r.cap(2).midRef(4, 2).toInt();
        int count = r.cap(2).midRef(6, 5).toInt();
        if (year >= 20 && year <= 29) {
            year -= 20;
        } else {
            year = 0x0A;
        }
        sn_decode.append(char((year << 4) | (month & 0xF)));
        sn_decode.append(char(day));
        sn_decode.append(char(count >> 8));
        sn_decode.append(char(count));
    }
    qDebug() << sn_decode.toHex();

    if (sn_decode.length() != 6) sn_decode.clear();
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
void TestWorker::msg_send(QString text, int error) { emit LogMsg(text, error); }
/**
 * @brief 广播获取指拨及地址
 * @param addrs
 * @return
 */
int TestWorker::get_all_addr(std::vector<board_addr>& addrs) {
    addrs.clear();
    can_message_t msg;
    msg.id = gen_request(0, 0);
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);
    msg.data[0] = 0x3F;
    msg.data[1] = 0xE0;
    qDebug() << "get all addr";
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
            qDebug() << "read cost：" << t.elapsed();
            break;
        } while (true);
    }
    m_mutex.unlock();
    return 0;
}
/**
 * @brief 获取目标板 版本号字串
 * @param addr
 * @return
 */
QString TestWorker::get_version(uint8_t addr) {
    QString version;
    uint16_t command = (BMSP_MSGTYPE_BYTE_READ << 12) | BMSP_VALUE_BMU_VERSION;
    can_message_t msg;
    msg.id = gen_request(addr, 1);
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);
    msg.data[0] = (command >> 8) & 0xFF;
    msg.data[1] = command & 0xFF;

    m_mutex.lock();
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
    m_mutex.unlock();
    return version;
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
    uint16_t command = (BMSP_MSGTYPE_BYTE_READ << 12) | (type & 0xFFF);
    can_message_t msg;
    msg.id = gen_request(addr, 1);
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);
    msg.data[0] = (command >> 8) & 0xFF;
    msg.data[1] = command & 0xFF;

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
    uint16_t command = (BMSP_MSGTYPE_BYTE_GET << 12) | (type & 0xFFF);
    can_message_t msg;
    msg.id = gen_request(addr, 1);
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);

    msg.data[0] = command >> 8;
    msg.data[1] = command & 0xFF;

    m_mutex.lock();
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
    m_mutex.unlock();
    return ok;
}

// enum BALANCE_MODE {
//     BALANCE_STOP = 0x0,
//     BALANCE_FORCE = 0x55,
//     BALANCE_MANUAL = 0x88,
//     BALANCE_AUTO = 0xAA,
// };
//  QString GetBalanceValue(uint16_t status) {
//      int mode = (status >> 8) & 0xFF;
//      double Ib = (int8_t)(status & 0xFF);
//      Ib *= 0.1;
//      switch (mode) {
//          case BALANCE_STOP:
//              return "STOP";
//              break;
//          case BALANCE_FORCE:
//              return QString("FORCE:%1 A").arg(QString::number(Ib));
//              break;
//          case BALANCE_AUTO:
//              return QString("AUTO:%1 A").arg(QString::number(Ib));
//              break;
//          case BALANCE_MANUAL:
//              return QString("MANUAL:%1 A").arg(QString::number(Ib));
//              break;
//          default:
//              break;
//      }
//      return QString("ERR:%1").arg(QString::number(mode, 16));
//  }
//  QString GetBalanceStatus(uint16_t status) {
//      QStringList statusList;
//      if ((((status >> 0) & 0x01) > 0)) statusList << "1";
//      if ((((status >> 1) & 0x01) > 0)) statusList << "2";
//      if ((((status >> 2) & 0x01) > 0)) statusList << "3";
//      if ((((status >> 3) & 0x01) > 0)) statusList << "4";
//      if ((((status >> 4) & 0x01) > 0)) statusList << "5";
//      if ((((status >> 5) & 0x01) > 0)) statusList << "6";
//      if ((((status >> 6) & 0x01) > 0)) statusList << "7";
//      if ((((status >> 7) & 0x01) > 0)) statusList << "8";
//      if ((((status >> 8) & 0x01) > 0)) statusList << "9";
//      if ((((status >> 9) & 0x01) > 0)) statusList << "10";
//      if ((((status >> 10) & 0x01) > 0)) statusList << "11";
//      if ((((status >> 11) & 0x01) > 0)) statusList << "12";
//      if ((((status >> 12) & 0x01) > 0)) statusList << "13";
//      if ((((status >> 13) & 0x01) > 0)) statusList << "14";
//      if ((((status >> 14) & 0x01) > 0)) statusList << "15";
//      if ((((status >> 15) & 0x01) > 0)) statusList << "16";
//      //    if (statusList.size() > 0) statusList.insert(0, QString::number(status, 16));
//      return statusList.join("|");
//  }

// 解析报文函数
// 无下一帧报文时返回false
bool TestWorker::parseData(can_message_t& msg, BMU_DATA_T& data) {
    // 解压包
    Packet_Typedef CanPacket;
    uint8_t BmuOffsetAddr;  // BMU偏移地址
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
            BmuOffsetAddr = CanPacket.id.SrcAddr;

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

void TestWorker::slotInit(QString serial_no) {
    frmSettings::load_config(cfg);
    memset(&test_data, 0, sizeof(BMU_DATA_T));
    table.clear();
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
    if (open_can() < 0) {
        is_error = 1;
        emit showMsg(0, tr("CAN 接口打开失败！请检查。"));
    }
    while (m_can->GetBufferLen()) {
        qDebug() << "clear...";
        can_message_t msg;
        m_can->Read(msg, 1);
    }
    timecost.start();
    emit done(T_INIT, is_error);
}
int TestWorker::slotFlash() {
    is_error = 0;
    if (cfg.test.autoFlash) {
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
    } else {
    }
    emit done(T_FLASH, is_error);
    return is_error;
}
void TestWorker::slotAIcheck() {
    msg_send(tr("模拟电压量测试开始..."));
    int index = table.size();
    is_error = 0;
    // 读取待测板 模拟量数据
    memset(&test_data, 0, sizeof(test_data));
    memset(&bmu2_data, 0, sizeof(bmu2_data));
    ReadALL(current_addr, BMSP_VALUE_BATT_CURR, test_data);
    // 读取标准板2 模拟量数据
    ReadALL(0x02, BMSP_VALUE_BATT_CURR, bmu2_data);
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
                     .arg(bmu2_data.Ucell[i])
                     .arg(test_data.Ucell[i])
                     .arg(diff)
                     .arg(is_error ? "FAIL" : "PASS");
    }
    for (int i = 0; i < current_temp_num; i++) {
        do {
            bmu2_data.Tcell[i] = 25.0f;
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
                     .arg(bmu2_data.Tcell[i])
                     .arg(test_data.Tcell[i])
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
                     .arg(bmu2_data.Tpole[i])
                     .arg(test_data.Tpole[i])
                     .arg(diff)
                     .arg(is_error ? "FAIL" : "PASS");
    }
    // 输出
    emit done(T_AI_CHK, is_error);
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
            flag = 0x0;  // 3bit
            for (int i = 0; i < addrs.size(); i++) {
                if (!(flag & 0x01) && (addrs.at(i).addr == 0x01)) {
                    flag |= 0x01;
                }
                if (!(flag & 0x02) && (addrs.at(i).addr == 0x02)) {
                    flag |= 0x02;
                }
                if ((addrs.at(i).addr != 0x01) && (addrs.at(i).addr != 0x02)) {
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
    emit done(T_COM_CHK, is_error);
    return is_error;
}
void TestWorker::slotBALANCE_CHK() {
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
                     .arg(CheckCurSlefAvg)
                     .arg(is_error ? "FAIL" : "PASS");
        cmd.clear();
        cmd.push_back(uint16_t(0x0000 | current_addr));
        cmd.push_back(0);
        cmd.push_back(0);
        set1_u16_value(current_addr, BMSP_VALUE_BALANCE_MODE_SETUP, cmd, 0);
        if (isStop) break;
    }
    // 输出
    emit done(T_BALANCE_CHK, is_error);
}

void TestWorker::slotBOMA_CHK() {
    //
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
    if (cfg.test.bmuHwVer.startsWith("BMU4")) {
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
