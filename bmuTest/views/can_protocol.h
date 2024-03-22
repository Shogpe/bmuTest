/*******************************************************************************
*         Copyright(c) 2017-2018, GreenPower Technology Co., Ltd.
*                        ALL RIGHTS RESERVED
*
*  PRODUCT  : CMU
*
*  FILENAME : can_protocol.h
*
*  CREATOR  : Summer
*
*  VERSION  : V1.00
*
*  DATE     : 2018-03-05
*
*  PURPOSE	: BMU and SBMS communication protocol module

*  HISTORY	:
   1. Date:
      Author:
      Version:
      Modification:
   2. ...

********************************************************************************/

/*=============================================================================*
 *                                  EXTERNS
 *==============================================================================*/
#ifndef __CAN_PROTOCOL_H__
#define __CAN_PROTOCOL_H__

/*
********************************************************************************
*                               INCLUDE FILES
********************************************************************************
*/
#if 0
#include <stm32f4xx_can.h>
#endif
#include <stdint.h>
//#include "type.h"
#include "drivers/CanAdapter/can_message.h"
/*
********************************************************************************
*                            BMS protocol number
********************************************************************************
*/
#define BMSP_PROTNO 0x60U  // CAN通信协议号-BMS
#define RFBP_PROTNO 0xD8U  // CAN协议号-第一包请求
#define RNBP_PROTNO 0xD9U  // CAN协议号-下一包请求
#define BDTP_PROTNO 0xDAU  //触发升级命令
#define RSNP_PROTNO 0xDBU  // CAN通信协议号-RSNP
#define RBVP_PROTNO 0xDCU  // CAN协议号-请求版本
#define QTBL_PROTNO 0xDDU  // CAN协议号-退出Boot

#define BMSP_PTP_PEER2PEER 0x01  //点对点通信
#define BMSP_PTP_BROADCAST 0x00  //广播包

#define BMSP_CNT_LASTFRAME 0x00  //最后帧
#define BMSP_CNT_MIDDFRAME 0x01  //中间帧

/*
********************************************************************************
*                                 Address
********************************************************************************
*/
#define BMS_CAN_ADDR 0xF0


/*
********************************************************************************
*                              Message type
********************************************************************************
*/
#define BMSP_MSGTYPE_BYTE_GET       0x00  //综合命令1 按字节读取数据
#define BMSP_MSGTYPE_BYTE_GET_REPLY 0x08  //应答请求

#define BMSP_MSGTYPE_BIT_GET       0x01  //综合命令2 按位读取数据
#define BMSP_MSGTYPE_BIT_GET_REPLY 0x09  //按位读取数据应答

#define BMSP_MSGTYPE_BYTE_SET       0x02  //按字节设置数据
#define BMSP_MSGTYPE_BYTE_SET_REPLY 0x0A  //应答设置

#define BMSP_MSGTYPE_BYTE_READ       0x03  //读取按字节设置的数据
#define BMSP_MSGTYPE_BYTE_READ_REPLY 0x0B  //读取按字节设置的数据应答

/*
********************************************************************************
*                               Value type
********************************************************************************
*/
#define BMSP_VALUE_BATT_CURR     0x000  //读取电池包总电流
#define BMSP_VALUE_BUS_VOLT_POLE 0x001  //读取电池包总电压、极柱温度

#define BMSP_VALUE_TEMP1_3   0x002  //读取电池包温度1-3
#define BMSP_VALUE_TEMP4_6   0x003  //读取电池包温度4-6
#define BMSP_VALUE_TEMP7_9   0x004  //读取电池包温度7-9
#define BMSP_VALUE_TEMP10_12 0x005  //读取电池包温度10-12

#define BMSP_VALUE_BMU_OW_STATUS 0x006  //读取BMU 采样线连接状态

