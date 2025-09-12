#ifndef TEST_WORKER_H
#define TEST_WORKER_H

#include <QDebug>
#include <QElapsedTimer>
#include <QMutex>
#include <QThread>
#include <QTimer>
#include "drivers/ECan/ECanClass.h"
#include "frmsettings.h"
#include "simulator.h"
#include "ctrlpowersource.h"

#define AFE_OP_SLEEP_TIME   (5U)
#define READ_ALL_DATA_RETRY_TIMES   (3U)
#define WAIT_BAL_STOP_AND_START_MS  (100U)
#define RESTART_BAL_AFTER_ERROR_CNT (15U)
#define BAL_CMD_RESEND  1

typedef union{
    struct{
        unsigned idxA :4;
        unsigned idxB :4;
        unsigned idxC :4;
        unsigned idxD :4;
    }bits;
    uint16_t word;
    uint8_t bytes[2];
}bmu52BalIdx_T;
typedef union{
    struct{
        unsigned drcA :2;
        unsigned drcB :2;
        unsigned drcC :2;
        unsigned drcD :2;
    }bits;
    uint8_t bytes;
}bmu52Baldrc_T;

typedef struct {
    double Udc;
    double Ucell[64];
    double Tcell[64];
    double Tpole[4];
    bool TpoleExFlag;
    uint64_t Ubreak;
    double Trise;
    uint16_t TriseID;
    uint16_t Echg[18];
    uint16_t Edischg[18];
    uint8_t BalanceMode;
    int8_t BalanceIset;
    uint8_t BalanceNchg;  // 充电均衡通道数
    uint8_t BalanceNdischg;
    uint16_t BalanceStatus;
    double BalIchA00[16];     //均衡电流
    double BalI52[4];     //均衡电流
    double BalanceIa;     //均衡电流
    double Balance24;     //均衡24V电压
    uint16_t BalanceErr;  //均衡故障

    uint8_t u8Fan1Stat;
    uint8_t u8Fan1Pwm;
    uint8_t u8Fan1Frq;

    uint8_t u8Fan2Stat;
    uint8_t u8Fan2Pwm;
    uint8_t u8Fan2Frq;

    uint16_t HardVer;
    uint32_t SoftVer;

    uint16_t Err;
    uint16_t Ubreak2;
    uint16_t Status;

    uint16_t SN[4];

    uint16_t NcellU;
    uint16_t NcellT;

    uint16_t boma;
    uint16_t addr;

    double spSrcPow_mA;
    double spBatPow_mA;

    double voltCali[64];
} BMU_DATA_T;
//系统支持的最大BMU模拟量个数(用于存储长度定义)
#define SYS_MAX_BmuNum       60  //最大支持60个
#define SYS_MAX_CANxBmuNum   30  //每个CAN最大支持数(CAN2起始序号)
#define SYS_MAX_BMU_CellNum  64  //最大单体个数
#define SYS_MAX_BMU_PackTNum 64   //最大模组温度个数
#define SYS_MAX_BMU_PoleTNum 4   //最大极柱温度个数
#define SYS_MAX_BMU_TempNum  (SYS_MAX_BMU_PackTNum + SYS_MAX_BMU_PoleTNum)

#define MODE_MANU 0x88
#define MODE_FORC 0x55
#define MODE_AUTO 0xAA
#define MODE_STOP 0x00

#define DIR_DSG   0x01
#define DIR_CHG   0x02


#define BMU_TYPE(type) (cfg.test.bmuHwVer.startsWith(type))//区分版本宏

#define MSG_ERR  1
#define MSG_OK   0


class TestWorker : public QObject {
    Q_OBJECT
   public:
    explicit TestWorker(QObject *parent = nullptr);
    ~TestWorker();
    enum WORK_STATE {
        T_IDLE = 0,
        T_INIT,         // 初始化检测
        T_FLASH,        // 烧写
        T_COM_CHK,      // 通信检测
        T_AI_CHK,       // 模拟量数据读取检测
        T_BALANCE_CHK,  // 均衡检测
        T_BOMA_CHK,     // 指拨检测
        T_IO_CHK,       // IO检测
        T_EXIT,         // 退出检测
        T_FLASHONLY,    // 仅烧写
    };
    struct board_addr {
        uint16_t boma;
        uint16_t addr;
    };

