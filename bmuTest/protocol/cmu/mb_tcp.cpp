#include "mb_tcp.h"
#include "myhelper.h"
#include "utils.h"

modbus_tcp::modbus_tcp() {
    mb = nullptr;
    max_frame_len = 250;
    drv_status = 0;
    device_id = 1;
    rsp_timeout.tv_sec = 3;
    rsp_timeout.tv_usec = 0;
    mb_ip = "192.168.1.120";
    mb_port = 502;
}

modbus_tcp::~modbus_tcp() {
    if (this->mb) this->Close();
}

int modbus_tcp::Close() {
    modbus_close(this->mb);
    modbus_free(this->mb);
    this->mb = nullptr;
    return 0;
}

int modbus_tcp::Connect(string ip, int port) {
    int rc = -1;
    if (mb != nullptr) this->Close();
    this->mb_ip = ip;
    this->mb_port = port;
    mb = modbus_new_tcp(ip.c_str(), port);
    modbus_set_slave(mb, device_id);
    modbus_set_response_timeout(mb, rsp_timeout.tv_sec, rsp_timeout.tv_usec);
    if (mb) rc = modbus_connect(this->mb);
    return rc;
}
int modbus_tcp::SetTimeout(struct timeval timeout) {
    this->rsp_timeout.tv_sec = timeout.tv_sec;
    this->rsp_timeout.tv_usec = timeout.tv_usec;
    return 0;
}

/*
 * 读取数据
 **/
#define MAX_LEN 125
/*
 * 读取数据
 **/
int modbus_tcp::ReadData(uint8_t type, int start_addr, int reg_num, uint16_t* dest) {
    int status = 0;
    int read_len = 0;
    int rc = 0;
    if (!reg_num) return status;
    switch (type) {
        case MODBUS_FC_READ_HOLDING_REGISTERS: {
            do {
                read_len = reg_num > MAX_LEN ? MAX_LEN : reg_num;
                rc = modbus_read_registers(this->mb, start_addr, read_len, dest);
                if (rc > 0) {
                    status += rc;
                }
                reg_num -= read_len;
                dest += read_len;
                start_addr += read_len;
            } while (reg_num);
        } break;
        case MODBUS_FC_READ_INPUT_REGISTERS: {
            do {
                read_len = reg_num > MAX_LEN ? MAX_LEN : reg_num;
                rc = modbus_read_input_registers(this->mb, start_addr, read_len, dest);
                if (rc > 0) {
                    status += rc;
                }
                reg_num -= read_len;
                dest += read_len;
                start_addr += read_len;
            } while (reg_num);
        } break;
        default:
            break;
    }
    if (status <= 0) {
        err_counter++;
    } else {
        err_counter = 0;
    }
    return status;
}
int modbus_tcp::ReadALL() {
    /* Read 5 registers from the address 0 */
    return 0;
}
int modbus_tcp::ReadAI() {
    int res = -1;
    uint16_t tab_buf[128];
    for (vector<DataReg>::iterator iter = reg_list_.begin(); iter != reg_list_.end(); iter++) {
        res = ReadData(iter->reg_type, iter->reg_start, iter->reg_num, tab_buf);

        if (res == iter->reg_num) {
            for (vector<DatabaseIO>::iterator data_iter = iter->data_io.begin(); data_iter != iter->data_io.end();
                 data_iter++) {
                if (tab_data.size() > data_iter->index) {
                    tab_data.at(data_iter->index).isUpdate = true;
                    tab_data.at(data_iter->index).UpdateCnt++;
                    if (data_iter->data_type == 514) {
                        tab_data.at(data_iter->index).sysData.val.f64 = tab_buf[data_iter->offset] * data_iter->factor;
                    } else if (data_iter->data_type == 513) {
                        tab_data.at(data_iter->index).sysData.val.f64 =
                            (int16_t)tab_buf[data_iter->offset] * data_iter->factor;
                    } else if (data_iter->data_type == 17410) {
                        tab_data.at(data_iter->index).sysData.val.f64 =
                            MODBUS_GET_INT32_FROM_INT16(tab_buf, data_iter->offset) * data_iter->factor;
                    }
                }
            }
        } else {
            qDebug() << QString("read:%1,start:%2,len:%3").arg(iter->reg_type).arg(iter->reg_start).arg(iter->reg_num);
        }
    }
    return res;
}

