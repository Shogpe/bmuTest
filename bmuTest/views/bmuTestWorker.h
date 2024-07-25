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
    double Tpole[2];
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

    uint16_t HardVer;
    uint32_t SoftVer;

    uint16_t Err;
    uint16_t Ubreak2;
    uint16_t Status;

    uint16_t SN[3];

    uint16_t NcellU;
    uint16_t NcellT;

    uint16_t boma;
    uint16_t addr;
} BMU_DATA_T;
//系统支持的最大BMU模拟量个数(用于存储长度定义)
#define SYS_MAX_BmuNum       60  //最大支持60个
#define SYS_MAX_CANxBmuNum   30  //每个CAN最大支持数(CAN2起始序号)
#define SYS_MAX_BMU_CellNum  64  //最大单体个数
#define SYS_MAX_BMU_PackTNum 64   //最大模组温度个数
#define SYS_MAX_BMU_PoleTNum 4   //最大极柱温度个数
#define SYS_MAX_BMU_TempNum  (SYS_MAX_BMU_PackTNum + SYS_MAX_BMU_PoleTNum)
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

    BMU_DATA_T test_data;
    BMU_DATA_T bmu1_data;
    BMU_DATA_T bmu2_data;
    bool ReadALL(uint8_t addr, uint16_t type, BMU_DATA_T &data);
    bool parseData(can_message_t &msg, BMU_DATA_T &data);
    bool parseA00Data(can_message_t &msg, BMU_DATA_T &data);
    int gen_report();
    QStringList table;
    void setSN(QString serial_no) { this->sn = serial_no; }

    QList<QByteArray>* balCmdList;
    Bat_Simulator *batSim = nullptr;

   private:
    QMutex m_mutex;
    ECanClass *m_can=nullptr;
    int state;   // 状态机
    int isStop;  // 退出测试状态
    int is_error;
//    FirmwareManager firmwareManager;
    QByteArray sn_check(QString sn);
    void msg_send(QString text, int error = 0);
    int open_can();
    int close_can();

    int connect_bat_sim();
    int close_bat_sim();
    int disconnect_bat_sim();
    //
    int get_all_addr(std::vector<board_addr> &addrs);  // 广播获取地址
    QString get_version(uint8_t addr);
    std::vector<uint16_t> set_A00_fan_ctrl(uint8_t addr,uint8_t mode, bool ptp);
    std::vector<uint16_t> set_52_Addr_Out_ctrl(uint8_t addr,bool mode, bool ptp);
    std::vector<uint16_t> set_A00_bal_mode(uint8_t addr, uint16_t chBit , uint8_t mode, bool ptp);
    bool set_52_calibration(uint8_t addr, uint16_t ch, double tarVolt);
    bool set_52_calibration(uint8_t addr, double tarVolt);    
    bool BatBoxGetVoltAndCurrAndDelay(int nBoxID, float &fVolt, float &fCurrent,double stdVol);
    bool BatBoxGetVoltAndCurrAndDelay(int nBoxID, float &fVolt, float &fCurrent);

    std::vector<uint16_t> set_52_bal_mode(uint8_t addr, uint16_t mode, bmu52BalIdx_T idxT, bmu52Baldrc_T drcT);
    bool a00_Write_Sn(uint8_t addr);
    std::vector<uint16_t> get_u16_value(uint8_t addr, uint16_t type);
    std::vector<uint16_t> set1_u16_value(uint8_t addr, uint16_t type, std::vector<uint16_t> cmd, bool ptp);
    std::vector<uint16_t> set_u16_value(uint8_t addr, uint16_t type, std::vector<uint16_t> cmd, bool ptp);
   signals:
    void showMsg(int type, QString msg);
    void LogMsg(QString msg, int error);
    void done(int state, int error);
    void update_data(int mode, int value, int countdown);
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
};

#endif  // TEST_WORKER_H