   public:
    //中间数据
    uint8_t current_addr;
    uint8_t init_boma;
    QString current_ver;
    uint8_t current_vol_num;   // 当前电压数量
    uint8_t current_temp_num;  // 当前温度数量

    bool batSimRequire;
    QElapsedTimer timecost;
    //
    QByteArray sn_code;  //序列号编码
    QString sn;          //序列号
    QByteArray cpuids;
    QByteArray cpuids2;
    frmSettings::Setting cfg;
    // 指拨相关
    uint16_t current_boma;
    bool is_boma_ok;
    // IO相关
    uint8_t init_status;
    uint16_t current_status;

    BMU_DATA_T test_data;   //测试板数据
    BMU_DATA_T bmu1_data;   //标准板1数据
    BMU_DATA_T bmu2_data;   //标准板2数据 或 模拟电池数据

    double staticPowSrcmA;   //直流源静态电流
    double staticPowBatmA;   //电池静态电流

    QStringList table;

    CtrlPowerSource* pld;

    QList<QByteArray> balCmdList;
    Bat_Simulator *batSim = nullptr;

    //------------------------------公用其他预处理---------------------------------
    static void removeLowestAbsValue(QList<double> &list);
    static double getAbsHigherHalfAvg(QList<double> list);

   private:
    QMutex m_mutex;
    ECanClass *m_can=nullptr;
    int state;   // 状态机
    int isStop;  // 退出测试状态
    int is_error;

    bool isSrcSpTest = false;
    //============================================方法============================================
   public:
    //------------------------------条码相关------------------------------
    QByteArray sn_check(QString sn);
    void setSN(QString serial_no) { this->sn = serial_no; }

    //------------------------------报告相关------------------------------
#define INDX_STR(indx)      (QString("%1").arg(indx, 2, 10, QLatin1Char('0')))
#define TEMP_STR(temp)      (QString::number(temp,'f',2))
#define SPOW_STR(spow)      (QString::number(spow,'f',2))
#define STDSPOW_STR(spow)   ("≤ " + QString::number(spow,'f',2))
#define VOLT_STR(volt)      (QString::number(volt,'f',4))
#define CURR_STR(curr)      (QString::number(curr,'f',2))
#define STAT_STR(stat)      ("0x"+QString::number(stat, 16))
#define IO_STAT_CHANGE_STR(stat1,stat2)    ("0x"+QString::number(stat1, 16) + "-->" + "0x"+QString::number(stat2, 16))
#define PWM_TEST_STR(pwm1,pwm2)   (QString::number(pwm1)+'%' + " , " + QString::number(pwm2)+'%')
#define PWM_STD_STR(pwm)   (QString::number(pwm)+'%')
#define FIRE_STAT(stat)     (stat?QString("开路"):QString("闭合"))
#define NONE_STR(stat)      ("-")
    void clear_report() {table.clear();}
    void add_report(QString title,QString data1,QString data2,QString data3,int err);
    void add_report(QString title,QString data1,QString data2,int err);
    int  gen_report();

    //------------------------------与打印窗交互------------------------------
    void msg_send(QString text, int error = MSG_OK);
    void print_frame(can_message_t msg);

    //------------------------------设备通信接口---------------------------------
    int open_can();
    int close_can();

    int connect_bat_sim();
    int close_bat_sim();
    int disconnect_bat_sim();

    void setSrcSpTest(bool b) {isSrcSpTest = b;}

    //------------------------------与BMU通信---------------------------------
    private:
    //手动确认协议------
    void Pro0_io_test_ctrl(uint8_t addr,bool mode, bool ptp);
    void Pro1_io_test_ctrl(uint8_t addr,bool mode, bool ptp);
    void Pro2_io_test_ctrl(uint8_t addr,bool mode, bool ptp);

