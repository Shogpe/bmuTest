#include "simulator.h"
#include <QDebug>
#include <QFileDialog>
#include <QApplication>
#include "qelapsedtimer.h"
#include "frmsettings.h"
#include <qmessagebox.h>
#include "DeviceOperateAPI.h"

void Bat_Simulator::LoadFunctionPointers() {
#if USE_SIM_STATIC_LIB
//    InitDeviceDll = InitDeviceDll;
//    InitDeviceDll2 = InitDeviceDll2;
    Init232Com = &InitCom;
    Release232Com = &ReleaseCom;

    //电池箱
    BatBoxConnect = &ConnectToVirtualBatteryBox;
    BatBoxSetVolt = &SetVirtualBatteryVoltage;
    BatBoxSetVoltAndCurr = &SetVirtualBatteryVoltageAndCurrent;
    BatBoxGetVoltAndCurr = &GetVirtualBatteryVoltAndCurrent;
    BatBoxClose = &CloseVirtualBattery;
    BatBoxSetCurrLevel = &SetVirtualBatteryCurrentLevel;


    //电阻箱
    ResBoxConnect = &ConnectProgramResBox;
    ResBoxSetRes  = &SetAllProgramResBoxResistance;
    ResBoxSetOutput = &SetAllProgramResBoxOutputState;
#else
    InitDeviceDll = RESOLVE_FUNC(InitDeviceDll, "InitDeviceDll");
    InitDeviceDll2 = RESOLVE_FUNC(InitDeviceDll2, "InitDeviceDll2");
    Init232Com = RESOLVE_FUNC(Init232Com, "InitCom");
    Release232Com = RESOLVE_FUNC(Release232Com, "ReleaseCom");

    //电池箱
    BatBoxConnect = RESOLVE_FUNC(BatBoxConnect, "ConnectToVirtualBatteryBox");
    BatBoxSetVolt = RESOLVE_FUNC(BatBoxSetVolt, "SetVirtualBatteryVoltage");
    BatBoxSetVoltAndCurr = RESOLVE_FUNC(BatBoxSetVoltAndCurr, "SetVirtualBatteryVoltageAndCurrent");
    BatBoxGetVoltAndCurr = RESOLVE_FUNC(BatBoxGetVoltAndCurr, "GetVirtualBatteryVoltAndCurrent");
    BatBoxClose = RESOLVE_FUNC(BatBoxClose, "CloseVirtualBattery");
    BatBoxSetCurrLevel = RESOLVE_FUNC(BatBoxSetCurrLevel, "SetVirtualBatteryCurrentLevel");


    //电阻箱
    ResBoxConnect = RESOLVE_FUNC(ResBoxConnect, "ConnectProgramResBox");
    ResBoxSetRes  = RESOLVE_FUNC(ResBoxSetRes, "SetAllProgramResBoxResistance");
    ResBoxSetOutput = RESOLVE_FUNC(ResBoxSetOutput, "SetAllProgramResBoxOutputState");
#endif
}

Bat_Simulator::Bat_Simulator() {

    batNum = 0;
    errCode = -1;

    QString runPath = QCoreApplication::applicationDirPath();//获取项目的根路径
    QString dllPath = runPath + "/lib/simulator/DeviceOperate.dll";

    simulator_lib = new QLibrary(dllPath);
    simulator_lib->load();


    if (simulator_lib && simulator_lib->isLoaded()) {
        qDebug() << ("battery simulator functions loading");
        LoadFunctionPointers();
        loadDllOkFlag = true;
    } else {
        loadDllOkFlag = false;
        if (simulator_lib) {
            qDebug() << QString("Bat_Simulator[{0}] Driver initialization failed: {%1}").arg(simulator_lib->errorString());
        } else {
            qDebug() << ("Bat_Simulator[{0}] Driver initialization failed - could not allocate QLibrary");
        }
    }
}

Bat_Simulator::~Bat_Simulator() {
    if(Release232Com != nullptr){
        Release232Com();
    }
    if (simulator_lib) {
        simulator_lib->unload();
        delete simulator_lib;
    }
}