#define BMSP_VALUE_V_CELL1_3   0x007  //读取单体电池1-3电压
#define BMSP_VALUE_V_CELL4_6   0x008  //读取单体电池4-6电压
#define BMSP_VALUE_V_CELL7_9   0x009  //读取单体电池7-9电压
#define BMSP_VALUE_V_CELL10_12 0x00A  //读取单体电池10-12电压
#define BMSP_VALUE_V_CELL13_15 0x00B  //读取单体电池13-15电压
#define BMSP_VALUE_V_CELL16_18 0x00C  //读取单体电池16-18电压
#define BMSP_VALUE_V_CELL19_21 0x00D  //读取单体电池19-21电压
#define BMSP_VALUE_V_CELL22_24 0x00E  //读取单体电池22-24电压
#define BMSP_VALUE_V_CELL25_27 0x00F  //读取单体电池25-27电压
#define BMSP_VALUE_V_CELL28_30 0x010  //读取单体电池28-30电压

#define BMSP_VALUE_CHG_CELL1_3      0x011  //读取单体电池1-3电压
#define BMSP_VALUE_CHG_CELL4_6      0x012  //读取单体电池4-6电压
#define BMSP_VALUE_CHG_CELL7_9      0x013  //读取单体电池7-9电压
#define BMSP_VALUE_CHG_CELL10_12    0x014  //读取单体电池10-12电压
#define BMSP_VALUE_CHG_CELL13_15    0x015  //读取单体电池13-15电压
#define BMSP_VALUE_CHG_CELL16_18    0x016  //读取单体电池16-18电压
#define BMSP_VALUE_DISCHG_CELL1_3   0x017
#define BMSP_VALUE_DISCHG_CELL4_6   0x018
#define BMSP_VALUE_DISCHG_CELL7_9   0x019
#define BMSP_VALUE_DISCHG_CELL10_12 0x020
#define BMSP_VALUE_DISCHG_CELL13_15 0x021
#define BMSP_VALUE_DISCHG_CELL16_18 0x022

#define BMSP_VALUE_BALANCE_STATUS 0x101  //读取电池均衡状态
#define BMSP_VALUE_BMU_VERSION    0x102  //读取BMU硬软件版本
#define BMSP_VALUE_BMU_RUN_STATE  0x103  //读取BMU运行状态

#define BMSP_VALUE_BALANCE_MODE_SETUP  0x200  //均衡模式设置、CELL32~CELL1均衡控制
#define BMSP_VALUE_BALANCE_CLEAR       0x201  // 清除通道故障
#define BMSP_VALUE_VOLTAGE_NUM         0x207  // 电压采样数量
#define BMSP_VALUE_TEMP_NUM            0x208  // 温度采样数量
#define BMSP_VALUE_READ_ADDR_TRIGGER   0xFE0  //广播读取编码+地址
#define BMSP_VALUE_CODE_UPDATE_TRIGGER 0xFDD  //触发升级控制


/*
********************************************************************************
*                              并充和液冷相关
********************************************************************************
*/
#define BMSP_MSG_PACK_SUMMARY_INFO_1            0x00    //PACK概要信息1
#define BMSP_MSG_PACK_SUMMARY_INFO_2            0x01    //PACK概要信息2

#define BMSP_MSG_CELL_SUMMARY_INFO              0x02    //单体概要信息

#define BMSP_MSG_TEMP_SUMMARY_INFO              0x03    //温度概要信息

#define BMSP_MSG_BALANCE_SUMMARY_STATUS_1       0x08    //均衡概要状态信息1
#define BMSP_MSG_BALANCE_SUMMARY_STATUS_2       0x09    //均衡概要状态信息2
#define BMSP_MSG_BALANCE_SUMMARY_STATUS_3       0x0A    //均衡概要状态信息3
#define BMSP_MSG_BALANCE_SUMMARY_STATUS_4       0x0B    //均衡概要状态信息4

