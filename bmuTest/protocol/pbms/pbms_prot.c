/*
 * @Author: Ganing
 * @Date: 2020-07-02 18:47:55
 * @LastEditTime: 2020-07-03 14:28:20
 * @LastEditors: Ganing
 * @Description:
 * @FilePath: \FESS-BMS-A1\Project\App\src\pbms\pbms_prot.c
 * @(C) COPYRIGHT Cubenergy, Inc.
 */
#include "pbms_prot.h"
#include "pbms_data.h"
//#include "app_battery.h"
//#include "app_eeprom.h"
#include <stdio.h>

#define G_AI(x) SysData.PackData[x].SysAI.Mem
#define G_DI(x) SysData.PackData[x].SysSta.Mem
#define G_PARA  gsSysPar.Mem
/**
 * @description: 帧校验-求和取模0xFFFF，再取反加1
 * 跳过报文起始位
 * @param {buf}:全报文缓存 {len}:报文总长
 * @return:
 */
uint16_t fchksum(const uint8_t* buf, int len) {
    uint16_t chksum = 0;
    for (int i = 1; i < len; i++) {
        chksum += buf[i];
    }
    return (~(chksum & 0xFFFF) + 1);
}
/**
    @name: 长度校验-低3*4位求和取模0xF，再取反加1
    @desc:
    @msg:
    @param {len}:报文长度
    @return: 校验
*/
uint16_t lchksum(uint16_t len) {
    uint16_t chksum = 0;

    chksum = ((len >> 8) & 0x0F) + ((len >> 4) & 0x0F) + ((len >> 0) & 0x0F);
    return (~(chksum & 0xF) + 1) & 0xF;
}
uint8_t char2ascii(uint8_t x) {
    uint8_t ascii = 0;
    if (x <= 9) {
        ascii = x + '0';
    } else if ((x >= 0x0A) && (x <= 0x0F)) {
        ascii = x - 0x0A + 'A';
    }
    return ascii;
}
uint8_t hex2char(uint8_t c) {
    if ('0' <= c && c <= '9') return (uint8_t)(c - '0');
    if ('A' <= c && c <= 'F') return (uint8_t)(c - 'A' + 0xA);
    if ('a' <= c && c <= 'f') return (uint8_t)(c - 'a' + 0xa);
    return (uint8_t)(-1);
}
uint8_t hex2u8(uint8_t* buf) { return (((hex2char(*buf) & 0xF) << 0x4) | (hex2char(*(buf + 1)) & 0xF)); }
uint16_t hex2u16(uint8_t* buf) {
    return (((uint16_t)(hex2char(*buf) & 0xF) << 12) | ((uint16_t)(hex2char(*(buf + 1)) & 0xF) << 8) |
            ((uint16_t)(hex2char(*(buf + 2)) & 0xF) << 4) | (uint16_t)(hex2char(*(buf + 3)) & 0xF));
}
/**
 * @description: 添加uint8_t类型数据至buf，需先打包帧起始位
 * @param {buf}:需要添加的数据
 * @return:
 */
inline int pbms_u8pack(prot_config_t* c, uint8_t data) {
    if (!c->tx_buf_) return 0;
    c->tx_buf_[c->tx_len_++] = char2ascii((data >> 4) & 0x0F);
    c->tx_buf_[c->tx_len_++] = char2ascii((data >> 0) & 0x0F);
    return c->tx_len_;
}
/**
 * @description: 添加uint16_t类型数据至buf，需先打包帧起始位
 * @param {buf}:需要添加的数据
 * @return:
 */
inline int pbms_u16pack(prot_config_t* c, uint16_t data) {
    if (!c->tx_buf_) return 0;
    c->tx_buf_[c->tx_len_++] = char2ascii((data >> 12) & 0x0F);
    c->tx_buf_[c->tx_len_++] = char2ascii((data >> 8) & 0x0F);
    c->tx_buf_[c->tx_len_++] = char2ascii((data >> 4) & 0x0F);
    c->tx_buf_[c->tx_len_++] = char2ascii((data >> 0) & 0x0F);
    return c->tx_len_;
}
/**
 * @description: 打包帧头至buf
 * @param {type}
 * @return:
 */
int pbms_pack_head(prot_config_t* c, uint8_t cmd, uint8_t addr) {
    if (!c->tx_buf_) return 0;
    c->tx_len_ = 0;
    c->cmd = cmd;
    c->tx_buf_[c->tx_len_++] = PBMS_COM_FRAME_SOI;
    pbms_u8pack(c, PBMS_COM_FRAME_VER);
    pbms_u8pack(c, addr);
    pbms_u8pack(c, PBMS_COM_FRAME_CID1);
    pbms_u8pack(c, cmd);
    //帧长度占位
    pbms_u16pack(c, 0);
    return c->tx_len_;
}
/**
 * @description: 打包校验及帧结束符至buf
 * @param {type}
 * @return:
 */
int pbms_pack_tail(prot_config_t* c) {
    if (!c->tx_buf_) return 0;
    //取长度位置，校验长度并赋值
    uint8_t index = offsetof(ydn_frame_t, iLENGTH);
    uint16_t len_id = c->tx_len_ - offsetof(ydn_frame_t, DATAI);
    c->tx_buf_[index++] = char2ascii(lchksum(len_id) & 0x0F);
    c->tx_buf_[index++] = char2ascii((len_id >> 8) & 0x0F);
    c->tx_buf_[index++] = char2ascii((len_id >> 4) & 0x0F);
    c->tx_buf_[index++] = char2ascii((len_id >> 0) & 0x0F);
    //帧校验
    uint16_t chksum = fchksum(c->tx_buf_, c->tx_len_);
    pbms_u16pack(c, chksum);
    c->tx_buf_[c->tx_len_++] = PBMS_COM_FRAME_EOI;
    return c->tx_len_;
}
/**
 * @description: 生成报文
 * @param {type}
 * @return:
 */
