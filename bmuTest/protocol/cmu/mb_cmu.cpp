#include "mb_cmu.h"
#include <QDebug>
#include <QTimerEvent>
#include "data_manager.h"
#include "db_manager.h"
#include "myhelper.h"
#include "utils.h"
#define MAX_BMU_NUM   60
#define MAX_BMU_UNUM  16
#define MAX_BMU_TNUM  12
#define MAX_BMU_TpNUM 6
#define MAX_BMU_STAT  4

mb_cmu::mb_cmu() {
    csvfile = nullptr;
    stopDump = true;
    stop = false;
    pMq = MessageQueue::getInstance();
    pMq->registMsgQueue(0);
}

mb_cmu::~mb_cmu() {
    if (this->mb) this->Close();
    if (csvfile) csvfile->close();
    csvfile = nullptr;
    stop = true;
}

int mb_cmu::Close() {
    modbus_close(this->mb);
    modbus_free(this->mb);
    this->mb = nullptr;
    return 0;
}
//采集配置读取
int mb_cmu::GetConfig(int type) {
    data_manager* dm = data_manager::Instance();
    ST_RAW conf;
    MB_NODE node_tmp;
    db_manager* db_m = db_manager::Instance();
    db_m->start();
    QSqlDatabase db = QSqlDatabase::database("wxdb3", false);
    QSqlQuery query(db);
    qDebug() << "-----TEST protocol query-----";
    QString str = QString(
                      "select node_id,node_name,reg_type,reg_addr,data_type,val_type,factor,offset,unit from protocols "
                      "where proto_id=%1")
                      .arg(type);
    if (!query.exec(str)) qDebug() << "query error";
    dm->gRwLock.lockForWrite();
    mbconfig.nodes.clear();
    dm->value.clear();
    while (query.next()) {
        node_tmp.index = query.value(0).toInt();
        node_tmp.name = query.value(1).toString().trimmed().toStdString();
        node_tmp.reg_type = query.value(2).toUInt();
        node_tmp.reg_addr = query.value(3).toUInt();
        node_tmp.data_type = query.value(4).toUInt();
        node_tmp.val_type = query.value(5).toUInt();
        node_tmp.factor = query.value(6).toDouble();
        node_tmp.offset = query.value(7).toInt();
        node_tmp.unit = query.value(8).toString().trimmed().toStdString();
        mbconfig.nodes.push_back(node_tmp);
    }
    DT_RAW64 raw;
    raw.ui64 = 0;
    for (uint64_t i = 0; i < mbconfig.nodes.size() + 32 * (18 + 8 + 4 + 2); i++) {
        //初始化数据存储
        dm->value.push_back(raw);
    }
    dm->gRwLock.unlock();
    return mbconfig.nodes.size() > 0;
}
//初始化驱动配置
int mb_cmu::Init() {
    qDebug() << "init config";
    this->gLock.lock();
    state = SM_NONE;
    NodeReg node_reg_tmp;
    reg_list_.clear();
    wr_list_.clear();
    int index = -1;
    ST_NODE_DATA tmp_data;
    tmp_data.sysData.val.f64 = 0;
    config = {0, 0, 0, 0, 0};
    memset(&sys_para, 0, sizeof(sys_para));
    for (vector<MB_NODE>::const_iterator iter = mbconfig.nodes.cbegin(); iter != mbconfig.nodes.cend(); iter++) {
        node_reg_tmp.default_val = 0;
        if (iter->reg_type > NONE_REG) {
            node_reg_tmp.reg_type = iter->reg_type;
            node_reg_tmp.reg_addr = iter->reg_addr;
            node_reg_tmp.data_type = iter->data_type;
            node_reg_tmp.val_type = iter->val_type;
            node_reg_tmp.index = iter->index;
            node_reg_tmp.factor = iter->factor;
            node_reg_tmp.offset = iter->offset;
            if ((index = JudgeReg(node_reg_tmp)) != -1) {
                InsertReg(node_reg_tmp, index);
            } else {
                NewReg(node_reg_tmp);
            }
        }
        name_map[iter->name] = node_reg_tmp;
    }
    tab_data.clear();
    for (uint64_t i = 0;
         i < mbconfig.nodes.size() + config.bmu_num * (config.vol_num + config.T_num + config.Tp_num + 5); i++) {
        //初始化数据存储
        tab_data.push_back(tmp_data);
    }
    qDebug() << mbconfig.nodes.size() << tab_data.size();
    mb_ip = mbconfig.ip;
    mb_port = mbconfig.port;
    state = SM_INIT;
    this->gLock.unlock();
    return 0;
}
//读取BMU相关的动态数据
// 电压个数，温度个数，极柱温度个数，状态位个数，版本号
int mb_cmu::ReadALL() {
    /* Read 5 registers from the address 0 */
    unsigned int reg_num = 0;
    uint16_t* p = this->tab_reg;
    uint16_t* pUint;
    int status = 0;
    unsigned int offset = 0;
    int node_index = name_map.size();
    status += ReadAI();
    if (config.bmu_num > 0) {
        reg_num = config.bmu_num * config.vol_num;
        status += ReadData(0x04, 0x01, reg_num, p + offset);
        pUint = p + offset;
        for (unsigned int i = 0; i < reg_num; i++) {
            tab_data.at(node_index + i + offset).sysData.val.f64 = *(pUint + i + offset) / 10000.0;
        }
        offset += reg_num;
        reg_num = config.bmu_num * (config.T_num + config.Tp_num);
        status += ReadData(0x04, 0x1000, reg_num, p + offset);
        uint16_t* pInt = p + offset;
        for (unsigned int i = 0; i < reg_num; i++) {
            tab_data.at(node_index + i + offset).sysData.val.f64 = *(pInt + i + offset) / 10.0;
        }
        offset += reg_num;
        reg_num = config.bmu_num * config.status_num;
        status += ReadData(0x03, 0x100, reg_num, p + offset);
        pUint = p + offset;
        for (unsigned int i = 0; i < reg_num; i++) {
            tab_data.at(node_index + i + offset).sysData.val.f64 = *(pUint + i + offset);
        }
        offset += reg_num;
    }
    //版本号
    reg_num = config.bmu_num * 2 + 2;
    status += ReadData(0x03, 0x500, reg_num, p + offset);
    this->cmu_ver = *(p + offset + 1) << 16 | *(p + offset);
    pUint = p + offset;
    for (unsigned int i = 0; i < reg_num; i++) {
        tab_data.at(node_index + i + offset).sysData.val.f64 = *(pUint + i + offset);
    }
    offset += reg_num;
    return status;
}