#define BMSP_MSG_V_CELL1_4                      0x10    //读取单体电池1-4电压
#define BMSP_MSG_V_CELL5_8                      0x11    //读取单体电池5-8电压
#define BMSP_MSG_V_CELL9_12                     0x12    //读取单体电池9-12电压
#define BMSP_MSG_V_CELL13_16                    0x13    //读取单体电池13-16电压
#define BMSP_MSG_V_CELL17_20                    0x14    //读取单体电池17-20电压
#define BMSP_MSG_V_CELL21_24                    0x15    //读取单体电池21-24电压
#define BMSP_MSG_V_CELL25_28                    0x16    //读取单体电池25-28电压
#define BMSP_MSG_V_CELL29_32                    0x17    //读取单体电池29-32电压
#define BMSP_MSG_V_CELL33_36                    0x18    //读取单体电池33-36电压
#define BMSP_MSG_V_CELL37_40                    0x19    //读取单体电池37-40电压
#define BMSP_MSG_V_CELL41_44                    0x1A    //读取单体电池41-44电压
#define BMSP_MSG_V_CELL45_48                    0x1B    //读取单体电池45-48电压
#define BMSP_MSG_V_CELL49_52                    0x1C    //读取单体电池49-52电压
#define BMSP_MSG_V_CELL53_56                    0x1D    //读取单体电池53-56电压
#define BMSP_MSG_V_CELL57_60                    0x1E    //读取单体电池57-60电压
#define BMSP_MSG_V_CELL61_64                    0x1F    //读取单体电池61-64电压

#define BMSP_MSG_TEMP1_4                        0x28    //读取电池包温度1-4
#define BMSP_MSG_TEMP5_8                        0x29    //读取电池包温度5-8
#define BMSP_MSG_TEMP9_12                       0x2A    //读取电池包温度9-12
#define BMSP_MSG_TEMP13_16                      0x2B    //读取电池包温度13-16
#define BMSP_MSG_TEMP17_20                      0x2C    //读取电池包温度17-20
#define BMSP_MSG_TEMP21_24                      0x2D    //读取电池包温度21-24
#define BMSP_MSG_TEMP25_28                      0x2E    //读取电池包温度25-28
#define BMSP_MSG_TEMP29_32                      0x2F    //读取电池包温度29-32
#define BMSP_MSG_TEMP33_36                      0x30    //读取电池包温度33-36
#define BMSP_MSG_TEMP37_40                      0x31    //读取电池包温度37-40
#define BMSP_MSG_TEMP41_44                      0x32    //读取电池包温度41-44
#define BMSP_MSG_TEMP45_48                      0x33    //读取电池包温度45-48
#define BMSP_MSG_TEMP49_52                      0x34    //读取电池包温度49-52
#define BMSP_MSG_TEMP53_56                      0x35    //读取电池包温度53-56
#define BMSP_MSG_TEMP57_60                      0x36    //读取电池包温度57-60
#define BMSP_MSG_TEMP61_64                      0x37    //读取电池包温度61-64

#define BMSP_MSG_CELL_CHG_CAP1_4                0x50    //读取单体电池充电电量1-4
#define BMSP_MSG_CELL_CHG_CAP5_8                0x51    //读取单体电池充电电量5-8
#define BMSP_MSG_CELL_CHG_CAP9_12               0x52    //读取单体电池充电电量9-12
#define BMSP_MSG_CELL_CHG_CAP13_16              0x53    //读取单体电池充电电量13-16
#define BMSP_MSG_CELL_CHG_CAP17_20              0x54    //读取单体电池充电电量17-20
#define BMSP_MSG_CELL_CHG_CAP21_24              0x55    //读取单体电池充电电量21-24
#define BMSP_MSG_CELL_CHG_CAP25_28              0x56    //读取单体电池充电电量25-28
#define BMSP_MSG_CELL_CHG_CAP29_32              0x57    //读取单体电池充电电量29-32
#define BMSP_MSG_CELL_CHG_CAP33_36              0x58    //读取单体电池充电电量33-36
#define BMSP_MSG_CELL_CHG_CAP37_40              0x59    //读取单体电池充电电量37-40
#define BMSP_MSG_CELL_CHG_CAP41_44              0x5A    //读取单体电池充电电量41-44
#define BMSP_MSG_CELL_CHG_CAP45_48              0x5B    //读取单体电池充电电量45-48
#define BMSP_MSG_CELL_CHG_CAP49_52              0x5C    //读取单体电池充电电量49-52
#define BMSP_MSG_CELL_CHG_CAP53_56              0x5D    //读取单体电池充电电量53-56
#define BMSP_MSG_CELL_CHG_CAP57_60              0x5E    //读取单体电池充电电量57-60
#define BMSP_MSG_CELL_CHG_CAP61_64              0x5F    //读取单体电池充电电量61-64

