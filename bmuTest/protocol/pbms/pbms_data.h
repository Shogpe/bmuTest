/*
 * @Descripttion:
 * @version:
 * @Author: Ganing
 * @Date: 2020-05-28 14:11:19
 * @LastEditors: Ganing
 * @LastEditTime: 2020-06-28 18:23:16
 */
#ifndef __PBMS_DATA_H_
#define __PBMS_DATA_H_
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/* 系统配置参数---------------------------------------------------------------*/
#define SYS_MaxPackNum     15U  //系统最大支持Pack数
#define SYS_MaxCellNum     16U  //系统最大支持Cell数
#define SYS_MaxCellTempNum 11U  //系统最大支持Cell温度数
#define SYS_AI_NUM         31U  //系统AI数据个数(16bit)
#define SYS_STA_NUM        36U  //系统状态数据个数(8bit)

#define SYS_AI_YdnNum 61U   //模拟量YDN发送字节数(INFOFLAG+Pack数+AI)
#define SYS_USER_NUM  0x03  //用户自定义个数
#define SYS_PAR_NUM   98U   //系统参数个数(16bits)
#define SYS_SNI_NUM   30U   //产品信息字符个数( char )
/* Public typedef ------------------------------------------------------------*/
/* 系统模拟量-----------------------------------------------------------------*/
typedef struct _ai_data_t {
    //单体个数
    uint16_t uCellNum;
    //单体电池电压
    uint16_t uCellV[SYS_MaxCellNum];
    //温度个数
    uint16_t uTemNum;
    //单体电池温度
    int16_t iCellT[SYS_MaxCellTempNum - 2];
    // MOS和环境温度
    int16_t iMosTem2;  // Mos2温度--去掉了
    int16_t iMosTem1;  // Mos1温度
    int16_t iEvmTem;   //环境温度
    //电流和电压
    int16_t iPackIc;   // Pack电流
    uint16_t uPackVc;  // Pack电压
    //容量和其它
    uint16_t uRemCap;  //剩余容量
    uint16_t uUseRev;  //用户自定义个数(0x03)
    uint16_t uFulCap;  //满充容量
    uint16_t uCycNum;
    uint16_t uDesCap;  //设计容量
} ai_data_t;

typedef union {
    uint16_t Arr[sizeof(ai_data_t)];
    ai_data_t Mem;
} SysAI_TypeDef;

/* 系统状态量-----------------------------------------------------------------*/
typedef struct _warn_state_t {
    //单体个数
    uint8_t uCellNum;
    //单体电池电压告警
    uint8_t u8VAlm[SYS_MaxCellNum];
    //温度个数
    uint8_t u8TemNum;
    //单体电池温度告警
    uint8_t u8TCAlm[SYS_MaxCellTempNum - 2];
    // MOS和环境温度
    uint8_t u8TMAlm2;  // Mos1温度
    uint8_t u8TMAlm1;  // Mos2温度
    uint8_t u8TEAlm;   // 环境温度
    //电流和电压
    uint8_t u8IcAlm;  // Pack充电电流
    uint8_t u8VpAlm;  // Pack电压告警
    uint8_t u8IdAlm;  // Pack放电电流
    //保护状态
    uint8_t u8PrErr1;
    uint8_t u8PrErr2;
    //指示状态
    uint8_t u8IndSta;
#define DISP_CUR_LIMIT  0x0  //限流指示
#define DISP_CHG_FET    0x1  //充电指示
#define DISP_DISCHG_FET 0x2  //放电指示
#define DISP_USE_PACK   0x3  // PACK供电指示
#define DISP_CHG_REV    0x4  //反接指示
#define DISP_ACIN       0x5  // ACin指示
#define DISP_RES        0x6  //保留指示?充满
#define DISP_HEAT       0x7  //加热膜指示
    //控制状态
    uint8_t u8CtrSta;
#define CTRL_BEEP      0x0  //蜂鸣器告警，1使能
#define CTRL_CUR_LOW   0x3  //限流档位,1低档
#define CTRL_CUR_LIMIT 0x4  //限流开关
#define CTRL_LED       0x5  // LED告警开关

    //故障状态
    uint8_t u8SysErr;
    //均衡状态
    uint8_t u8BaSta1;
    uint8_t u8BaSta2;
    //告警状态
    uint8_t u8SyAlm1;
    uint8_t u8SyAlm2;
} warn_state_t;
typedef union {
    uint8_t Arr[sizeof(warn_state_t)];
    warn_state_t Mem;
} SysSta_TypeDef;

typedef struct _pack_data_t {
    SysAI_TypeDef SysAI;           // 系统模拟量
    SysSta_TypeDef SysSta;         // 系统状态
    uint8_t BMS_SN[SYS_SNI_NUM];   // BMS S/N号
    uint8_t PCK_SN[SYS_SNI_NUM];   // PACK S/N号
    uint8_t VerInfo[SYS_SNI_NUM];  // BMS版本号
} pack_data_t;

