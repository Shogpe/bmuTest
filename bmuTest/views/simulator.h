#pragma once
#include <QLibrary>
#define RESOLVE_FUNC(func, name) reinterpret_cast<decltype(func)>(simulator_lib->resolve(name))

#define REGISTRATION_REQUIRED 0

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

}BatSim_Err;


class Bat_Simulator{

public:
    Bat_Simulator();
    ~Bat_Simulator();

    BatSim_Err InitBatSim();
    BatSim_Err DeInitBatSim();

    int errCode;
    int comNum;
    int batNum;
    QString lfPath;
    char szRegisterCode[50];

    int voltSet;//mV
    int currSet;//mA
    int resId1;
    int resId2;
    int resSet;//Ω

    bool resConnectedFlag;//如果连接成功就用模拟电阻

    void LoadFunctionPointers();

    //测试计时
    long long timeCache[10];

private:
    QLibrary *simulator_lib;


public:  // library functions
    bool (*InitDeviceDll)(int &nErrorCode) = nullptr;
    bool (*InitDeviceDll2)(char *szRegisterCode, int &nErrorCode) = nullptr;
    bool (*InitCom)(int nCom);
    void (*ReleaseCom)();

    bool (*BatBoxConnect)(int nBoxID);
    bool (*BatBoxSetVolt)(int nBoxID, int nVolt);
    bool (*BatBoxSetVoltAndCurr)(int nBoxID, int nVolt, int nCurrent);
    bool (*BatBoxGetVoltAndCurr)(int nBoxID, float &fVolt, float &fCurrent);
    bool (*BatBoxClose)(int nBoxID);
    bool (*BatBoxSetCurrLevel)(int nBoxID, int nLevel);

    bool (*ResBoxConnect)(int nMinResBoxId, int nMaxResBoxId);
    bool (*ResBoxSetRes)(int nResValue);
    bool (*ResBoxSetOutput)(bool bOutputState);



};