int pbms_pack(prot_config_t* c, uint8_t cid2, uint8_t* info, uint16_t info_len) {
    if (!c->tx_buf_) return 0;
    if (info_len > PBMS_COM_INFO_MAX_LEN) return -1;
    uint8_t index = 0;
    c->cmd = cid2;
    c->tx_buf_[index++] = PBMS_COM_FRAME_SOI;
    c->tx_buf_[index++] = char2ascii((PBMS_COM_FRAME_VER >> 4) & 0x0F);
    c->tx_buf_[index++] = char2ascii((PBMS_COM_FRAME_VER >> 0) & 0x0F);
    c->tx_buf_[index++] = char2ascii((c->addr >> 4) & 0x0F);
    c->tx_buf_[index++] = char2ascii((c->addr >> 0) & 0x0F);
    c->tx_buf_[index++] = char2ascii((PBMS_COM_FRAME_CID1 >> 4) & 0x0F);
    c->tx_buf_[index++] = char2ascii((PBMS_COM_FRAME_CID1 >> 0) & 0x0F);
    c->tx_buf_[index++] = char2ascii((cid2 >> 4) & 0x0F);
    c->tx_buf_[index++] = char2ascii((cid2 >> 0) & 0x0F);
    uint16_t len_id = info_len * 2;
    c->tx_buf_[index++] = char2ascii(lchksum(len_id) & 0x0F);
    c->tx_buf_[index++] = char2ascii((len_id >> 8) & 0x0F);
    c->tx_buf_[index++] = char2ascii((len_id >> 4) & 0x0F);
    c->tx_buf_[index++] = char2ascii((len_id >> 0) & 0x0F);
    for (int i = 0; i < info_len; i++) {
        c->tx_buf_[index++] = char2ascii((info[i] >> 4) & 0x0F);
        c->tx_buf_[index++] = char2ascii((info[i] >> 0) & 0x0F);
    }
    uint16_t chksum = fchksum(c->tx_buf_, index);
    c->tx_buf_[index++] = char2ascii((chksum >> 12) & 0x0F);
    c->tx_buf_[index++] = char2ascii((chksum >> 8) & 0x0F);
    c->tx_buf_[index++] = char2ascii((chksum >> 4) & 0x0F);
    c->tx_buf_[index++] = char2ascii((chksum >> 0) & 0x0F);
    c->tx_buf_[index++] = PBMS_COM_FRAME_EOI;
    c->tx_len_ = index;
    return index;
}
/**
 * @description: 生成报文版本2,测试接口
 * @param {type}
 * @return:
 */
int pbms_pack2(prot_config_t* c, uint8_t cid2, uint8_t* info, uint16_t info_len) {
    if (!c->tx_buf_) return 0;
    if (info_len > PBMS_COM_INFO_MAX_LEN) return -1;
    c->cmd = cid2;
    pbms_pack_head(c, cid2, c->addr);
    for (int i = 0; i < info_len; i++) {
        pbms_u8pack(c, info[i]);
    }
    return pbms_pack_tail(c);
}
/**
 * @desc: 报文同步，获取一帧报文
 * @param {prot_config_t}
 * @param {uint8_t}
 * @param {int}
 * @return: 取得完成报文，则返回已处理的数据长度
 */
#define WAIT_EOI 1  //等待停止位
#define WAIT_SOI 0  //等待起始位
int pbms_check(prot_config_t* c, uint8_t* data, int len) {
    /* Receive data. */
    if (!data) return -1;
    static int frame_state = WAIT_SOI;
    for (int i = 0; i < len; i++) {
        uint8_t buf = data[i];
        switch (frame_state) {
            case WAIT_EOI:  //等待停止位
                if (buf == PBMS_COM_FRAME_EOI) {
                    frame_state = WAIT_SOI;
                    c->rx_buf_[c->rx_len_++] = buf;
                    //获取到完整帧，交由上层处理
                    //此处返回剩余报文偏移，以便下一次处理
                    return (i + 1);
                } else {
                    c->rx_buf_[c->rx_len_++] = buf;
                }
                //长度过长则舍弃
                if (c->rx_len_ >= PBMS_COM_MAX_LEN) {
                    frame_state = WAIT_SOI;
                }
                break;
            default:  //等待起始位
                if (buf == PBMS_COM_FRAME_SOI) {
                    frame_state = WAIT_EOI;
                    c->rx_len_ = 0;
                    c->rx_buf_[c->rx_len_++] = buf;
                }
                break;
        }
    }

    return 0;
}
/*=========================================================
 * 以下接口函数与实际数据相结合，移植需按协议修改
 *
 *
 */
/**
 * @name: pbms_reply
 * @desc: 请求报文解析响应，响应报文写入发送缓存
 * @msg:
 * @param {type}
 * @return:
 */
