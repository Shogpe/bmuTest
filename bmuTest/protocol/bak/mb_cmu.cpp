#include "mb_cmu.h"
#include <QDebug>
#include <QTimerEvent>
#include "myhelper.h"
#include "node_conf.h"
#include "utils.h"
static uint16_t sec_cmd[9] = {0x1223, 0x3445, 0x5667, 0x7889, 0x9000U, 0x1122, 0x3344, 0x5566};

mb_cmu::mb_cmu() {
    pMq = MessageQueue::getInstance();
    pMq->registMsgQueue(0);
}
mb_cmu::mb_cmu(BMS_PROTOCOL ver,string ip) {
    mb_ip = ip;
    mb_port = 502;
    protocal_ver = ver;
    pMq = MessageQueue::getInstance();
    pMq->registMsgQueue(0);
}

mb_cmu::~mb_cmu() {
    if (this->mb) this->Close();

    stop = true;
}

int mb_cmu::Close() {
    modbus_close(this->mb);
    modbus_free(this->mb);
    this->mb = nullptr;
    return 0;
}

int mb_cmu::Init() {
    qDebug() << "init config";
    NodeReg node_reg_tmp;
    reg_list_.clear();
    wr_list_.clear();
    int index = -1;
    ST_NODE_DATA tmp_data;
    tmp_data.sysData.val.f64 = 0;
    tab_data.reserve(1000);
    config = {0, 0, 0, 0, 0};
    memset(&sys_para, 0, sizeof(sys_para));
    if (protocal_ver == BMS ) {
        this->node_table = bms_config;
        this->node_table_size = bms_config_len;
    } else {
        this->node_table = cmu_config;
        this->node_table_size = cmu_config_len;
    }
    return 0;
}

int mb_cmu::ReadALL() {
    /* Read 5 registers from the address 0 */

    unsigned int reg_num = 0;
    uint16_t* p = this->tab_reg;
    int status = 0;
    unsigned int offset = 0;
    status += ReadAI();
    //
    if (config.bmu_num > 0) {
        reg_num = config.bmu_num * config.vol_num;
        status += ReadData(0x04, 0x01, reg_num, p + offset);
        offset += reg_num;
        reg_num = config.bmu_num * (config.T_num + config.Tp_num);
        status += ReadData(0x04, 0x1000, reg_num, p + offset);
        offset += reg_num;
        reg_num = config.bmu_num * config.status_num;
        status += ReadData(0x03, 0x100, reg_num, p + offset);
        offset += reg_num;
    }
    //版本号
    reg_num = config.bmu_num * 2 + 2;
    status += ReadData(0x03, 0x500, reg_num, p + offset);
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

    Init();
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
//                if (ReadALL()) {
                    state = SM_INIT;
                    rc = ReadData(0x03, 5418, 4, tab_reg);
                    if(rc = 4) {
                        sys_para.Name.u32LocalIP = bswap_16(tab_reg[0])<<16|bswap_16(tab_reg[1]);
                        sys_para.Name.u32TftpServIP = bswap_16(tab_reg[2])<<16|bswap_16(tab_reg[3]);
                    }
                    emit data_ready();
//                }
                break;
            case SM_CONNECT: {
                drv_status &= ~(0x01U << CMU_ONLINE);
                rc = Connect(mb_ip,mb_port);
                if (rc == 0) state = SM_INIT;
                memset(tab_reg, 0, sizeof(tab_reg));
                qDebug() << "ip:" << this->mb_ip.c_str() << "port:" << this->mb_port;
                break;
            }
            case SM_INIT: {
                drv_status |= (0x01U << CMU_ONLINE);
                //读版本号
                rc = ReadData(0x03, 1280, 2, tab_reg);
                if (rc == 2) {
                    cmu_ver = tab_reg[1]<<16|tab_reg[0];
                    state = SM_READ;
                } else
                    sleep(1);
                break;
            }
            case SM_NONE:
            default:
                sleep(1);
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

        case CTRL_AO: {
            uint16_t nb = Msg.data.size();
            if (nb < 2) break;
            uint16_t* p = reinterpret_cast<uint16_t*>(Msg.data.data());
            if (p[0] > node_table_size) break;
            if (nb == 2 * sizeof(uint16_t)) {
                uint16_t addr = node_table[p[0]].reg_addr;
                uint16_t value = p[1];
                ret = write_ao(addr, value);
            } else {
                uint16_t addr = node_table[p[0]].reg_addr;
                uint16_t* pv = (uint16_t*)&p[1];
                ret = write_ao(addr, (nb - 1) / 2, pv);
            }

            break;
        }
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
        case CTRL_AO_ADDR: {
            uint16_t nb = Msg.data.size();
            if (nb < 2) break;
            uint16_t* p = reinterpret_cast<uint16_t*>(Msg.data.data());
            if (nb == 2 * sizeof(uint16_t)) {
                ret = write_ao(p[0], p[1]);
            } else {
                uint16_t addr = p[0];
                uint16_t* pv = (uint16_t*)&p[1];
                ret = write_ao(addr, (nb - 1) / 2, pv);
            }
            break;
        }
        case CTRL_SEC_AO: {
            uint16_t nb = Msg.data.size();
            if (nb != 2 * sizeof(uint16_t)) break;
            uint16_t* p = reinterpret_cast<uint16_t*>(Msg.data.data());
            sec_cmd[8] = p[1];
            ret = write_ao(p[0], 9, sec_cmd);
        } break;
        case CTRL_SET_PRO: {
            uint16_t nb = Msg.data.size();
            if (nb == 1) {
                protocal_ver = Msg.data.toInt() == 1 ? BMS : CMU;
                qDebug() << "new cmu version:" << protocal_ver + 1;
                Init();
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