#define BMSP_MSG_CELL_DSG_CAP1_4                0x70    //读取单体电池放电电量1-4
#define BMSP_MSG_CELL_DSG_CAP5_8                0x71    //读取单体电池放电电量5-8
#define BMSP_MSG_CELL_DSG_CAP9_12               0x72    //读取单体电池放电电量9-12
#define BMSP_MSG_CELL_DSG_CAP13_16              0x73    //读取单体电池放电电量13-16
#define BMSP_MSG_CELL_DSG_CAP17_20              0x74    //读取单体电池放电电量17-20
#define BMSP_MSG_CELL_DSG_CAP21_24              0x75    //读取单体电池放电电量21-24
#define BMSP_MSG_CELL_DSG_CAP25_28              0x76    //读取单体电池放电电量25-28
#define BMSP_MSG_CELL_DSG_CAP29_32              0x77    //读取单体电池放电电量29-32
#define BMSP_MSG_CELL_DSG_CAP33_36              0x78    //读取单体电池放电电量33-36
#define BMSP_MSG_CELL_DSG_CAP37_40              0x79    //读取单体电池放电电量37-40
#define BMSP_MSG_CELL_DSG_CAP41_44              0x7A    //读取单体电池放电电量41-44
#define BMSP_MSG_CELL_DSG_CAP45_48              0x7B    //读取单体电池放电电量45-48
#define BMSP_MSG_CELL_DSG_CAP49_52              0x7C    //读取单体电池放电电量49-52
#define BMSP_MSG_CELL_DSG_CAP53_56              0x7D    //读取单体电池放电电量53-56
#define BMSP_MSG_CELL_DSG_CAP57_60              0x7E    //读取单体电池放电电量57-60
#define BMSP_MSG_CELL_DSG_CAP61_64              0x7F    //读取单体电池放电电量61-64

#define BMSP_MSG_BALANCE_STATUS                 0x40    //单体均衡状态
#define BMSP_MSG_CELL_WIRE_STATUS               0x41    //采样线束状态
#define BMSP_MSG_BMU_VERSION                    0x42    //读取BMU硬软件版本
#define BMSP_MSG_GET_BMU_SN                     0x43    //读取BMU条码信息
#define BMSP_MSG_BTL_VERSION                    0x44    //读取bootloader版本号

//------------------------------------------------------------------------------------------
//综合命令
#define BMSP_MSG_GENERAL_CMD                    0xD0    //通用命令
#define BMSP_MSG_SET_BALANCE_MODE               0xD3    //均衡模式设置
#define BMSP_MSG_SET_BMU_SN                     0xD8    //写BMU条码信息

#define BMSP_MSG_BMU_ADDR_CMD                   0xFE    //BMU CAN通信地址命令

//控制命令
#define BMSP_CMD_SET_CURR_INFO                  0xA1    //下发电池包总电流
#define BMSP_CMD_SLEEP_MODE                     0xA2    //休眠模式
#define BMSP_CMD_RESET_BMU_TRIGGER              0xA3    //复位BMU控制
#define BMSP_CMD_CODE_UPDATE_TRIGGER            0xA4    //触发升级控制
#define BMSP_CMD_CAN_ADDR_AUTO                  0xA5    //自动寻址
#define BMSP_CMD_SW_ADDR_OPERATE                0xA6    //拨码地址操作

//参数设置
#define BMSP_CMD_SET_BALANCE_PARA               0xB1    //均衡参数设置
#define BMSP_CMD_SET_COEFF_CELL_VOLT            0xB2    //校准单体电压
#define BMSP_CMD_SET_COEFF_PACK_TEMP            0xB3    //校准温度
#define BMSP_CMD_SYS_PARA_RESET_DEFAULT         0xB4    //系统配置参数恢复默认
#define BMSP_CMD_COEFF_PARA_RESET_DEFAULT       0xB5    //校准参数恢复默认
#define BMSP_CMD_BALANCE_PARA_RESET_DEFAULT     0xB6    //均衡参数恢复默认
#define BMSP_CMD_SET_CAN_ADDR                   0xB7    //写当前BMUCAN通信地址