#include <string.h>
int pbms_reply(prot_config_t* c) {
    int ret = RTN_NORMAL;
    if (!c->rx_buf_) return 0;
    if (c->rx_buf_[0] != PBMS_COM_FRAME_SOI || c->rx_buf_[c->rx_len_ - 1] != PBMS_COM_FRAME_EOI) return -1;
    //校验，去除校验和结束符
    uint16_t chksum = fchksum(c->rx_buf_, c->rx_len_ - 5);
    uint16_t recv_chksum = hex2u16(&c->rx_buf_[c->rx_len_ - 5]);
    if (chksum != recv_chksum) return -2;
    //获取Addr
    uint8_t addr = hex2u8(&c->rx_buf_[3]);
    if (addr != c->addr) return -3;  //地址越限
    //获取CID2
    uint8_t cid2 = hex2u8(&c->rx_buf_[7]);
    int len = hex2u16(&c->rx_buf_[9]);
    if (((len >> 12) & 0xF) != lchksum(len & 0xFFF)) return -4;
    len = (len & 0xFFF);
    //传回INFO数据部分指针供上层解析
    uint8_t buf[PBMS_COM_MAX_LEN];
    memset(buf, 0, sizeof(buf));
    uint8_t info_len = 0;
    c->tx_len_ = 0;
    if (len == 0) {
        switch (cid2) {
            case CMD_VerInfo: {
                c->packet_pack(c, RTN_NORMAL, SoftVer, sizeof(SoftVer));
            } break;
            case CMD_BmsInfo: {
                c->packet_pack(c, RTN_NORMAL, G_PARA.BMS_SN, sizeof(G_PARA.BMS_SN));
            } break;
            case CMD_PackNum: {
                uint8_t* pData = &SysData.SysPackNum;
                buf[info_len++] = (*pData++);
                c->packet_pack(c, RTN_NORMAL, buf, info_len);
            } break;
            case CMD_RESET_Par: {
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
            } break;
            case CMD_GetBmsTim: {  // TODO:获取BMS时间
                buf[info_len++] = 20;
                buf[info_len++] = 7;
                buf[info_len++] = 2;
                buf[info_len++] = 17;
                buf[info_len++] = 53;
                buf[info_len++] = 44;
                c->packet_pack(c, RTN_NORMAL, buf, info_len);
            } break;
            case CMD_RD_COVPar: {
                uint16_t* pData = &G_PARA.u16COV_En;
                buf[info_len++] = (*pData++);
                for (int i = 0; i < 3; i++) {
                    buf[info_len++] = ((*pData) >> 0x08) & 0xFF;
                    buf[info_len++] = (*pData++) & 0xFF;
                }
                buf[info_len++] = (*pData++);
                c->packet_pack(c, RTN_NORMAL, buf, info_len);
            } break;
            case CMD_RD_POVPar: {
                uint16_t* pData = &G_PARA.u16POV_En;
                buf[info_len++] = (*pData++);
                for (int i = 0; i < 3; i++) {
                    buf[info_len++] = ((*pData) >> 0x08) & 0xFF;
                    buf[info_len++] = (*pData++) & 0xFF;
                }
                buf[info_len++] = (*pData++);
                c->packet_pack(c, RTN_NORMAL, buf, info_len);
            } break;
            case CMD_RD_CUVPar: {
                uint16_t* pData = &G_PARA.u16CUV_En;
                buf[info_len++] = (*pData++);
                for (int i = 0; i < 3; i++) {
                    buf[info_len++] = ((*pData) >> 0x08) & 0xFF;
                    buf[info_len++] = (*pData++) & 0xFF;
                }
                buf[info_len++] = (*pData++);
                c->packet_pack(c, RTN_NORMAL, buf, info_len);
            } break;
            case CMD_RD_PUVPar: {
                uint16_t* pData = &G_PARA.u16PUV_En;
                buf[info_len++] = (*pData++);
                for (int i = 0; i < 3; i++) {
                    buf[info_len++] = ((*pData) >> 0x08) & 0xFF;
                    buf[info_len++] = (*pData++) & 0xFF;
                }
                buf[info_len++] = (*pData++);
                c->packet_pack(c, RTN_NORMAL, buf, info_len);
            } break;
            case CMD_RD_OCCPar: {
                uint16_t* pData = &G_PARA.u16OCC_En;
                buf[info_len++] = (*pData++);
                for (int i = 0; i < 2; i++) {
                    buf[info_len++] = ((*pData) >> 0x08) & 0xFF;
                    buf[info_len++] = (*pData++) & 0xFF;
                }
                buf[info_len++] = (*pData++);
                c->packet_pack(c, RTN_NORMAL, buf, info_len);
            } break;
            case CMD_RD_MTPPar: {
                int16_t* pData = &G_PARA.u16MOT_En;
                buf[info_len++] = (*pData++);
                for (int i = 0; i < 3; i++) {
                    uint16_t temp = (*pData++) + 2730;
                    buf[info_len++] = (temp >> 0x08) & 0xFF;
                    buf[info_len++] = (temp)&0xFF;
                }
                buf[info_len++] = (*pData++);
                c->packet_pack(c, RTN_NORMAL, buf, info_len);
            } break;
            case CMD_RD_OCDPar: {
                uint16_t* pData = &G_PARA.u16OCD_En;
                buf[info_len++] = (*pData++);
                for (int i = 0; i < 2; i++) {
                    buf[info_len++] = ((*pData) >> 0x08) & 0xFF;
                    buf[info_len++] = (*pData++) & 0xFF;
                }
                buf[info_len++] = (*pData++);
                c->packet_pack(c, RTN_NORMAL, buf, info_len);
            } break;
            case CMD_RD_EVTPar: {
                int16_t* pData = &G_PARA.u16ETP_En;
                buf[info_len++] = (*pData++);
                for (int i = 0; i < 6; i++) {
                    uint16_t temp = (*pData++) + 2730;
                    buf[info_len++] = (temp >> 0x08) & 0xFF;
                    buf[info_len++] = (temp)&0xFF;
                }
                buf[info_len++] = (*pData++);
                c->packet_pack(c, RTN_NORMAL, buf, info_len);
            } break;
            case CMD_RD_SOCPar: {
                uint16_t* pData = &G_PARA.u16OCC2_Err;
                buf[info_len++] = ((*pData) >> 0x08) & 0xFF;
                buf[info_len++] = (*pData++) & 0xFF;
                buf[info_len++] = (*pData++);
                buf[info_len++] = ((*pData) >> 0x08) & 0xFF;
                buf[info_len++] = (*pData++) & 0xFF;
                buf[info_len++] = (*pData++);
                c->packet_pack(c, RTN_NORMAL, buf, info_len);
            } break;
            case CMD_RD_SOTPar: {
                uint16_t* pData = &G_PARA.u16SCE_Dly;
                buf[info_len++] = (*pData++);
                c->packet_pack(c, RTN_NORMAL, buf, info_len);
            } break;
            case CMD_RD_BALPar: {
                uint16_t* pData = &G_PARA.u16VBalON;
                buf[info_len++] = ((*pData) >> 0x08) & 0xFF;
                buf[info_len++] = (*pData++) & 0xFF;
                buf[info_len++] = ((*pData) >> 0x08) & 0xFF;
                buf[info_len++] = (*pData++) & 0xFF;
                c->packet_pack(c, RTN_NORMAL, buf, info_len);
            } break;
            case CMD_RD_SLPPar: {
                uint16_t* pData = &G_PARA.u16VCelSlp;
                buf[info_len++] = ((*pData) >> 0x08) & 0xFF;
                buf[info_len++] = (*pData++) & 0xFF;
                buf[info_len++] = ((*pData) >> 0x08) & 0xFF;
                buf[info_len++] = (*pData++) & 0xFF;
                c->packet_pack(c, RTN_NORMAL, buf, info_len);
            } break;
            case CMD_RD_PVICut: {
                uint16_t* pData = &G_PARA.u16VPckCut;
                buf[info_len++] = ((*pData) >> 0x08) & 0xFF;
                buf[info_len++] = (*pData++) & 0xFF;
                buf[info_len++] = ((*pData) >> 0x08) & 0xFF;
                buf[info_len++] = (*pData++) & 0xFF;
                buf[info_len++] = (*pData++) & 0xFF;
                c->packet_pack(c, RTN_NORMAL, buf, info_len);
            } break;
            case CMD_RD_HTPPar: {
                int16_t* pData = &G_PARA.u16HTP_En;
                buf[info_len++] = (*pData++);
                for (int i = 0; i < 6; i++) {
                    uint16_t temp = (*pData++) + 2730;
                    buf[info_len++] = (temp >> 0x08) & 0xFF;
                    buf[info_len++] = (temp)&0xFF;
                }
                buf[info_len++] = (*pData++);
                c->packet_pack(c, RTN_NORMAL, buf, info_len);
            } break;
            case CMD_RD_LTPPar: {
                int16_t* pData = &G_PARA.u16LTP_En;
                buf[info_len++] = (*pData++);
                for (int i = 0; i < 6; i++) {
                    uint16_t temp = (*pData++) + 2730;
                    buf[info_len++] = (temp >> 0x08) & 0xFF;
                    buf[info_len++] = (temp)&0xFF;
                }
                buf[info_len++] = (*pData++);
                c->packet_pack(c, RTN_NORMAL, buf, info_len);
            } break;
            case CMD_RD_ISTART: {
                uint16_t* pData = &G_PARA.u16IStart;
                buf[info_len++] = ((*pData) >> 0x08) & 0xFF;
                buf[info_len++] = (*pData++) & 0xFF;
                c->packet_pack(c, RTN_NORMAL, buf, info_len);
            } break;
            case CMD_RD_CapInf: {  //获取容量信息
                uint16_t* pData = &G_PARA.u16DesCap;
                for (int i = 0; i < 3; i++) {
                    buf[info_len++] = ((*pData) >> 0x08) & 0xFF;
                    buf[info_len++] = (*pData++) & 0xFF;
                }
                c->packet_pack(c, RTN_NORMAL, buf, info_len);
            } break;
            default:
                c->packet_pack(c, RTN_eICID2, NULL, 0);
                break;
        }
    } else if (len == 2) {
        uint8_t data = hex2u8(&c->rx_buf_[13]);
        switch (cid2) {
            case CMD_PackAI:
                buf[info_len++] = 0x00;  // INFO FLAG
                buf[info_len++] = data;
                buf[info_len++] = G_AI(data).uCellNum;
                uint16_t* uData = &G_AI(data).uCellV;
                for (int i = 0; i < G_AI(data).uCellNum; i++) {
                    buf[info_len++] = (uData[i] >> 0x08) & 0xFF;
                    buf[info_len++] = uData[i] & 0xFF;
                }
                buf[info_len++] = G_AI(data).uTemNum;
                int16_t* iData = &G_AI(data).iCellT;
                for (int i = 0; i < G_AI(data).uTemNum; i++) {
                    uint16_t temp = iData[i] + 2730;
                    buf[info_len++] = (temp >> 0x08) & 0xFF;
                    buf[info_len++] = temp & 0xFF;
                }
                iData = &G_AI(data).iPackIc;
                for (int i = 0; i < 3; i++) {
                    buf[info_len++] = (iData[i] >> 0x08) & 0xFF;
                    buf[info_len++] = iData[i] & 0xFF;
                }
                buf[info_len++] = G_AI(data).uUseRev;
                uData = &G_AI(data).uFulCap;
                for (int i = 0; i < 3; i++) {
                    buf[info_len++] = (uData[i] >> 0x08) & 0xFF;
                    buf[info_len++] = uData[i] & 0xFF;
                }
                c->packet_pack(c, RTN_NORMAL, buf, info_len);
                break;
            case CMD_PackALM:
                buf[info_len++] = 0x00;  // INFO FLAG
                buf[info_len++] = data;
                memcpy(buf + 2, &G_DI(data), SYS_STA_NUM);
                info_len += SYS_STA_NUM;
                c->packet_pack(c, RTN_NORMAL, buf, info_len);
                break;
            case CMD_CHGMosCtr: {  // TODO:充电MOS控制
                if (data) {
                    CLR_BIT(G_DI(addr).u8IndSta, DISP_CHG_FET);
                } else {
                    SET_BIT(G_DI(addr).u8IndSta, DISP_CHG_FET);
                }
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
            } break;
            case CMD_DHGMosCtr: {  // TODO:放电MOS控制
                if (data) {
                    CLR_BIT(G_DI(addr).u8IndSta, DISP_DISCHG_FET);
                } else {
                    SET_BIT(G_DI(addr).u8IndSta, DISP_DISCHG_FET);
                }
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
            } break;
            case CMD_Control: {  // TODO:控制操作
                switch (data) {
                    case 0x06:  //打开指示灯告警
                        CLR_BIT(G_DI(addr).u8CtrSta, CTRL_LED);
                        break;
                    case 0x07:  //关闭指示灯告警
                        SET_BIT(G_DI(addr).u8CtrSta, CTRL_LED);
                        break;
                    case 0x08:  //高档位限流
                        CLR_BIT(G_DI(addr).u8CtrSta, CTRL_CUR_LOW);
                        break;
                    case 0x09:  //低档位限流
                        SET_BIT(G_DI(addr).u8CtrSta, CTRL_CUR_LOW);
                        break;
                    case 0x0A:  //打开限流功能
                        CLR_BIT(G_DI(addr).u8CtrSta, CTRL_CUR_LIMIT);
                        break;
                    case 0x0B:  //关闭限流功能
                        SET_BIT(G_DI(addr).u8CtrSta, CTRL_CUR_LIMIT);
                        break;
                    case 0x0C:  //关闭蜂鸣器告警
                        CLR_BIT(G_DI(addr).u8CtrSta, CTRL_BEEP);
                        break;
                    case 0x0D:  //打开蜂鸣器告警
                        SET_BIT(G_DI(addr).u8CtrSta, CTRL_BEEP);
                        break;
                    default:
                        ret = RTN_eWR_RD;
                        break;
                }
                c->packet_pack(c, ret, NULL, 0);
            } break;
            case CMD_SLEEP: {  // TODO:执行休眠操作
                if (data) {
                    ;  //开启休眠
                }
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
            } break;
            case CMD_SetCelNum: {
                if (data) {
                    G_PARA.u16CellNM = data;  //设置电池串数
                }
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
            } break;
            case CMD_SET_DEFT: {  // TODO:设置默认值
                if (data) {
                    ;  //
                }
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
            } break;
            case CMD_WR_SOTPar: {
                G_PARA.u16SCE_Dly = data;
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
            } break;
            case CMD_SetICHGLm: {
                G_PARA.u16ICHGLm = data;
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
            } break;
            default:
                c->packet_pack(c, RTN_eICID2, NULL, 0);
                break;
        }
    } else if (len == 0x04) {
        uint8_t* pData = c->rx_buf_ + 13;
        uint16_t* pPara = NULL;
        switch (cid2) {
            case CMD_VREF_CEF: {  //电压基准校准
                pPara = &G_PARA.u16VolRef;
                (*pPara++) = hex2u16(pData);
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
                break;
            }
            case CMD_VSUM_CEF: {  //总电压校准
                pPara = &G_PARA.u16VPckCE;
                (*pPara++) = hex2u16(pData);
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
                break;
            }
            case CMD_ICHG_CEF: {  //充电电流校准
                pPara = &G_PARA.u16IpC_CE;
                (*pPara++) = hex2u16(pData);
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
                break;
            }
            case CMD_IDHG_CEF: {  //放电电流校准
                pPara = &G_PARA.u16IpD_CE;
                (*pPara++) = hex2u16(pData);
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
                break;
            }
            case CMD_IZER_CEF: {  //零点电流校准
                pPara = &G_PARA.u16IpZ_CE;
                (*pPara++) = hex2u16(pData);
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
                break;
            }
            case CMD_WR_ISTART: {  //写充电启动电流
                pPara = &G_PARA.u16IStart;
                (*pPara++) = hex2u16(pData);
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
                break;
            }
            case CMD_SetCycNum: {  //设置循环次数
                pPara = &G_PARA.u16CycNum;
                (*pPara++) = hex2u16(pData);
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
                break;
            }
            case CMD_DelSysSOE: {  // TODO:删除系统日志,写值0000
                uint16_t passwd = hex2u16(pData);
                if (passwd != 0x0) goto err;
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
                break;
            }
            case CMD_RD_SysSOE: {  // TODO:读取系统SOE,参数为第n条

                // uint16_t index = hex2u16(pData);
                c->packet_pack(c, RTN_eWR_RD, NULL, 0);
                break;
            }
            default:
                c->packet_pack(c, RTN_eICID2, NULL, 0);
                break;
        }
    } else {
        uint8_t* pData = c->rx_buf_ + 13;
        switch (cid2) {
            case CMD_WR_SLPPar: {
                if (len != 0x08) goto err;
                uint16_t* pPara = &G_PARA.u16VCelSlp;
                for (int i = 0; i < 2; i++) {
                    (*pPara++) = hex2u16(pData);
                    pData += 4;
                }
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
                break;
            }
            case CMD_WR_BALPar: {
                if (len != 0x08) goto err;
                uint16_t* pPara = &G_PARA.u16VBalON;
                for (int i = 0; i < 2; i++) {
                    (*pPara++) = hex2u16(pData);
                    pData += 4;
                }
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
                break;
            }
            case CMD_WR_HTPPar: {
                if (len != 0x1A) goto err;
                int16_t* pPara = &G_PARA.u16HTP_En;
                (*pPara++) = hex2u8(pData);
                pData += 2;
                for (int i = 0; i < 6; i++) {
                    (*pPara++) = hex2u16(pData) - 2730;
                    pData += 4;
                }
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
                break;
            }
            case CMD_WR_LTPPar: {
                if (len != 0x1A) goto err;
                int16_t* pPara = &G_PARA.u16LTP_En;
                (*pPara++) = hex2u8(pData);
                pData += 2;
                for (int i = 0; i < 6; i++) {
                    (*pPara++) = hex2u16(pData) - 2730;
                    pData += 4;
                }
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
                break;
            }
            case CMD_WR_EVTPar: {
                if (len != 0x1A) goto err;
                int16_t* pPara = &G_PARA.u16ETP_En;
                (*pPara++) = hex2u8(pData);
                pData += 2;
                for (int i = 0; i < 6; i++) {
                    (*pPara++) = hex2u16(pData) - 2730;
                    pData += 4;
                }
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
                break;
            }
            case CMD_WR_SOCPar: {
                if (len != 0x06) goto err;
                uint16_t* pPara = &G_PARA.u16OCC2_Err;
                (*pPara++) = hex2u16(pData);
                pData += 4;
                (*pPara++) = hex2u8(pData);
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
                break;
            }
            case CMD_WR_PVICut: {
                if (len != 0x0A) goto err;
                uint16_t* pPara = &G_PARA.u16VPckCut;
                for (int i = 0; i < 2; i++) {
                    (*pPara++) = hex2u16(pData);
                    pData += 4;
                }
                (*pPara++) = hex2u8(pData);
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
                break;
            }
            case CMD_WR_MTPPar: {
                if (len != 0x0E) goto err;
                int16_t* pPara = &G_PARA.u16MOT_En;
                (*pPara++) = hex2u8(pData);
                pData += 2;
                for (int i = 0; i < 3; i++) {
                    (*pPara++) = hex2u16(pData) - 2730;
                    pData += 4;
                }
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
                break;
            }
            case CMD_WR_OCCPar: {
                if (len != 0x0C) goto err;
                uint16_t* pPara = &G_PARA.u16OCC_En;
                (*pPara++) = hex2u8(pData);
                pData += 2;
                for (int i = 0; i < 2; i++) {
                    (*pPara++) = hex2u16(pData);
                    pData += 4;
                }
                (*pPara++) = hex2u8(pData);
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
                break;
            }
            case CMD_WR_OCDPar: {
                if (len != 0x0C) goto err;
                uint16_t* pPara = &G_PARA.u16OCD_En;
                (*pPara++) = hex2u8(pData);
                pData += 2;
                for (int i = 0; i < 2; i++) {
                    (*pPara++) = hex2u16(pData);
                    pData += 4;
                }
                (*pPara++) = hex2u8(pData);
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
                break;
            }
            case CMD_WR_CapInf: {
                if (len != 0x0C) goto err;
                uint16_t* pPara = &G_PARA.u16DesCap;
                for (int i = 0; i < 3; i++) {
                    (*pPara++) = hex2u16(pData);
                    pData += 4;
                }
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
                break;
            }
            case CMD_SetBmsTim: {
                if (len != 0x0C) goto err;
                // TODO: 设置BMS时间日期
                //          pPara      = &G_PARA.u16DesCap;
                //          for (int i = 0; i < 3; i++) {
                //            (*pPara++) = hex2u16(pData);
                //            pData += 4;
                //          }
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
                break;
            }
            case CMD_WrBmsSN: {
                if (len != 0x28) goto err;
                uint8_t* pPara = G_PARA.BMS_SN;
                for (unsigned int i = 0; i < SYS_SNI_NUM; i++) {
                    (*pPara++) = hex2u8(pData);
                    pData += 2;
                }
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
                break;
            }
            case CMD_WrPckSN: {
                if (len != 0x28) goto err;
                uint8_t* pPara = G_PARA.PCK_SN;
                for (unsigned int i = 0; i < SYS_SNI_NUM; i++) {
                    (*pPara++) = hex2u8(pData);
                    pData += 2;
                }
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
                break;
            }
            case CMD_WR_COVPar: {
                if (len != 0x10) goto err;
                uint16_t* pPara = &G_PARA.u16COV_En;
                (*pPara++) = hex2u8(pData);
                pData += 2;
                for (int i = 0; i < 3; i++) {
                    (*pPara++) = hex2u16(pData);
                    pData += 4;
                }
                (*pPara++) = hex2u8(pData);
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
                break;
            }
            case CMD_WR_CUVPar: {
                if (len != 0x10) goto err;
                uint16_t* pPara = &G_PARA.u16CUV_En;
                (*pPara++) = hex2u8(pData);
                pData += 2;
                for (int i = 0; i < 3; i++) {
                    (*pPara++) = hex2u16(pData);
                    pData += 4;
                }
                (*pPara++) = hex2u8(pData);
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
                break;
            }
            case CMD_WR_POVPar: {
                if (len != 0x10) goto err;
                uint16_t* pPara = &G_PARA.u16POV_En;
                (*pPara++) = hex2u8(pData);
                pData += 2;
                for (int i = 0; i < 3; i++) {
                    (*pPara++) = hex2u16(pData);
                    pData += 4;
                }
                (*pPara++) = hex2u8(pData);
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
                break;
            }
            case CMD_WR_PUVPar: {
                if (len != 0x10) goto err;
                uint16_t* pPara = &G_PARA.u16PUV_En;
                (*pPara++) = hex2u8(pData);
                pData += 2;
                for (int i = 0; i < 3; i++) {
                    (*pPara++) = hex2u16(pData);
                    pData += 4;
                }
                (*pPara++) = hex2u8(pData);
                c->packet_pack(c, RTN_NORMAL, NULL, 0);
                break;
            }
            default:
                c->packet_pack(c, RTN_eICID2, NULL, 0);
                break;
        }
    }
    return c->tx_len_;
err:  // 错误回复
    return c->packet_pack(c, RTN_eWR_RD, NULL, 0);
}
/**
 * @desc: 报文响应解析，响应报文写入发送缓存
 * @msg:
 * @param {type}
 * @return:
 */