BatSim_Err Bat_Simulator::InitBatSim(){
    if(loadDllOkFlag ==false)return BatSim_Err_VBat_load_Error;
    //int nErrorCode;
    int comFlag = false;
    double delayTimeCache;

    QElapsedTimer  tms;
    tms.start();
    timeCache[0] =tms.elapsed();

#if REGISTRATION_REQUIRED
    //打开license
    for(int i = 0; i < 50; i++){
        szRegisterCode[i] = 0;
    }
    QFile lf(lfPath);
    QByteArray arry;
    if(lf.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        arry = lf.readAll();
        qDebug()<<"电池模拟器许可："<<arry;
    }else{
        return BatSim_Err_License_Not_Found;
    }

    if(!arry.isEmpty()){
        memcpy(szRegisterCode, arry.data(), arry.length());
    }else{
        return BatSim_Err_License_Not_Found;
    }

    //获取注册码
    if(szRegisterCode[0] == 0){
        return BatSim_Err_License_CanNot_Open;
    }

    //注册模拟电池库
    if(!this->InitDeviceDll2(szRegisterCode,nErrorCode)){
        qDebug()<<"注册失败，error："<<nErrorCode;
        return BatSim_Err(nErrorCode);
    }

#endif
    timeCache[1] =(double)tms.elapsed();

    //连接到com
    int cntRetry = 3;
    while(cntRetry > 0){
        cntRetry--;
        for(int nCom = 0; nCom < 99; nCom++){
            if(this->Init232Com(nCom)){
                comFlag = true;
                cntRetry = -1;
                break;
            }
        }
    }
    if(!comFlag){
        return BatSim_Err_Uart_Cannot_Connect;
    }
    timeCache[2] =(double)tms.elapsed();

    //连接到电池
    for(int idx = 1; idx <= batNum; idx++){
        if(!BatBoxConnect(idx)){
            return BatSim_Err_VBat_Cannot_Connect;
        }
    }
    timeCache[3] =(double)tms.elapsed();

    delayTimeCache = (double)tms.elapsed();
    while(tms.elapsed()-delayTimeCache<1000);

    //配置电池初始电压
    for(int idx = 1; idx <= batNum; idx++){

        if(!BatBoxSetVoltAndCurr(idx,voltSet,currSet)){
            return BatSim_Err_VBat_Volt_Set_Error;
        }

//        if(!BatBoxSetVolt(idx,voltSet)){
//            return BatSim_Err_VBat_Volt_Set_Error;
//        }

        delayTimeCache = (double)tms.elapsed();
        while(tms.elapsed()-delayTimeCache<50);

    }

    delayTimeCache = (double)tms.elapsed();
    while(tms.elapsed()-delayTimeCache<2000);
    //回读检测电池电压
    for(int idx = 1; idx <= batNum; idx++){
        float volt,curr;
        if(!BatBoxGetVoltAndCurr(idx,volt,curr)){
            return BatSim_Err_VBat_Volt_Set_Error;
        }
        if(fabs(volt*1000-voltSet)>50){
            faultVolt = volt*1000;
            faultVoltSet = voltSet;
            faultIdx = idx;
            return BatSim_Err_VBat_Volt_Set_Error;
        }
    }

    timeCache[4] =(double)tms.elapsed();

    //连接到电阻
    if(bsResChk){
        if((resId2==0)||(resId1>=resId2)||(!ResBoxConnect(resId1,resId2))){
            resConnectedFlag = false;
            return BatSim_Err_ResBox_Cannot_Connect;
        }else{
            resConnectedFlag = true;
        }
    }


    timeCache[5] =(double)tms.elapsed();

    //配置模拟电阻
    if(bsResChk){
        if(!ResBoxSetRes(resSet)){
            resConnectedFlag = false;
            return BatSim_Err_ResBox_Res_Set_Error;
        }else{
            resConnectedFlag = true;
        }
    }

    timeCache[6] =(double)tms.elapsed();

    //配置模拟电阻输出
    if(bsResChk){
        if(!ResBoxSetOutput(true)){
            resConnectedFlag = false;
            return BatSim_Err_ResBox_OutPut_Error;
        }else{
            resConnectedFlag = true;
        }
    }

    timeCache[7] =(double)tms.elapsed();

    return BatSim_Err_OK;
}


BatSim_Err Bat_Simulator::DeInitBatSim(){
    if(loadDllOkFlag ==false)return BatSim_Err_VBat_load_Error;

    if(Release232Com != nullptr){
        Release232Com();
    }
    return BatSim_Err_OK;
}
