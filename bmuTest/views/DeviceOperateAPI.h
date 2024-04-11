#ifndef DEVICE_OPERATE_API_H_
#define DEVICE_OPERATE_API_H_

#ifndef BOOL
#define BOOL int
#endif

#ifndef BYTE
#define BYTE unsigned char
#endif

#define DEVICE_OPERATE_API _declspec(dllexport)
/************************************************************************/
/*	初始化串口

	在操作调用其它操作设备函数前，请先初始化串口
	在调用结束，不需要操作设备时，请释放串口

	nCom: 串口号、

	返回值：TRUE：初始化成功
			FALSE：初始化失败
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL InitCom(int nCom);

/************************************************************************/
/*	释放串口 
*/
/************************************************************************/
DEVICE_OPERATE_API void ReleaseCom();

/************************************************************************/
/*	连接虚拟电池
	nBoxID: 虚拟电池箱号

	返回值：
	TRUE：联机成功
	FALSE：联机失败 
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL ConnectToVirtualBatteryBox(int nBoxID);

/************************************************************************/
/* 设置虚拟电池电压
   nBoxID: 虚拟电池箱号
   nVolt: 虚拟电池输出电压   单位：mV
   返回值：
   TRUE：设置成功
   FALSE：设置失败
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL SetVirtualBatteryVoltage(int nBoxID, int nVolt);

/************************************************************************/
/* 设置虚拟电池电压电流 恒流恒压命令
   nBoxID: 虚拟电池箱号
   nVolt: 虚拟电池输出电压   单位：mV
   nCurrent: 虚拟电池输出电压   单位：mA

   返回值：
   TRUE：设置成功
   FALSE：设置失败
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL SetVirtualBatteryVoltageAndCurrent(int nBoxID, int nVolt, int nCurrent);

/************************************************************************/
/*虚拟电池广播上电指令

	nMinBoxID: 虚拟电池最小箱号
	nMaxBoxId：虚拟电池最大箱号
	nVolt: 虚拟电池输出电压   单位：mV

	返回值：
	TRUE：设置成功
	FALSE：设置失败

	备注：最小和最大箱号的虚拟电池需已联机成功的
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL SetVirtualBatteryVoltageByBroadcast(int nMinBoxID, int nMaxBoxId, int nVolt);

/************************************************************************/
/*	设置虚拟电池电流档位
	nBoxID: 虚拟电池箱号
	nLevel: 虚拟电池档位：0：uA档  1：mA档

	返回值：
	TRUE：设置成功
	FALSE：设置失败
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL SetVirtualBatteryCurrentLevel(int nBoxID, int nLevel);

/************************************************************************/
/* 获取虚拟电池当前电压和电流值
   nBoxID: 虚拟电池箱号

   fVolt: 虚拟电池当前电压值   单位：V
   fCurrent：虚拟电池当前电流值 单位：mA
   
   返回值：
	TRUE：设置成功
    FALSE：设置失败
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL GetVirtualBatteryVoltAndCurrent(int nBoxID, float &fVolt, float &fCurrent);

/************************************************************************/
/* 关闭指定箱号的虚拟电池	   
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL CloseVirtualBattery(int nBoxID);

/************************************************************************/
/* 关闭指定范围箱号的虚拟电池

	nMinBoxId: 最小箱号ID
	nMaxBoxId：最大箱号ID

	返回值：
	TRUE：设置成功
	FALSE：设置失败
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL CloseVirtualBatteryBroadcast(int nMinBoxId, int nMaxBoxId);

/************************************************************************/
/* 连接高压虚拟电池
	
   nBoxId： 电池箱号 一般为95或97号

   返回值：
   TRUE：设置成功
   FALSE：设置失败
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL ConnectToVbsSource(int nBoxId);

/************************************************************************/
/* 高压虚拟电池输出电流
   
   bCharge: TRUE: 充电  FALSE：放电
   fOutputVolt: 最大输出电压 单位：V
   nOutputCurrent：最大输出电流  单位：mA

   返回值：
   TRUE：设置成功
   FALSE：设置失败
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL SetVbsSourceOutput(BOOL bCharge, float fOutputVolt, int nOutputCurrent);

/************************************************************************/
/* 获取高压虚拟电池电源输出电流值 

	fOutputVolt: 供电电源输出电压值   单位：V
	fOutputCurrent：供电电源最大输出电流  单位：mA

	返回值：
	TRUE：成功
	FALSE：失败
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL GetVbsSourceOutput(float &fOutputVolt, float &fOutputCurrent);


/************************************************************************/
/*	关闭高压虚拟电池电源 
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL CloseVbsSource();

//////////////////////////////////////98号 CDS电流源//////////////////////////////////
/************************************************************************/
/* 连接98号CDS 

	返回值：
	TRUE：成功
	FALSE：失败
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL ConnectToCurrentSource();

/************************************************************************/
/* 供电电源输出电压电流
   
   bCharge: TRUE：充电  FLASE:放电
   fOutputCurrent：输出电流  单位：A

   返回值：
   TRUE：设置成功
   FALSE：设置失败
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL SetCurrentSourceOutput(BOOL bCharge, float fOutputCurrent);

/************************************************************************/
/* 获取供电电源输出电压电流值 

	fOutputVolt: 输出电压值   单位：V
	fOutputCurrent：输出电流  单位：mA  充电为正数，放电为负数

	返回值：
	TRUE：成功
	FALSE：失败
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL GetCurrentSourceOutput(float &fOutputVolt, float &fOutputCurrent);


/************************************************************************/
/*	关闭电流源 

	返回值：
	TRUE：成功
	FALSE：失败
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL CloseCurrentSource();

///////////////////////////////延时模块////////////////////////////////////
/************************************************************************/
/*  过充/过放延时开始计时命令 

	nDelayModuleId: 延时模块号

	返回值：
	TRUE：成功
	FALSE：失败 
	
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL DelayModuleOvpUvpBegin(int nDelayModuleId);

/************************************************************************/
/*  过流延时开始计时命令 

	nDelayModuleId: 延时模块号

	返回值：
	TRUE：成功
	FALSE：失败  

*/
/************************************************************************/
DEVICE_OPERATE_API BOOL DelayModuleOcpBegin(int nDelayModuleId);