//主动均衡相关
#define BMSP_CMD_CLEAR_RUN_INFO                 0xC0    //清除运行统计信息
#define BMSP_CMD_CLEAR_BAL_ERRO                 0xC1    //清除均衡通道故障
#define BMSP_CMD_SET_COEFF_VP                   0xC2    //校准原边均衡母线电压
#define BMSP_CMD_SET_COEFF_DCDC_VOLT            0xC3    //校准DC-DC电池电压
#define BMSP_CMD_SET_COEFF_IP_ZERO              0xC4    //校准原边母线电流零点
#define BMSP_CMD_SET_COEFF_POS_IP               0xC5    //校准原边母线正向电流
#define BMSP_CMD_SET_COEFF_NEG_IP               0xC6    //校准原边母线负向电流
#define BMSP_CMD_SET_COEFF_IB_ZERO              0xC7    //校准DC-DC电池电流零点

//调试用信息
#define BMSP_CMD_GET_CAN_ADDR                   0xC1    //广播获取BMU CAN通信地址

//主动上传
#define BMSP_MSG_UPLOAD_DATA                    0xFE    //BMU主动上传数据

/*
********************************************************************************
*                                 Error type
********************************************************************************
*/
#define BMSP_ERR_OK                0x00  //无错误，正常响应
#define BMSP_ERR_FRAME_WRONG       0x01  //帧格式不正确
#define BMSP_ERR_NODE_INVALID      0x02  //节点地址无效
#define BMSP_ERR_COMMAND_INCORRECT 0x03  //命令无效
#define BMSP_ERR_CRC_FAILED        0x04  //数据校验错误

#define BMSP_KEY_TRIGGER_CODE1 0xAA55  //触发升级 确认码1
#define BMSP_KEY_TRIGGER_CODE2 0xFFDD  //触发升级 确认码2
#define BMSP_KEY_TRIGGER_CODE3 0x55AA  //触发升级 确认码3

/* CAN ID结构体
 * ---------------------------------------------------------------*/
typedef struct {
    uint8_t ProtoNo;  //协议号
    uint8_t ErrType;  //错误类型3bit
    uint8_t PTP;      // PTP=1点对点通信，0:广播通信 1bit
    uint8_t CNT;      // CNT=1还有后续帧,0:最后1帧数据 1bit
    uint8_t SrcAddr;  //源地址
    uint8_t DstAddr;  //目的地址
} Msg_ID_Typedef;

/* CAN消息结构体(包括CAN-ID和Message)
 * -----------------------------------------*/
typedef struct {
    Msg_ID_Typedef id;

    uint8_t u8MsgType;      //信息类型4bit
    uint16_t u16ValueType;  //命令信息类型 4bit+8bit
    uint8_t u8Data[6];      //数据缓存区6字节
} Packet_Typedef;

typedef struct
{
    uint8_t idHeader;       //包括优先权P，默认110，扩展数据也EDP,默认0
    uint8_t idNext;         //是否包含下一帧数据，1包含，0最后一帧
    uint8_t idMsgType;      //帧标识
    uint8_t idDstAddr;      //目的地址
    uint8_t idSrcAddr;      //源地址

    uint8_t u8Data[8];      //数据缓存区8字节
} PacketA00_Typedef;

#ifdef __cplusplus
extern "C" {
#endif
/* CAN协议接口
 * ----------------------------------------------------------------*/
typedef struct {
    uint8_t (*packet_pack)(can_message_t *, Packet_Typedef);
    bool (*packet_unpack)(can_message_t *, Packet_Typedef *);
} BMSProtocol_TypeDef;

typedef struct {
    uint8_t (*packet_pack)(can_message_t *, PacketA00_Typedef);
    bool (*packet_unpack)(can_message_t *, PacketA00_Typedef *);
} BMSProtocolA00_TypeDef;

/*******************************************************************************
 * 设置编译器的模拟(0 大端模式：高字节在前， 低字节在后；1 小端模式：低字节在前,
 * 高字节在后)
 ********************************************************************************/
#define BUILD_MODE 0

/*******************************************************************************
 *				                      外部函数的声明
 ********************************************************************************/
extern BMSProtocol_TypeDef dv_BMSProtocol;
extern BMSProtocolA00_TypeDef dv_BMSProtocolA00;
extern void Init_dv_BMSProtocol(void);
#endif
/*******************************************************************************
 *                               End Of File
 ********************************************************************************/
#ifdef __cplusplus
}
#endif