void mb_cmu::run() {
    qDebug() << time(nullptr);
    if (time(nullptr) > (myHelper::cvt_TIME(__DATE__) + TIME_OUTOFDATE)) {
        qDebug() << "timeout exit..";
        this->stop = true;
        drv_status |= (0x01 << CMU_OUTOFDATE);
    }
    int rc = -1;
    TMsgData MsgCmd;
    while (1) {
        if (this->stop) break;
        while (pMq->readMsg(0, MsgCmd)) {
            qDebug() << "recv:" << MsgCmd.msg_type << ",len:" << MsgCmd.data.size() << "," << MsgCmd.data.toHex();
            DealCMD(MsgCmd);
        }
        //状态机
        if (err_counter++ >= 10) {
            qDebug() << "reconnect..." << time(NULL);
            err_counter = 0;
            state = SM_CONNECT;
        }
        switch (state) {
            case SM_READ:
                this->gLock.lock();
                if (ReadALL()) {
                    state = SM_INIT;
                    data_manager* dm = data_manager::Instance();
                    dm->gRwLock.lockForWrite();
                    if (dm->value.size() == int(tab_data.size())) {
                        for (uint64_t i = 0; i < tab_data.size(); i++) {
                            dm->value[i].f64 = tab_data.at(i).sysData.val.f64;
                        }
                        emit data_ready();
                    } else {
                        qDebug() << tab_data.size() << "!=global " << dm->value.size();
                    }
                    dm->gRwLock.unlock();
                    Dump2Csv();
                }
                this->gLock.unlock();
                if (auto_scan) {
                    int ret = ScanSOE();
                    if (ret > 0) {
                        TMsgData MsgCmd;
                        MsgCmd.data.clear();
                        MsgCmd.msg_type = 2;
                        MsgCmd.data.setNum(ret);
                        pMq->sendMsg(99, MsgCmd);
                    }
                };
                break;
            case SM_CONNECT: {
                drv_status &= ~(0x01U << CMU_ONLINE);
                rc = Connect(mb_ip, mb_port);
                if (rc == 0) state = SM_INIT;
                //                memset(tab_reg, 0, sizeof(tab_reg));
                qDebug() << "ip:" << this->mb_ip.c_str() << "port:" << this->mb_port;
                break;
            }
            case SM_INIT: {
                drv_status |= (0x01U << CMU_ONLINE);
                rc = ReadData(0x03, 5411, sizeof(sys_para) / 2, sys_para.array);
                if (rc == sizeof(sys_para) / 2) {
                    state = SM_READ;
                    sys_para.Name.u32LocalIP = bswap_32(sys_para.Name.u32LocalIP);
                    sys_para.Name.u32TftpServIP = bswap_32(sys_para.Name.u32TftpServIP);
                    isWrLocked = (sys_para.Name.uFunCtrReg & (0x01 << WR_LOCK_BIT)) > 0 ? true : false;
                    if (sys_para.Name.u16ClusterBmuNum > MAX_BMU_NUM || sys_para.Name.u16BmuCellNum > MAX_BMU_UNUM ||
                        sys_para.Name.u16BmuPackTNum > MAX_BMU_TNUM || sys_para.Name.u16BmuPoleTNum > MAX_BMU_TpNUM) {
                        qDebug() << "bmu limit overflow";
                        break;
                    }
                    if (config.bmu_num != sys_para.Name.u16ClusterBmuNum ||
                        config.vol_num != sys_para.Name.u16BmuCellNum || config.T_num != sys_para.Name.u16BmuPackTNum ||
                        config.Tp_num != sys_para.Name.u16BmuPoleTNum) {
                        //动态变化
                        Dump2CsvTitle();
                        config.bmu_num = sys_para.Name.u16ClusterBmuNum;
                        config.vol_num = sys_para.Name.u16BmuCellNum;
                        config.T_num = sys_para.Name.u16BmuPackTNum;
                        config.Tp_num = sys_para.Name.u16BmuPoleTNum;
                        config.status_num = MAX_BMU_STAT;
                        qDebug() << QString("bmu:%1,uBat:%2,uT:%3,uTp:%4")
                                        .arg(config.bmu_num)
                                        .arg(config.vol_num)
                                        .arg(config.T_num)
                                        .arg(config.Tp_num);
                        emit config_changed();
                    }
                }
                break;
            }
            case SM_NONE:
            default:
                sleep(1);
                qDebug() << "cmu idle..";
                break;
        }
        usleep(500 * 1000);
    }
    qDebug() << "cmu exit..";
}
/*
 * 处理命令
 *
 *
 */