/************************************************************************/
/*  读取延时模块测量数据

	nDelayModuleId: 延时模块号
	nDelayTime: 延时数据 单位：ms

	nErrorCode:错误码
	-1:串口未初始化
	0x01：延时模块未返回数据
	0x02：延时模块判断(OVP,UVP或OCP)未保护
	0x03：延时模块返回值错鋘

	返回值：
	TRUE：成功
	FALSE：失败 

*/
/************************************************************************/
DEVICE_OPERATE_API BOOL GetDelayModuleData(int nDelayModuleId, int &nDelayTime, int &nErrorCode);


///////////////////////////////温度模拟单元-程控电阻///////////////////////////////////////
/************************************************************************/
/*	联机所有程控电阻箱 
	联机成功后，自动将电阻箱输出状态切换为输出状态

    注：连接程控电阻前需先初始化对应的串口号

	nMinResBoxId: 最小程控电阻箱号  例如：121
	nMaxResBoxId：最大程控电阻箱号  例如：128

	最多支持联机16个程控电阻

	返回值：TRUE：联机成功
			FALSE：联机失败
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL ConnectProgramResBox(int nMinResBoxId, int nMaxResBoxId);

/************************************************************************/
/*	设置联机成功的所有程控电阻箱输出电阻值

	nResValue: 程控电阻箱输出阻值 单位：Ω

	返回值：TRUE：设置成功
	        FALSE：设置失败
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL SetAllProgramResBoxResistance(int nResValue);

/************************************************************************/
/*	设置联机成功的所有程控电阻箱输出输出状态

	bOutputState: 程控电阻箱输出状态， 
	              TRUE: 电阻箱输出阻值
				  FALSE: 电阻箱输出断开

	返回值：TRUE：设置成功
	        FALSE：设置失败
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL SetAllProgramResBoxOutputState(BOOL bOutputState);

/************************************************************************/
/*	设置单个程控电阻箱输出电阻值
    注：连接程控电阻前需先初始化对应的串口号

	nResValue: 程控电阻箱输出阻值 单位：Ω

	返回值：TRUE：设置成功
	        FALSE：设置失败
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL SetOneProgramResBoxResistance(int nResBoxId, int nResValue);

/************************************************************************/
/*	设置单个程控电阻箱输出输出状态
    注：连接程控电阻前需先初始化对应的串口号

	bOutputState: 程控电阻箱输出状态， 
	              TRUE: 电阻箱输出阻值
				  FALSE: 电阻箱输出断开

	返回值：TRUE：设置成功
	        FALSE：设置失败
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL SetOneProgramResBoxOutputState(int nResBoxId, BOOL bOutputState);


/////////////////////////////////信号检测单元(MTV)////////////////////////////////////////////
/************************************************************************/
/*连接信号检测单元

	nBoxId：信号检测单元箱号 一般为96号

	返回值：
	TRUE：成功
	FALSE：失败	
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL ConnectToSignMtvBox(int nBoxId);

/************************************************************************/
/*  控制MTV 输出高低电平信号

	nBoxId：信号检测单元箱号
	bytOutState：继电器状态

	bit0 ~ bit7：表示8路输出通道  
	bit0 = 0：表示1号通道输出低电平信号 bit0 = 1：表示1号通道输出高电平信号
	...
	bit7 = 0：表示8号通道输出低电平信号 bit0 = 1：表示8号通道输出高电平信号
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL SetSignMtvBoxOutIOState(int nBoxId, BYTE bytOutState);

/************************************************************************/
/*  读取MTV 输出IO信号

	nBoxId：信号检测单元箱号
	nInValueArr：输入信号数组, 读取的值为 1或者 0  
	nOutValueArr：输出信号数组, 读取的值为 1或者 0  
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL ReadSignMtvBoxOutIOState(int nBoxId, int nInValueArr[8], int nOutValueArr[8]);

/************************************************************************/
/*  读取MTV测量 16路电压信号

	nBoxId：信号检测单元箱号
	fVoltArr： MTV测量的16路电压信号数组  数据个数不能小于16个
	
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL ReadSignMtvBoxVolt(int nBoxId, float fVoltArr[16]);


////////////////////////////////////36V2A IO口驱动单元///////////////////////////////////////////////
/************************************************************************/
/*  连接IO驱动单元设备 (36V/2A虚拟电池)

	nBoxID: 取值范围 一般为：111-114

	返回值：
	TRUE：成功
	FALSE：失败
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL ConnectToCurrentIOModule(int nBoxId);

/************************************************************************/
/* 设置IO单元输出电压电流 (充电)

   nBoxID: 取值范围  一般为：111-114
   fOutputVolt: 输出电压 V
   fOutputCurrent: 输出电流 A

   返回值：
   TRUE：成功
   FALSE：失败
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL SetCurrentIOModuleOutput(int nBoxId, float fOutputVolt, float fOutputCurrent);

/************************************************************************/
/* 设置IO单元输出电流 (恒流放电)

   nBoxID: 取值范围 一般为：111-114
   fOutputCurrent: 输出电流 A

   返回值：
   TRUE：成功
   FALSE：失败
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL SetCurrentIOModuleDischargeOutput(int nBoxId, float fOutputCurrent);


/************************************************************************/
/*  获取IO单元电压电流值 

	nBoxID: 取值范围 一般为：111-114
	fOutputVolt: 电压 V
	fOutputCurrent: 电流 A

	返回值：
	TRUE：成功
	FALSE：失败
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL GetCurrentIOModuleValue(int nBoxId, float &fOutputVolt, float &fOutputCurrent);

/************************************************************************/
/*  关闭IO单元
	nBoxID: 取值范围 一般为：111-114

	返回值：
	TRUE：成功
	FALSE：失败
*/
/************************************************************************/
DEVICE_OPERATE_API BOOL CloseCurrentIOModule(int nBoxId);


#endif
