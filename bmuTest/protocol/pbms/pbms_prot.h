/*
 * @Descripttion:
 * @version:
 * @Author: Ganing
 * @Date: 2020-05-28 14:11:19
 * @LastEditors: Please set LastEditors
 * @LastEditTime: 2020-07-03 10:31:44
 */
#ifndef __PBMS_PROT_H_
#define __PBMS_PROT_H_
#include <stddef.h>
#include <stdint.h>
//#include "common.h"
#ifdef __cplusplus
extern "C" {
#endif
/********* 协议层 **********/
typedef struct _prot_config {
    uint8_t* rx_buf_;
    int rx_len_;
    uint8_t* tx_buf_;
    int tx_len_;
    uint8_t cmd;
    uint8_t addr;  //地址
    //    NODE*    config;
    int config_len;
    int (*packet_check)(struct _prot_config* c, uint8_t* buf, int len);
    int (*packet_pack)(struct _prot_config* c, uint8_t cmd, uint8_t* info, uint16_t info_len);
    int (*packet_unpack)(struct _prot_config* c);
} prot_config_t;
/* YDN PACK */
typedef struct _ydn_pack_t {
    uint8_t chSOI;     //起始位标志(7EH)
    uint8_t chVER;     //协议版本号
    uint8_t chADR;     //设备地址描述（1～254，0、255保留）
    uint8_t chCID1;    //控制标识码（设备类型描述）如:
    uint8_t unCID2;    //命令信息和响应信息
    uint16_t iLENGTH;  //数据域内容长度(ASCII字节数)
    uint16_t iCHKSUM;  //校验和码
    uint8_t chEOI;     //结束码(0dH)
    uint8_t DATAI[0];  //数据域
} ydn_pack_t;
/* YDN FRAME DATA */
typedef struct _ydn_frame_t {
    uint8_t chSOI;       //起始位标志(7EH)
    uint8_t chVER[2];    //协议版本号
    uint8_t chADR[2];    //设备地址描述（1～254，0、255保留）
    uint8_t chCID1[2];   //控制标识码（设备类型描述）如:
    uint8_t unCID2[2];   //命令信息和响应信息
    uint8_t iLENGTH[4];  //数据域内容长度(ASCII字节数)
    uint8_t iCHKSUM[4];  //校验和码
    uint8_t chEOI;       //结束码(0dH)
    uint8_t DATAI[0];    //数据域
} ydn_frame_t;
/* frame header  */
#define PBMS_COM_FRAME_SOI  (0x7E)
#define PBMS_COM_FRAME_VER  (0x25)
#define PBMS_COM_FRAME_ADR  (0x00)  //主站
#define PBMS_COM_FRAME_CID1 (0x46)  //铁锂电池
#define PBMS_COM_FRAME_EOI  (0x0D)

#define PBMS_COM_INFO_MAX_LEN (119)  //最大数据长度（LENID/2）
#define PBMS_COM_MAX_LEN      (256)  //最大报文长度
enum CID2_CMD {
    // CID2命令定义
    CMD_PackAI = 0x42,   //获取PACK模拟量
    CMD_PackALM = 0x44,  //获取PACK告警量

    CMD_PackNum = 0x90,    //获取PACK数量/确认PACK地址
    CMD_Control = 0x99,    //控制命令
    CMD_CHGMosCtr = 0x9A,  //充电MOSFET控制
    CMD_DHGMosCtr = 0x9B,  //放电MOSFET控制
    CMD_SLEEP = 0x9C,      //休眠控制

    CMD_RD_SLPPar = 0xA0,  //读取休眠参数
    CMD_RD_SysSOE = 0xA1,  //读取系统SOE
    CMD_RESET_Par = 0xA4,  //参数恢复默认值
    CMD_SetICHGLm = 0xA5,  //设置间隙式充电门限
    CMD_RD_CapInf = 0xA6,  //获取PACK容量信息
    CMD_WR_CapInf = 0xA7,  //设置容量信息
    CMD_WR_SLPPar = 0xA8,  //写休眠参数
    CMD_VREF_CEF = 0xA9,   //电压基准校准
    CMD_IZER_CEF = 0xAA,   //零点电流校准
    CMD_IDHG_CEF = 0xAB,   //放电电流校准
    CMD_ICHG_CEF = 0xAC,   //充电电流校准
    CMD_VSUM_CEF = 0xAD,   //总电压校准
    CMD_WR_PVICut = 0xAE,  //写截止电压和电流
    CMD_RD_PVICut = 0xAF,  //读截止电压和电流

    CMD_GetBmsTim = 0xB1,  //获取BMS时间日期
    CMD_SetBmsTim = 0xB2,  //设置BMS时间日期
    CMD_DelSysSOE = 0xB3,  //删除系统日志
    CMD_SetCelNum = 0xB4,  //设置电池串数
    CMD_WR_BALPar = 0xB5,  //写均衡参数
    CMD_RD_BALPar = 0xB6,  //读均衡参数
    CMD_WR_PackNM = 0xB7,  //写Pack数量
    CMD_SetCycNum = 0xBD,  //设置循环次数

    CMD_VerInfo = 0xC1,  //获取软件版本信息
    CMD_BmsInfo = 0xC2,  //获取BMS产品信息
    CMD_WrBmsSN = 0xC3,  //写入BMS S/N
    CMD_WrPckSN = 0xC4,  //写入PCK S/N

    CMD_WR_COVPar = 0xD0,  //写单体过充配置参数
    CMD_RD_COVPar = 0xD1,  //读单体过充配置参数
    CMD_WR_CUVPar = 0xD2,  //写单体过放配置参数
    CMD_RD_CUVPar = 0xD3,  //读单体过放配置参数
    CMD_WR_POVPar = 0xD4,  //写Pack过充配置参数
    CMD_RD_POVPar = 0xD5,  //读Pack过充配置参数
    CMD_WR_PUVPar = 0xD6,  //写Pack过放配置参数
    CMD_RD_PUVPar = 0xD7,  //读Pack过放配置参数
    CMD_WR_OCCPar = 0xD8,  //写充电过流配置参数
    CMD_RD_OCCPar = 0xD9,  //读充电过流配置参数
    CMD_WR_OCDPar = 0xDA,  //写放电过流配置参数
    CMD_RD_OCDPar = 0xDB,  //读放电过流配置参数
    CMD_WR_HTPPar = 0xDC,  //写高温保护参数
    CMD_RD_HTPPar = 0xDD,  //读高温保护参数
    CMD_WR_LTPPar = 0xDE,  //写低温保护参数
    CMD_RD_LTPPar = 0xDF,  //读低温保护参数

    CMD_WR_MTPPar = 0xE0,  //写Mos温度保护参数
    CMD_RD_MTPPar = 0xE1,  //读Mos温度保护参数
    CMD_WR_SOCPar = 0xE2,  //写短路电流(电流保护2?)保护参数 0096 04?
    CMD_RD_SOCPar = 0xE3,  //读短路电流(电流保护2?)保护参数
    CMD_WR_SOTPar = 0xE4,  //写短路延时参数 0C?
    CMD_RD_SOTPar = 0xE5,  //读短路延时参数
    CMD_WR_EVTPar = 0xE6,  //写环境温度保护参数
    CMD_RD_EVTPar = 0xE7,  //读环境温度保护参数
    CMD_RD_ISTART = 0xED,  //读取充电启动电流
    CMD_WR_ISTART = 0xEE,  //写充电启动电流

    CMD_SET_DEFT = 0xFA,  //设置默认值
};

enum CID2_RTN {
    RTN_NORMAL = 0x00,  //正常
    RTN_RESEV1 = 0x01,  //预留1-地址错误
    RTN_eDATAI = 0x02,  // DATA INFO长度错误
    RTN_eLHSUM = 0x03,  // LCHKSUM错误
    RTN_eICID2 = 0x04,  // CID2无效
    RTN_RESEV2 = 0x05,  //预留2-读Pack COMMAND错误
    RTN_RESEV3 = 0x06,  //预留3
    RTN_eWR_RD = 0x09,  //操作或写入错误
};

enum CodeRTN {
    CodeOK = 0,
    ErrFrame = -1,
    ErrCrc = -2,
    ErrAddr = -3,
    ErrLength = -4,
    ErrCID2 = -5,
    ErrCellNum = -6,
    ErrTempNum = -7,
    ErrLen = -8,
    ErrUnCID = -9,
    ErrUnInit = -253,
    ErrUndef = -254,
};

uint8_t hex2u8(uint8_t* buf);
uint16_t hex2u16(uint8_t* buf);
#define CPL_BIT(value, bit) (value ^= (0x01U << bit))   //取反指定位
#define SET_BIT(value, bit) (value |= (0x01U << bit))   //置位指定位
#define CLR_BIT(value, bit) (value &= ~(0x01U << bit))  //清零指定位
#define GET_BIT(value, bit) (value & (0x01U << bit))    //读取指定位
int init_pbms_slave(prot_config_t* c, uint8_t* tx_buffer, uint8_t* rx_buffer);
int init_pbms_master(prot_config_t* c, uint8_t* tx_buffer, uint8_t* rx_buffer);
#define TEST 0
#if (TEST)
int pbms_test();
#endif
#ifdef __cplusplus
}
#endif
#endif  // __PBMS_H_