typedef struct {
    uint8_t SW_AddrVAL;  //拨码值:本机地址
    uint8_t SysPackNum;  //系统Pack数
    uint16_t SlvOnLine;  //从Pack在线状态,0:离线,1:在线

    //系统模拟量和系统状态
    pack_data_t PackData[SYS_MaxPackNum];  // 0:本地数据,1-14:从Pack数据
} SysData_TypeDef;

/* 系统配置参数数据结构-------------------------------------------------------*/
typedef struct _para_t {
    //单体过充配置参数-Index=0
    uint16_t u16COV_En;   // 1-单体过充保护使能,0:关闭,1:使能
    uint16_t u16COV_Alm;  //单体过充告警值,2.5V-4.5V,单位mV
    uint16_t u16COV_Err;  //单体过充保护值,2.5V-4.5V,单位mV
    uint16_t u16COV_OK;   //单体过充保护复归值,2.5V-4.5V,单位mV
    uint16_t u16COV_Dly;  //单体过充保护延时,单位×100mS,1000-20000
    // Pack过充配置参数-Index=1
    uint16_t u16POV_En;   // 6-Pack过充保护使能,0:关闭,1:使能
    uint16_t u16POV_Alm;  // Pack过充告警值,20V-65V,单位mV
    uint16_t u16POV_Err;  // Pack过充保护值,20V-65V,单位mV
    uint16_t u16POV_OK;   // Pack过充保护复归值,20V-65V,单位mV
    uint16_t u16POV_Dly;  // Pack过充保护延时,单位×100mS,1000-20000
    //单体过放配置参数-Index=2
    uint16_t u16CUV_En;   // 11-单体过放保护使能,0:关闭,1:使能
    uint16_t u16CUV_Alm;  //单体过放告警值,2.0V-3.5V,单位mV
    uint16_t u16CUV_Err;  //单体过放保护值,2.0V-3.5V,单位mV
    uint16_t u16CUV_OK;   //单体过放保护复归值,2.0V-3.5V,单位mV
    uint16_t u16CUV_Dly;  //单体过放保护延时,单位×100mS,1000-20000
    // Pack过放配置参数-Index=3
    uint16_t u16PUV_En;   // 16-Pack过放保护使能,0:关闭,1:使能
    uint16_t u16PUV_Alm;  // Pack过放告警值,15V-50V,单位mV
    uint16_t u16PUV_Err;  // Pack过放保护值,15V-50V,单位mV
    uint16_t u16PUV_OK;   // Pack过放保护复归值,15V-50V,单位mV
    uint16_t u16PUV_Dly;  // Pack过放保护延时,单位×100mS,1000-20000
    //充电过流参数-Index=4
    uint16_t u16OCC_En;   // 21-充电过流保护使能,0:关闭,1:使能
    uint16_t u16OCC_Alm;  //充电过流告警值,单位A,1A-150A
    uint16_t u16OCC_Err;  //充电过流保护值,单位A,1A-150A
    uint16_t u16OCC_Dly;  //充电过流保护延时,单位×100mS,500-25000
    //放电过流参数-Index=5
    uint16_t u16OCD_En;   // 25-放电过流保护使能,0:关闭,1:使能
    int16_t u16OCD_Alm;   //放电过流告警值,单位A,-1A ~ -150A
    int16_t u16OCD_Err;   //放电过流保护值,单位A,-1A ~ -150A
    uint16_t u16OCD_Dly;  //放电过流保护延时,单位×100mS,500-25000
    //充电过流保护值2-Index=6
    uint16_t u16OCC2_Err;  // 29-充电过流保护值2,单位A,5A-150A  ?
    uint16_t u16OCC2_Dly;  //充电过流保护2延时,单位×100mS,100-2000  ?
    //放电过流保护值2
    int16_t u16OCD2_Err;  // 31-放电过流保护值2,单位A,5A-150A  ?
    int16_t u16OCD2_Dly;  //放电过流保护2延时,单位×100mS,100-2000  ?
    //短路延迟，单独写入-Index=7
    uint16_t u16SCE_Dly;  //短路保护延时  ?
    //均衡参数-Index=8
    uint16_t u16VBalON;   // 34-均衡开启电压,单位mV,3.3V-4.5V
    uint16_t u16VbalDif;  //均衡开启压差,单位mV,20mV-500mV
    //休眠参数-Index=9
    uint16_t u16VCelSlp;  // 36-单体休眠电压,单位mV,2.0V-4.0V
    uint16_t u16SlpTime;  //单体休眠延时,单位min,1min-120min
    //电池包参数-Index=10
    uint16_t u16VPckCut;  // 38-电池包截止电压,单位mV，20V-65V
    uint16_t u16IPckCut;  //电池包截止电流,单位mA，500mA-5000mA
    uint16_t u16LSocAlm;  //低电量告警值,1%,0%-100%
    //充放电高温保护值-Index=11
    int16_t u16HTP_En;    // 41-充放电高温保护使能,0:关闭,1:使能
    uint16_t u16HTC_Alm;  //充电高温告警,0.1℃,20℃-100℃
    uint16_t u16HTC_Err;  //充电高温保护,0.1℃,20℃-100℃
    uint16_t u16HTC_OK;   //充电高温复归,0.1℃,20℃-100℃
    uint16_t u16HTD_Alm;  // 45-放电高温告警,0.1℃,20℃-100℃
    uint16_t u16HTD_Err;  //放电高温保护,0.1℃,20℃-100℃
    uint16_t u16HTD_OK;   //放电高温复归,0.1℃,20℃-100℃
    // MOS温度告警和保护-Index=12
    int16_t u16MOT_En;    // 48-MOS温度保护使能,0:关闭,1:使能
    uint16_t u16MOT_Alm;  //充电高温告警,0.1℃,30℃-120℃
    uint16_t u16MOT_Err;  //充电高温保护,0.1℃,30℃-120℃
    uint16_t u16MOT_OK;   //充电高温复归,0.1℃,30℃-120℃
    //环境温度告警和保护-Index=13
    int16_t u16ETP_En;   // 52-环境温度保护使能,0:关闭,1:使能
    int16_t u16LET_Alm;  //环境低温告警,0.1℃,-35℃-30℃
    int16_t u16LET_Err;  //环境低温保护,0.1℃,-35℃-30℃
    int16_t u16LET_OK;   // 55-环境低温复归,0.1℃,-35℃-30℃
    int16_t u16HET_Alm;  //环境高温告警,0.1℃,20℃-100℃
    int16_t u16HET_Err;  //环境高温保护,0.1℃,20℃-100℃
    int16_t u16HET_OK;   //环境高温复归,0.1℃,20℃-100℃
    //充放电低温保护-Index=14
    int16_t u16LTP_En;   // 59-充放电低温保护使能,0:关闭,1:使能
    int16_t u16LTC_Alm;  //充电低温告警,0.1℃,-35℃-30℃
    int16_t u16LTC_Err;  //充电低温保护,0.1℃,-35℃-30℃
    int16_t u16LTC_OK;   //充电低温复归,0.1℃,-35℃-30℃
    int16_t u16LTD_Alm;  //放电低温告警,0.1℃,-35℃-30℃
    int16_t u16LTD_Err;  //放电低温保护,0.1℃,-35℃-30℃
    int16_t u16LTD_OK;   // 65-放电低温复归,0.1℃,-35℃-30℃
    //电压校准参数-Index=15
    uint16_t u16VolRef;  // 66-电压基准,mV,2000mV-5000mV
    uint16_t u16VPckCE;  //总电压校准,mV,20000mV-65000mV
    //电流校准参数-Index=16
    uint16_t u16IpC_CE;  // 68-充电电流校准参数,mA,1000mA-60000mA
    uint16_t u16IpZ_CE;  //零点电流校准参数,mA,30000mA-60000mA
    uint16_t u16IpD_CE;  //放电电流校准参数,mA,1000mA-60000mA
    //配置参数-Index=17
    uint16_t u16CellNM;  // 71-电池串数,5-16
    uint16_t u16IStart;  //启动电流,A,5A-100A
    uint16_t u16ICHGLm;  //间歇式充电门限,75-96
    uint16_t u16CycNum;  // 74-循环次数
    //容量信息-Index=18
    uint16_t u16DesCap;  // 75-设计容量,10mAH
    uint16_t u16RemCap;  // 76-剩余容量,10mAH
    uint16_t u16TalCap;  // 77-总容量,10mAH
    uint16_t u16Resv;    // 78-保留
    //产品和生产信息79-88,89-98-Index=19
    uint8_t BMS_SN[SYS_SNI_NUM];   // BMS S/N号
    uint8_t PCK_SN[SYS_SNI_NUM];   // PACK S/N号
    uint8_t VerInfo[SYS_SNI_NUM];  // BMS版本号
    uint8_t Date[6];               // BMS时间
    //
    uint16_t u16PckNM;  //电池包数,0-8
    uint32_t u32CRC;    //参数存储校验码
} para_t;
typedef union {
    uint16_t Arr[sizeof(para_t) / 2];
    para_t Mem;
} SysPar_TypeDef;

extern SysData_TypeDef SysData;
extern SysPar_TypeDef gsSysPar;
extern uint8_t SoftVer[20];
// 温度
#define GET_TEMP(x) ((x - 2730) / 10.0)
#define SET_TEMP(x) (x * 10.0 + 2730)
int init_default_para();
#if _WIN32
//#include "struct2json/inc/s2j.h"
// extern void*  json_to_para(cJSON* json_obj);
// extern cJSON* para_to_json(void* struct_obj);
// extern void*  json_to_data(cJSON* json_obj);
// extern cJSON* data_to_json(void* struct_obj);
#endif
#ifdef __cplusplus
}
#endif
#endif  // __PBMS_DATA_H_