int pbms_unpack(prot_config_t* c) {
    int ret = ErrUndef;
    if (!c->rx_buf_) return ErrUnInit;
    if (c->rx_len_ < 18) return ErrLength;
    if (c->rx_buf_[0] != PBMS_COM_FRAME_SOI || c->rx_buf_[c->rx_len_ - 1] != PBMS_COM_FRAME_EOI) return ErrFrame;
    //校验，去除校验和结束符
    uint16_t chksum = fchksum(c->rx_buf_, c->rx_len_ - 5);
    uint16_t recv_chksum = hex2u16(&c->rx_buf_[c->rx_len_ - 5]);
    if (chksum != recv_chksum) return ErrCrc;
    //获取Addr
    uint8_t addr = hex2u8(&c->rx_buf_[3]);
    if (addr != c->addr) return ErrAddr;  //地址越限
    //获取CID2
    uint8_t cid2 = hex2u8(&c->rx_buf_[7]);
    if (cid2 != RTN_NORMAL) return ErrCID2;
    int len = hex2u16(&c->rx_buf_[9]);
    if (((len >> 12) & 0xF) != lchksum(len & 0xFFF)) return ErrLength;
    len = (len & 0xFFF);
    //传回INFO数据部分指针供上层解析
    uint8_t* pData = c->rx_buf_ + 13;
    uint16_t* uData;
    int16_t* iData;
    uint8_t command;
    ret = RTN_NORMAL;
    switch (c->cmd) {
        case CMD_PackAI: {
            //        uint8_t info_flag = hex2u8(pData);
            if (len < 30) return ErrLen;
            pData += 2;
            command = hex2u8(pData);
            c->addr = command;
            pData += 2;
            uData = &G_AI(command).uCellNum;
            (*uData++) = hex2u8(pData);
            if (G_AI(command).uCellNum > SYS_MaxCellNum) {
                return ErrCellNum;
            }
            pData += 2;
            uData = G_AI(command).uCellV;
            for (int i = 0; i < G_AI(command).uCellNum; i++) {
                (*uData++) = hex2u16(pData);
                pData += 4;
            }
            uData = &G_AI(command).uTemNum;
            (*uData++) = hex2u8(pData);
            if (G_AI(command).uTemNum > SYS_MaxCellTempNum || G_AI(command).uTemNum < 3) {
                return ErrTempNum;
            }
            if ((5 + ((G_AI(command).uTemNum + G_AI(command).uCellNum + 6) * 2)) != (len / 2)) {
                return ErrLen;
            }
            pData += 2;
            iData = G_AI(command).iCellT;
            for (int i = 0; i < (G_AI(command).uTemNum - 2); i++) {
                (*iData++) = hex2u16(pData);
                pData += 4;
            }
            iData = &G_AI(command).iMosTem1;
            for (int i = 0; i < 2; i++) {
                (*iData++) = hex2u16(pData);
                pData += 4;
            }
            //电流，总电压,剩余容量
            iData = &G_AI(command).iPackIc;
            (*iData++) = (int16_t)hex2u16(pData);
            pData += 4;
            uData = &G_AI(command).uPackVc;
            for (int i = 0; i < 2; i++) {
                (*uData++) = hex2u16(pData);
                pData += 4;
            }
            //用户自定义个数
            (*uData++) = hex2u8(pData);
            pData += 2;
            for (int i = 0; i < 3; i++) {
                (*uData++) = hex2u16(pData);
                pData += 4;
            }
            ret = RTN_NORMAL;
        } break;
        case CMD_PackALM: {
            if (len < 28) return ErrLen;
            //            pData += 2;
            //            command = hex2u8(pData);
            //            pData += 2;
            //            uint8_t* uData = &G_DI(command).uCellNum;
            //            for (unsigned int i = 0; i < SYS_STA_NUM; i++) {
            //                (*uData++) = hex2u8(pData);
            //            }
            //            ret = RTN_NORMAL;
            //        uint8_t info_flag = hex2u8(pData);
            pData += 2;
            command = hex2u8(pData);
            c->addr = command;
            pData += 2;
            uint8_t* uData = &G_DI(command).uCellNum;
            (*uData++) = hex2u8(pData);
            if (G_DI(command).uCellNum > SYS_MaxCellNum) {
                return ErrCellNum;
            }
            pData += 2;
            uData = &G_DI(command).u8VAlm;
            for (int i = 0; i < G_DI(command).uCellNum; i++) {
                (*uData++) = hex2u8(pData);
                pData += 2;
            }
            uData = &G_DI(command).u8TemNum;
            (*uData++) = hex2u8(pData);
            if (G_DI(command).u8TemNum > SYS_MaxCellTempNum || G_DI(command).u8TemNum < 3) {
                return ErrTempNum;
            }
            //            if ((4 + ((G_DI(command).u8TemNum + G_DI(command).uCellNum + 12))) != (len / 2)) {
            //                return ErrLength;
            //            }
            pData += 2;
            uData = G_DI(command).u8TCAlm;
            for (int i = 0; i < (G_DI(command).u8TemNum - 2); i++) {
                (*uData++) = hex2u8(pData);
                pData += 2;
            }
            uData = &G_DI(command).u8TMAlm1;
            for (int i = 0; i < 2; i++) {
                (*uData++) = hex2u8(pData);
                pData += 2;
            }
            // Pack充电电流,Pack电压告警,Pack放电电流
            uData = &G_DI(command).u8IcAlm;
            for (int i = 0; i < 12; i++) {
                (*uData++) = hex2u8(pData);
                pData += 2;
            }
            ret = RTN_NORMAL;
        } break;
        case CMD_VerInfo: {
            len /= 2;
            memset(G_PARA.VerInfo,0,sizeof (G_PARA.VerInfo));
            len = len < sizeof(G_PARA.VerInfo) ? len : sizeof(G_PARA.VerInfo);
            for (int i = 0; i < len; i++) {
                G_PARA.VerInfo[i] = hex2u8(pData);
                pData += 2;
            }
            ret = RTN_NORMAL;
        } break;
        case CMD_BmsInfo: {
//            if (len < SYS_SNI_NUM*4) return ErrLen;
            len /= 2;
            memset(G_PARA.BMS_SN,0,sizeof (G_PARA.BMS_SN));
            memset(G_PARA.PCK_SN,0,sizeof (G_PARA.PCK_SN));
            len = len < (sizeof(G_PARA.BMS_SN)*2) ? len : (sizeof(G_PARA.BMS_SN)*2);
            for (int i = 0; i < len; i++) {
                if (i < len/2) {
                    G_PARA.BMS_SN[i] = hex2u8(pData);
                } else {
                    G_PARA.PCK_SN[i-len/2] = hex2u8(pData);
                }
                pData += 2;
            }
            ret = RTN_NORMAL;
        } break;
        case CMD_RD_COVPar: {
            if (len / 2 < 0x08) return ErrLen;
            G_PARA.u16COV_En = hex2u8(pData);
            pData += 2;
            G_PARA.u16COV_Alm = hex2u16(pData);
            pData += 4;
            G_PARA.u16COV_Err = hex2u16(pData);
            pData += 4;
            G_PARA.u16COV_OK = hex2u16(pData);
            pData += 4;
            G_PARA.u16COV_Dly = hex2u8(pData);
            ret = RTN_NORMAL;
        } break;
        case CMD_RD_POVPar: {
            if (len / 2 < 0x08) return ErrLen;
            G_PARA.u16POV_En = hex2u8(pData);
            pData += 2;
            G_PARA.u16POV_Alm = hex2u16(pData);
            pData += 4;
            G_PARA.u16POV_Err = hex2u16(pData);
            pData += 4;
            G_PARA.u16POV_OK = hex2u16(pData);
            pData += 4;
            G_PARA.u16POV_Dly = hex2u8(pData);
            ret = RTN_NORMAL;
        } break;
        case CMD_RD_CUVPar: {
            if (len / 2 < 0x08) return ErrLen;
            G_PARA.u16CUV_En = hex2u8(pData);
            pData += 2;
            G_PARA.u16CUV_Alm = hex2u16(pData);
            pData += 4;
            G_PARA.u16CUV_Err = hex2u16(pData);
            pData += 4;
            G_PARA.u16CUV_OK = hex2u16(pData);
            pData += 4;
            G_PARA.u16CUV_Dly = hex2u8(pData);
            ret = RTN_NORMAL;
        } break;
        case CMD_RD_PUVPar: {
            if (len / 2 < 0x08) return ErrLen;
            G_PARA.u16PUV_En = hex2u8(pData);
            pData += 2;
            G_PARA.u16PUV_Alm = hex2u16(pData);
            pData += 4;
            G_PARA.u16PUV_Err = hex2u16(pData);
            pData += 4;
            G_PARA.u16PUV_OK = hex2u16(pData);
            pData += 4;
            G_PARA.u16PUV_Dly = hex2u8(pData);
        } break;
        case CMD_RD_OCCPar: {
            if (len / 2 < 0x06) return ErrLen;
            G_PARA.u16OCC_En = hex2u8(pData);
            pData += 2;
            G_PARA.u16OCC_Alm = hex2u16(pData);
            pData += 4;
            G_PARA.u16OCC_Err = hex2u16(pData);
            pData += 4;
            G_PARA.u16OCC_Dly = hex2u8(pData);
        } break;
        case CMD_RD_OCDPar: {
            if (len / 2 < 0x06) return ErrLen;
            G_PARA.u16OCD_En = hex2u8(pData);
            pData += 2;
            G_PARA.u16OCD_Alm = hex2u16(pData);
            pData += 4;
            G_PARA.u16OCD_Err = hex2u16(pData);
            pData += 4;
            G_PARA.u16OCD_Dly = hex2u8(pData);
        } break;
        case CMD_RD_SOCPar: {
            if (len < 6) return ErrLen;
            //            G_PARA.u16OCC2_Err = hex2u16(pData);
            //            pData+=4;
            //            G_PARA.u16OCC2_Dly = hex2u8(pData);
            //            pData+=2;
            G_PARA.u16OCD2_Err = hex2u16(pData);
            pData += 4;
            G_PARA.u16OCD2_Dly = hex2u8(pData);
        } break;
        case CMD_RD_SOTPar: {
            if (len < 2) return ErrLen;
            G_PARA.u16SCE_Dly = hex2u8(pData);
        } break;
        case CMD_RD_MTPPar: {
            if (len / 2 < 0x07) return ErrLen;
            G_PARA.u16MOT_En = hex2u8(pData);
            pData += 2;
            G_PARA.u16MOT_Alm = hex2u16(pData);
            pData += 4;
            G_PARA.u16MOT_Err = hex2u16(pData);
            pData += 4;
            G_PARA.u16MOT_OK = hex2u16(pData);
        } break;
        case CMD_RD_EVTPar: {
            if (len < 26) return ErrLen;
            G_PARA.u16ETP_En = hex2u8(pData);
            pData += 2;
            G_PARA.u16LET_Alm = hex2u16(pData);
            pData += 4;
            G_PARA.u16LET_Err = hex2u16(pData);
            pData += 4;
            G_PARA.u16LET_OK = hex2u16(pData);
            pData += 4;
            G_PARA.u16HET_Alm = hex2u16(pData);
            pData += 4;
            G_PARA.u16HET_Err = hex2u16(pData);
            pData += 4;
            G_PARA.u16HET_OK = hex2u16(pData);
        } break;
        case CMD_RD_HTPPar: {
            if (len < 26) return ErrLen;
            G_PARA.u16HTP_En = hex2u8(pData);
            pData += 2;
            G_PARA.u16HTC_Alm = hex2u16(pData);
            pData += 4;
            G_PARA.u16HTC_Err = hex2u16(pData);
            pData += 4;
            G_PARA.u16HTC_OK = hex2u16(pData);
            pData += 4;
            G_PARA.u16HTD_Alm = hex2u16(pData);
            pData += 4;
            G_PARA.u16HTD_Err = hex2u16(pData);
            pData += 4;
            G_PARA.u16HTD_OK = hex2u16(pData);
        } break;
        case CMD_RD_LTPPar: {
            if (len < 26) return ErrLen;
            G_PARA.u16LTP_En = hex2u8(pData);
            pData += 2;
            G_PARA.u16LTC_Alm = hex2u16(pData);
            pData += 4;
            G_PARA.u16LTC_Err = hex2u16(pData);
            pData += 4;
            G_PARA.u16LTC_OK = hex2u16(pData);
            pData += 4;
            G_PARA.u16LTD_Alm = hex2u16(pData);
            pData += 4;
            G_PARA.u16LTD_Err = hex2u16(pData);
            pData += 4;
            G_PARA.u16LTD_OK = hex2u16(pData);
        } break;
        case CMD_RD_BALPar: {
            if (len < 8) return ErrLen;
            G_PARA.u16VBalON = hex2u16(pData);
            pData += 4;
            G_PARA.u16VbalDif = hex2u16(pData);
        } break;
        case CMD_RD_SLPPar: {
            if (len < 8) return ErrLength;
            G_PARA.u16VCelSlp = hex2u16(pData);
            pData += 4;
            G_PARA.u16SlpTime = hex2u16(pData);
        } break;
        case CMD_RD_PVICut: {
            if (len < 10) return ErrLen;
            G_PARA.u16VPckCut = hex2u16(pData);
            pData += 4;
            G_PARA.u16IPckCut = hex2u16(pData);
            pData += 4;
            G_PARA.u16LSocAlm = hex2u8(pData);
        } break;
        case CMD_RD_ISTART: {
            if (len < 4) return ErrLen;
            G_PARA.u16IStart = hex2u16(pData);
        } break;
        case CMD_RD_CapInf: {
            if (len < 12) return ErrLen;
            G_PARA.u16RemCap = hex2u16(pData);
            pData += 4;
            G_PARA.u16TalCap = hex2u16(pData);
            pData += 4;
            G_PARA.u16DesCap = hex2u16(pData);

        } break;
        case CMD_PackNum: {
            if (len < 2) return ErrLen;
            G_PARA.u16PckNM = hex2u8(pData);
        } break;
        case CMD_GetBmsTim: {
            if (len < 12) return ErrLen;
            for (int i = 0; i < 6; i++) {
                G_PARA.Date[i] = hex2u8(pData);
                pData += 2;
            }
        } break;
        default:
            break;
    }
    return ret;
}

int init_pbms_slave(prot_config_t* c, uint8_t* tx_buffer, uint8_t* rx_buffer) {
    c->rx_buf_ = rx_buffer;
    c->tx_buf_ = tx_buffer;
    c->rx_len_ = 0;
    c->tx_len_ = 0;
    c->cmd = 0;
    // c->addr = PBMS_COM_FRAME_ADR;
    c->addr = SysData.SW_AddrVAL;
    c->packet_check = pbms_check;
    c->packet_pack = pbms_pack;
    c->packet_unpack = pbms_reply;
    // init_default_para();
    return 0;
}
int init_pbms_master(prot_config_t* c, uint8_t* tx_buffer, uint8_t* rx_buffer) {
    c->rx_buf_ = rx_buffer;
    c->tx_buf_ = tx_buffer;
    c->rx_len_ = 0;
    c->tx_len_ = 0;
    c->cmd = 0;
    // c->addr = PBMS_COM_FRAME_ADR;
    c->addr = SysData.SW_AddrVAL;
    c->packet_pack = pbms_pack;
    c->packet_unpack = pbms_unpack;
    // init_default_para();
    return 0;
}
