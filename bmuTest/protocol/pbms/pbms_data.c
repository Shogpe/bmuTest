#include "pbms_data.h"
#include <string.h>

SysData_TypeDef SysData;
SysPar_TypeDef  gsSysPar;

uint8_t SoftVer[20] = "P16S101A-9A07-1.10";  //软件版本

int init_default_para() {
    para_t def_para = {
        .u16COV_En   = 1,
        .u16COV_Alm  = 3600,
        .u16COV_Err  = 3700,
        .u16COV_OK   = 3550,
        .u16COV_Dly  = 10,
        .u16POV_En   = 0,
        .u16POV_Alm  = 51000,
        .u16POV_Err  = 54000,
        .u16POV_OK   = 50000,
        .u16POV_Dly  = 20,
        .u16CUV_En   = 1,
        .u16CUV_Alm  = 3300,
        .u16CUV_Err  = 3200,
        .u16CUV_OK   = 3350,
        .u16CUV_Dly  = 30,
        .u16PUV_En   = 0,
        .u16PUV_Alm  = 42000,
        .u16PUV_Err  = 41000,
        .u16PUV_OK   = 43000,
        .u16PUV_Dly  = 40,
        .u16OCC_En   = 0,
        .u16OCC_Alm  = 0,
        .u16OCC_Err  = 0,
        .u16OCC_Dly  = 0,
        .u16OCD_En   = 0,
        .u16OCD_Alm  = 0,
        .u16OCD_Err  = 0,
        .u16OCD_Dly  = 0,
        .u16OCC2_Err = 0,
        .u16OCC2_Dly = 0,
        .u16OCD2_Err = 0,
        .u16OCD2_Dly = 0,
        .u16SCE_Dly  = 0,
        .u16VBalON   = 0,
        .u16VbalDif  = 0,
        .u16VCelSlp  = 0,
        .u16SlpTime  = 0,
        .u16VPckCut  = 0,
        .u16IPckCut  = 0,
        .u16LSocAlm  = 0,
        .u16HTP_En   = 0,
        .u16HTC_Alm  = 2985,
        .u16HTC_Err  = 2985,
        .u16HTC_OK   = 3200,
        .u16HTD_Alm  = 2985,
        .u16HTD_Err  = 2985,
        .u16HTD_OK   = 2985,
        .u16MOT_En   = 0,
        .u16MOT_Alm  = 2985,
        .u16MOT_Err  = 2985,
        .u16MOT_OK   = 2985,
        .u16ETP_En   = 0,
        .u16LET_Alm  = 2985,
        .u16LET_Err  = 2985,
        .u16LET_OK   = 2985,
        .u16HET_Alm  = 2985,
        .u16HET_Err  = 2985,
        .u16HET_OK   = 2985,
        .u16LTP_En   = 0,
        .u16LTC_Alm  = 2985,
        .u16LTC_Err  = 2985,
        .u16LTC_OK   = 2985,
        .u16LTD_Alm  = 2985,
        .u16LTD_Err  = 2985,
        .u16LTD_OK   = 2985,
        .u16VolRef   = 0,
        .u16VPckCE   = 0,
        .u16IpC_CE   = 0,
        .u16IpZ_CE   = 0,
        .u16IpD_CE   = 0,
        .u16CellNM   = 0,
        .u16IStart   = 0,
        .u16ICHGLm   = 0,
        .u16CycNum   = 0,
        .u16DesCap   = 0,
        .u16RemCap   = 0,
        .u16TalCap   = 0,
        .u16Resv     = 0,
        .BMS_SN      = "9A07110070003A",
        .PCK_SN      = "9A07110070003B",
        .u32CRC      = 0,
    };
    memcpy(&gsSysPar.Mem, &def_para, sizeof(def_para));
    //    SysData.PackData[0].SysAI.Mem.uCellNum  = 16;
    //    SysData.PackData[0].SysAI.Mem.uCellV1   = 3383;
    //    SysData.PackData[0].SysAI.Mem.uCellV16  = 3334;
    //    SysData.PackData[0].SysAI.Mem.uTemNum   = 6;
    //    SysData.PackData[0].SysAI.Mem.iCellT1   = 2986;
    //    SysData.PackData[0].SysAI.Mem.uFulCap   = 0x1388;
    //    SysData.PackData[0].SysAI.Mem.uDesCap   = 0x1388;
    //    SysData.PackData[0].SysSta.Mem.uCellNum = 16;
    //    SysData.PackData[0].SysSta.Mem.u8TemNum = 6;
    //    SysData.PackData[0].SysSta.Mem.u8CtrSta = 0xFF;
    return 0;
}

