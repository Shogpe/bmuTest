#pragma once
#include <QLibrary>

#define RESOLVE_FUNC(func, name) reinterpret_cast<decltype(func)>(simulator_lib->resolve(name))

#define USE_SIM_STATIC_LIB 0

typedef enum{
    BatSim_Err_OK = 0x00,
    BatSim_Err_License_Not_Found = 0x01,
    BatSim_Err_License_CanNot_Open = 0x02,
    BatSim_Err_License_Not_Correct = 0x03,
    BatSim_Err_Uart_Cannot_Connect = 0x11,
    BatSim_Err_VBat_Cannot_Connect = 0x21,
    BatSim_Err_VBat_Volt_Set_Error = 0x31,
    BatSim_Err_ResBox_Cannot_Connect = 0x41,
    BatSim_Err_ResBox_Res_Set_Error = 0x42,
    BatSim_Err_ResBox_OutPut_Error = 0x43,
    BatSim_Err_VBat_Closs_Error    = 0xf0,
    BatSim_Err_VBat_load_Error     = 0xf1
}BatSim_Err;


class Bat_Simulator: public QObject{
public:
    Bat_Simulator();
    ~Bat_Simulator();

    BatSim_Err InitBatSim();
    BatSim_Err DeInitBatSim();

    bool batBoxRunStat = false;
    bool loadDllOkFlag = false;
    int errCode;
    int comNum;
    int batNum;
    QString lfPath;
    char szRegisterCode[50];

    int faultIdx;//失败回读的第一个电池箱
    int faultVolt;//失败回读的第一个错误电压
    int faultVoltSet;

    int voltSet;//mV
    int currSet;//mA
    int resId1;
    int resId2;
    int resSet;//Ω
    bool bsResChk;

    bool resConnectedFlag;//如果连接成功就用模拟电阻

    void LoadFunctionPointers();

    //测试计时
    long long timeCache[10];

private:
    QLibrary *simulator_lib;


public:  // library functions
#if USE_SIM_STATIC_LIB
    int (*InitDeviceDll)(int &nErrorCode) = nullptr;
    int (*InitDeviceDll2)(char *szRegisterCode, int &nErrorCode) = nullptr;
    int (*Init232Com)(int nCom);
    void (*Release232Com)();

    int (*BatBoxConnect)(int nBoxID);
    int (*BatBoxSetVolt)(int nBoxID, int nVolt);
    int (*BatBoxSetVoltAndCurr)(int nBoxID, int nVolt, int nCurrent);
    int (*BatBoxGetVoltAndCurr)(int nBoxID, float &fVolt, float &fCurrent);
    int (*BatBoxOpen)(int nBoxID);
    int (*BatBoxClose)(int nBoxID);
    int (*BatBoxSetCurrLevel)(int nBoxID, int nLevel);

    int (*ResBoxConnect)(int nMinResBoxId, int nMaxResBoxId);
    int (*ResBoxSetRes)(int nResValue);
    int (*ResBoxSetOutput)(int bOutputState);
#else
    bool (*InitDeviceDll)(int &nErrorCode) = nullptr;
    bool (*InitDeviceDll2)(char *szRegisterCode, int &nErrorCode) = nullptr;
    bool (*Init232Com)(int nCom)= nullptr;
    void (*Release232Com)()= nullptr;

    bool (*BatBoxConnect)(int nBoxID)= nullptr;
    bool (*BatBoxSetVolt)(int nBoxID, int nVolt)= nullptr;
    bool (*BatBoxSetVoltAndCurr)(int nBoxID, int nVolt, int nCurrent)= nullptr;
    bool (*BatBoxGetVoltAndCurr)(int nBoxID, float &fVolt, float &fCurrent)= nullptr;
    bool (*BatBoxOpen)(int nBoxID)= nullptr;
    bool (*BatBoxClose)(int nBoxID) = nullptr;
    bool (*BatBoxSetCurrLevel)(int nBoxID, int nLevel)= nullptr;

    bool (*ResBoxConnect)(int nMinResBoxId, int nMaxResBoxId)= nullptr;
    bool (*ResBoxSetRes)(int nResValue)= nullptr;
    bool (*ResBoxSetOutput)(bool bOutputState)= nullptr;
#endif

};










