#ifndef CTRLPOWERSOURCE_H
#define CTRLPOWERSOURCE_H
#include <QObject>

#include <QtSerialPort/QSerialPort>
#include <QtSerialPort/QSerialPortInfo>

typedef struct
{
    QString name;
    QSerialPort::BaudRate    baudRate;
    QSerialPort::DataBits    dataBits;
    QSerialPort::Parity      parity;
    QSerialPort::StopBits    StopBits;
    QSerialPort::FlowControl flowCtrl;
}PLDUartSet_T;


#define BUF_MAX_LEN 1024
typedef struct
{
    uint8_t  data[BUF_MAX_LEN];
    uint16_t len;
}u8Buf_t;

class CtrlPowerSource: public QObject
{
    Q_OBJECT
public:
    CtrlPowerSource();
    ~CtrlPowerSource();

    void setCommStat(bool stat);
    bool connectPort();
    bool disconnectPort();

    void setPortName(QString portName);
    void setDevIdx(int deviceIdx);

    void readTest();
    bool readVoltCurr();

//    bool modBusRSingleWord(uint16_t addr, uint16_t&data);
//    bool modBusWSingleWord(uint16_t addr, uint16_t data);

    bool scpiCmdRead(QString cmd, QString &val);
    bool scpiCmdWrite(QString cmd, QString val);

    bool writeCmd(QByteArray &sendStr);
    bool readAns(QByteArray &recvStr);
    void startPld(void);
    void stopPld(void);

    double volt() {return voltRead;}
    double curr() {return currRead;}

private:

    uint16_t CRC16(QByteArray bArry, int len);
    bool isCrcCorrect(QByteArray bArry);

    int devIdx = -1;
    QSerialPort* port = nullptr;

    bool commStat = false;
    int defaultV = 0;
    int defaultI = 0;
    int defaultP = 0;
    int id = 1;

    double voltRead;
    double currRead;

    double voltConfig;
    double currConfig;


signals:
    void LogMsg(QString msg, int error);
    void LogClear(void);
    void commStatChanged(bool stat);

public slots:
    void setId(int i) {id = i;}
    void setVoltConfig(double i) {voltConfig = i;}
    void setCurrConfig(double i) {currConfig = i;}
};

#endif // CTRLPOWERSOURCE_H