void mb_cmu::DealCMD(TMsgData& Msg) {
    int ret = -1;
    switch (Msg.msg_type) {
        case CONFIG_IP: {
            if (mb_ip != Msg.data.toStdString()) {
                mb_ip = Msg.data.toStdString();
                state = SM_CONNECT;
                qDebug() << "ip config:" << mb_ip.c_str();
            }
            return Msg.data.clear();
        } break;
        case CONFIG_PORT: {
            uint16_t port = 0;
            memcpy(&port, Msg.data.data(), sizeof(uint16_t));
            // if (mb_port == port) break;
            if (port != 0) {
                mb_port = port;
            }
            qDebug() << "port config:" << port;
            return Msg.data.clear();
        } break;
        case THREAD_EXIT:
            stop = true;
            qDebug() << "recv stop flag.";
            break;
        case CONFIG_INIT:
            drv_status = 0;
            state = SM_CONNECT;
            ret = 0;
            break;
        case CTRL_DO: {
            if (Msg.data.size() == 2 * sizeof(uint16_t)) {
                uint16_t* p = reinterpret_cast<uint16_t*>(Msg.data.data());
                uint16_t addr = p[0];
                uint16_t value = p[1];
                ret = modbus_write_bit(this->mb, addr, value);
                if (ret < 0)
                    emit signal_message(QString(tr("操作失败")));
                else {
                    emit signal_message(QString(tr("操作成功")));
                }
            }
        } break;
        case CTRL_CMD_REBOOT: {
            uint16_t nb = Msg.data.size();
            uint16_t* p = reinterpret_cast<uint16_t*>(Msg.data.data());
            if (nb == 2 * sizeof(uint16_t)) {
                ret = write_ao(p[0], p[1]);
            }
            ret = 0;
            break;
        }

        case CTRL_INDEX: {
            uint16_t nb = Msg.data.size();
            if (nb < 2) break;
            uint16_t* p = reinterpret_cast<uint16_t*>(Msg.data.data());
            map<int, NodeReg>::iterator pos = wr_list_.find(p[0]);
            if (pos == wr_list_.end()) break;
            NodeReg reg = pos->second;
            if (nb == 2 * sizeof(uint16_t)) {
                uint16_t addr = reg.reg_addr;
                uint16_t value = p[1];
                qDebug() << addr << ":" << value;
                ret = write_ao(addr, value);
            } else {
                uint16_t addr = reg.reg_addr;
                uint16_t* pv = (uint16_t*)&p[1];
                qDebug() << addr << "->" << (nb - 1) / 2;
                ret = write_ao(addr, (nb - 1) / 2, pv);
            }

            break;
        }
        case CTRL_SEC_AO: {
            uint16_t nb = Msg.data.size();
            if (nb != 2 * sizeof(uint16_t)) break;
            uint16_t* p = reinterpret_cast<uint16_t*>(Msg.data.data());
            ret = sec_ctrl(p[0], p[1]);
        } break;
        case CTRL_CMD_UNLOCK: {
            ret = write_ao(ADDR_WR_LOCK, MB_UNLOCK);
        } break;
        case CTRL_CMD_CLR_ALL_SOE: {
            ret = write_ao(ADDR_CLEAR_SOE, MB_CLR_ALL_SOE);
        } break;

        case CERT_CMD_TIME_ADJ: {
            uint32_t unix_time = static_cast<uint32_t>(time(nullptr));
            ret = write_ao(ADDR_TIME_ADJ, 2, (uint16_t*)(&unix_time));
        } break;
        case CERT_CMD_READ_SOE: {
            ret = ReadSOE();
            TMsgData MsgCmd;
            MsgCmd.data.clear();
            MsgCmd.msg_type = 1;
            MsgCmd.data.setNum(ret);
            pMq->sendMsg(99, MsgCmd);
        } break;
        case CERT_CMD_SCAN_SOE: {
            if (Msg.data.toInt() < 1) {
                qDebug() << "stop scan now";
                this->auto_scan = false;
            } else {
                qDebug() << "start scan now";
                this->auto_scan = true;
                ret = ReadSOE();
                //清除新SOE条数
                uint16_t tab_buf[2] = {0xAA55, cmu_soe.new_soe_count};
                modbus_write_registers(this->mb, 0xFFF8, 2, tab_buf);
                TMsgData MsgCmd;
                MsgCmd.data.clear();
                MsgCmd.msg_type = 2;
                MsgCmd.data.setNum(ret);
                pMq->sendMsg(99, MsgCmd);
            }
        } break;
        case CTRL_AO_ADDR: {
            uint16_t nb = Msg.data.size();
            if (nb < 2) break;
            uint16_t* p = reinterpret_cast<uint16_t*>(Msg.data.data());
            if (nb == 2 * sizeof(uint16_t)) {
                qDebug() << p[0] << ":" << p[1];
                ret = write_ao(p[0], p[1]);
            } else {
                uint16_t addr = p[0];
                uint16_t* pv = (uint16_t*)&p[1];
                qDebug() << p[0] << "->" << (nb - 1) / 2;
                ret = write_ao(addr, (nb - 1) / 2, pv);
            }
            break;
        }
        case CTRL_DUMP: {
            uint16_t nb = Msg.data.size();
            stopDump = (nb > 0);
            qDebug() << "stop storage:" << stopDump;
            if (stopDump && csvfile) {
                qDebug() << "close old data file";
                csvfile->close();
                delete csvfile;
                csvfile = nullptr;
            }

            ret = 0;
        } break;
        case CTRL_SET_PRO: {
            uint16_t nb = Msg.data.size();
            if (nb == 1) {
                protocal_ver = Msg.data.toInt() == 1 ? CMUV2 : CMUV1;
                qDebug() << "new cmu version:" << protocal_ver + 1;
                //                Init();
                Dump2CsvTitle();
            }
            ret = 0;
        } break;
        default:
            break;
    }
    Msg.data.clear();
    if (ret < 0)
        emit signal_message(QString(tr("操作失败")));
    else {
        emit signal_message(QString(tr("操作成功")));
    }
}