int modbus_tcp::write_ao(uint16_t addr, uint16_t len, uint16_t* pv) {
    int ret = -1;
    if (!pv) return ret;
    if (len < 1) return ret;
    if (len == 1) {
        ret = write_ao(addr, *pv);
        return ret;
    }
    ret = modbus_write_registers(mb, addr, len, pv);
    return ret;
}
int modbus_tcp::write_ao(uint16_t addr, uint16_t v) {
    int ret = -1;
    ret = modbus_write_register(mb, addr, v);
    return ret;
}
#define MAX_LEN 125

/**< 判别寄存器插入条件，返回可用报文序号，否则返回-1 */
int modbus_tcp::JudgeReg(NodeReg& node_reg) {
    int index = reg_list_.size();
    int shortnum = (max_frame_len - 9) / 2;
    int bitnum = shortnum * 16;
    int reg_len = GET_RAWDATALEN(node_reg.data_type) / 2;
    reg_len = (reg_len) > 1 ? reg_len : 1;
    uint8_t reg_type = node_reg.reg_type;
    while (index--) {
        DataReg data_reg = reg_list_.at(index);
        if (reg_type == DO_REG || reg_type == DI_REG) {
            if (reg_type == DO_REG && IS_WR(node_reg.val_type)) wr_list_[node_reg.index] = node_reg;
            if ((uint16_t)(node_reg.reg_addr - data_reg.reg_start) < bitnum && data_reg.reg_type == reg_type) {
                return index;
            }
        }
        if (reg_type == AO_REG || reg_type == AI_REG) {
            if (reg_type == AO_REG && IS_WR(node_reg.val_type)) wr_list_[node_reg.index] = node_reg;
            if ((uint16_t)(node_reg.reg_addr + reg_len - data_reg.reg_start) < shortnum &&
                data_reg.reg_type == reg_type) {
                return index;
            }
        }
    }
    return -1;
}
void modbus_tcp::NewReg(NodeReg& node_reg) {
    DataReg data_reg;
    DatabaseIO data_io_tmp;
    data_reg.data_io.clear();
    data_reg.reg_type = node_reg.reg_type;
    data_reg.reg_start = node_reg.reg_addr;
    data_reg.data_num = 1;
    int reg_len = GET_RAWDATALEN(node_reg.data_type) >> 1;
    data_reg.reg_num = (reg_len) > 1 ? reg_len : 1;
    data_io_tmp.index = node_reg.index;
    data_io_tmp.factor = node_reg.factor;
    data_io_tmp.data_type = node_reg.data_type;
    data_io_tmp.offset = 0;
    data_reg.data_io.push_back(data_io_tmp);
    reg_list_.push_back(data_reg);
}
void modbus_tcp::InsertReg(NodeReg& node_reg, int index) {
    DataReg* pdata_reg;
    pdata_reg = &reg_list_.at(index);
    DatabaseIO data_io_tmp;
    pdata_reg->data_num++;
    data_io_tmp.index = node_reg.index;
    data_io_tmp.factor = node_reg.factor;
    data_io_tmp.data_type = node_reg.data_type;
    data_io_tmp.offset = node_reg.reg_addr - pdata_reg->reg_start;
    int reg_len = GET_RAWDATALEN(node_reg.data_type) >> 1;
    reg_len = (reg_len) > 1 ? reg_len : 1;
    int len = data_io_tmp.offset + reg_len;
    if (pdata_reg->reg_num < len) pdata_reg->reg_num = len;
    pdata_reg->data_io.push_back(data_io_tmp);
}