    void Pro0_set_bal_mode(uint8_t addr, uint8_t mode, uint8_t ch , uint8_t dir);
    void Pro1_set_bal_mode(uint8_t addr, uint8_t mode, uint16_t chBit);
    void Pro2_set_bal_mode(uint8_t addr, uint16_t mode, bmu52BalIdx_T idxT, bmu52Baldrc_T drcT);

    void Pro0_set_fan_ctrl(uint8_t addr, int pwm);
    void Pro1_set_fan_ctrl(uint8_t addr, int pwm);

    bool Pro0_parseData(can_message_t &msg, BMU_DATA_T &data);
    bool Pro1_parseData(can_message_t &msg, BMU_DATA_T &data);

    bool Pro0_cell_volt_calibration(uint8_t addr, double tarVolt);
    bool Pro1_cell_volt_calibration(uint8_t addr, double tarVolt);
    bool Pro1_cell_volt_single_calibration(uint8_t addr, uint8_t chl, double tarVolt, double activityVolt);
    bool Pro1_cell_volt_calibration_clear(uint8_t addr);

    bool Pro1_Write_Sn(uint8_t addr);

    std::vector<uint16_t> Pro0_get_u16_value(uint8_t addr, uint16_t type);
    std::vector<uint16_t> Pro1_get_u16_value(uint8_t addr, uint16_t type);

    void Pro0_set_u16_value(uint8_t addr, uint16_t type, std::vector<uint16_t> cmd, bool ptp);
    void Pro1_set_u16_value(uint8_t addr, uint16_t type, std::vector<uint16_t> cmd, bool ptp);


    //自动适配协议------
    int get_all_addr(std::vector<board_addr> &addrs);

    QString get_version(uint8_t addr);

    bool read_bmu_all_data(uint8_t addr, BMU_DATA_T &data);
    bool read_bmu_only_bal_current(uint8_t addr, BMU_DATA_T &data);
    bool read_bmu_only_sn(uint8_t addr, BMU_DATA_T &data);

    bool set_cell_volt_calibration(uint8_t addr, double tarVolt);

    void set_bal_start(uint8_t addr, uint8_t mode, uint8_t ch , uint8_t dir);
    void set_bal_start(uint8_t addr, uint8_t mode, uint16_t chBit);
    void set_bal_start(uint8_t addr, uint16_t mode, bmu52BalIdx_T idxT, bmu52Baldrc_T drcT);
    void set_bal_stop();

    bool get_volt_temp_num();

    void set_afe_sleep(uint8_t addr, bool flg);//flg == true sleep
    void io_test_ctrl(uint8_t addr,bool mode, bool ptp);
    void set_bmu_reset(uint8_t addr);

    //------------------------------其他预处理---------------------------------
    bool aiTestWaitAfeOpIfStopReturnTrue();
    QList<uint8_t> getRandomList(uint8_t totalNum);
    bool genBalList(bool randomFlag);
    bool balCurrentJudgement(double StdCurAvg, double CheckCurSlefAvg, uint8_t dr, uint8_t chId);
    bool isEepromErr();
    //------------------------------signals---------------------------------
   signals:
    void showMsg(int type, QString msg);
    void LogMsg(QString msg, int error);
    void done(int state, int error);
    void update_data(int mode, int value, int countdown);

    void pldCtrlOn(void);
    void pldCtrlOff(void);

    //------------------------------实现测试功能的槽函数---------------------------------
   public slots:
    void slotInit(QString serial_no);
    int slotFlash();
    int slotFlashOnly();
    void doFlashx2();
    int slotEnvCheck();
    void slotAIcheck();
    void slotBALANCE_CHK();
    void slotBOMA_CHK();
    void slotIO_CHK();
    int slotExit(int do_report);
    void doTest(int state);
    void doFlashOnly();
    void stopTest();
    void startTest();

    //------------------------------用于bmu test debug的接口---------------------------------
    #define BMU_TEST_DEBUG      0
    void debug_progress();
};






#endif  // TEST_WORKER_H