int mb_cmu::sec_ctrl(uint16_t addr, uint16_t type) {
    static uint16_t sec_cmd[9] = {0x1223, 0x3445, 0x5667, 0x7889, 0x9000U, 0x1122, 0x3344, 0x5566};
    sec_cmd[8] = type;
    return write_ao(addr, 9, sec_cmd);
}
int mb_cmu::ParseData() {
    int ret = -1;

    return ret;
}

#define MAX_SOE_COUNT 500
#define SOE_REG_LEN   8

static uint16_t get_data(const uint16_t* src, int index) {
    uint16_t val = src[index];
    return static_cast<uint16_t>((val >> 8) | (val << 8));
}
int mb_cmu::ReadSOE() {
    int res = -1;
    uint16_t tab_buf[128] = {0};
    res = ReadData(0x03, 0x2000, 2, tab_buf);
    if (res != 2) return -1;
    memset(&cmu_soe, 0, sizeof(cmu_soe));
    cmu_soe.new_soe_count = tab_buf[0];
    cmu_soe.soe_count = tab_buf[1];
    int start = 0x2002;
    int len = cmu_soe.soe_count > MAX_SOE_COUNT ? MAX_SOE_COUNT : cmu_soe.soe_count;
    int soe_index = 0;
    do {
        int soe_len = len > 15 ? 15 : len;
        len -= soe_len;
        res = modbus_read_registers(this->mb, start, soe_len * SOE_REG_LEN, tab_buf);
        if (res == soe_len * SOE_REG_LEN) {
            start += (soe_len * SOE_REG_LEN);
            for (int i = soe_len; --i >= 0;) {
                uint64_t u64time = static_cast<uint32_t>((get_data(tab_buf, SOE_REG_LEN * i + 1) << 16) |
                                                         get_data(tab_buf, SOE_REG_LEN * i));
                if (u64time > 0xFFFFFFFF) {
                    soe_index++;
                    continue;
                }
                u64time = u64time * 1000 + get_data(tab_buf, SOE_REG_LEN * i + 2);
                cmu_soe.list_soe[soe_index].soe_time = u64time;
                cmu_soe.list_soe[soe_index].soe_stat = get_data(tab_buf, SOE_REG_LEN * i + 3);
                cmu_soe.list_soe[soe_index].soe_type = get_data(tab_buf, SOE_REG_LEN * i + 4);
                cmu_soe.list_soe[soe_index].soe_id = get_data(tab_buf, SOE_REG_LEN * i + 5);
                cmu_soe.list_soe[soe_index].soe_val = get_data(tab_buf, SOE_REG_LEN * i + 6);
                cmu_soe.list_soe[soe_index].soe_limit = get_data(tab_buf, SOE_REG_LEN * i + 7);
                soe_index++;
            }
        } else {
            return -1;
        }
    } while (len);
    return cmu_soe.soe_count;
}
//扫描SOE,需占用其标志寄存器（不可与其他同时使用）
int mb_cmu::ScanSOE() {
    int res = -1;
    uint16_t tab_buf[128] = {0};
    res = ReadData(0x03, 0x2000, 2, tab_buf);
    if (res != 2) return -1;
    memset(&cmu_soe, 0, sizeof(cmu_soe));
    cmu_soe.new_soe_count = tab_buf[0];
    cmu_soe.soe_count = tab_buf[1];
    if (cmu_soe.new_soe_count == 0) return 0;
    int start = 0x2002;
    int len = cmu_soe.new_soe_count > MAX_SOE_COUNT ? MAX_SOE_COUNT : cmu_soe.new_soe_count;
    int soe_index = 0;
    do {
        int soe_len = len > 15 ? 15 : len;
        len -= soe_len;
        res = modbus_read_registers(this->mb, start, soe_len * SOE_REG_LEN, tab_buf);
        // qDebug() << start << "->" << start + soe_len * SOE_REG_LEN<<","<<soe_index;
        if (res == soe_len * SOE_REG_LEN) {
            start += (soe_len * SOE_REG_LEN);
            for (int i = soe_len; --i >= 0;) {
                uint64_t u64time = static_cast<uint32_t>((get_data(tab_buf, SOE_REG_LEN * i + 1) << 16) |
                                                         get_data(tab_buf, SOE_REG_LEN * i));
                if (u64time > 0xFFFFFFFF) {
                    soe_index++;
                    continue;
                }
                u64time = u64time * 1000 + get_data(tab_buf, SOE_REG_LEN * i + 2) % 1000;
                cmu_soe.list_soe[soe_index].soe_time = u64time;
                cmu_soe.list_soe[soe_index].soe_stat = get_data(tab_buf, SOE_REG_LEN * i + 3);
                cmu_soe.list_soe[soe_index].soe_type = get_data(tab_buf, SOE_REG_LEN * i + 4);
                cmu_soe.list_soe[soe_index].soe_id = get_data(tab_buf, SOE_REG_LEN * i + 5);
                cmu_soe.list_soe[soe_index].soe_val = get_data(tab_buf, SOE_REG_LEN * i + 6);
                cmu_soe.list_soe[soe_index].soe_limit = get_data(tab_buf, SOE_REG_LEN * i + 7);
                soe_index++;
            }
        } else {
            return -1;
        }
    } while (len);
    //清除新SOE条数
    tab_buf[0] = 0xAA55;
    tab_buf[1] = cmu_soe.new_soe_count;
    modbus_write_registers(this->mb, 0xFFF8, 2, tab_buf);
    return cmu_soe.new_soe_count;
}
// 历史数据导出csv格式
void mb_cmu::Dump2CsvTitle() {
    if (stopDump) return;
    QString fileName = QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss");
    fileName.append(".csv");
    if (csvfile) csvfile->close();
    csvfile = new QFile(fileName);
    if (!csvfile->open(QIODevice::WriteOnly | QIODevice::Text)) {
        delete csvfile;
        csvfile = nullptr;
        qDebug() << "Cannot open file for writing: " << qPrintable(csvfile->errorString());
        return;
    }
    QTextStream data_buf(csvfile);
    data_buf << "Time,";
    for (int i = 0; i < node_table_size; i++) {
        if (IS_SAVE(node_table[i].val_type)) {
            data_buf << QString::fromStdString(node_table[i].name) << ",";
        }
    }
    for (int i = 0; i < config.bmu_num; i++) {
        for (int j = 0; j < config.vol_num; ++j) {
            data_buf << (QString("BMU%1_U%2,").arg(i + 1).arg(j + 1));
        }
        for (int j = 0; j < config.T_num; j++) {
            data_buf << (QString("BMU%1_T%2,").arg(i + 1).arg(j + 1));
        }
        for (int j = 0; j < config.Tp_num; j++) {
            data_buf << (QString("BMU%1_Tp%2,").arg(i + 1).arg(j + 1));
        }
    }

    data_buf << endl;
}
void mb_cmu::Dump2Csv() {
    if (stopDump) return;
    if (!csvfile) {
        Dump2CsvTitle();
    };
    QTextStream data_buf(csvfile);
    data_buf << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss") << ",";
    for (int i = 0; i < node_table_size; i++) {
        if (IS_SAVE(node_table[i].val_type)) {
            data_buf << QString::number(this->tab_data.at(i).sysData.val.f64, 'g', 15) << ",";
        }
    }
    for (int i = 0; i < config.bmu_num; i++) {
        for (int j = 0; j < config.vol_num; j++) {
            double val = *(tab_reg + i * config.vol_num + j) / 10000.0;
            data_buf << (QString("%1,").arg(val));
        }
        for (int j = 0; j < config.T_num; j++) {
            double val = *((int16_t*)tab_reg + config.bmu_num * config.vol_num + i * config.T_num + j) / 10.0;
            data_buf << (QString("%1,").arg(val));
        }
        for (int j = 0; j < config.Tp_num; j++) {
            double val = *((int16_t*)tab_reg + config.bmu_num * config.vol_num + config.bmu_num * config.T_num +
                           i * config.Tp_num + j) /
                         10.0;
            data_buf << (QString("%1,").arg(val));
        }
    }
    data_buf << endl;
    csvfile->flush();
}
