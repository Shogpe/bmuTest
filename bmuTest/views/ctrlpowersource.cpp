#include "ctrlpowersource.h"
#include <QByteArray>
#include <Qdebug>
#include "myhelper.h"

#define DEV_IDX_HUIHENG     1
#define ANSWER_TIME_OUT_MS  300
#define PLD_MAX_VOLT        60.0
#define PLD_MAX_CURR        10.0
#define PLD_DOUBLE_MIN      0.0001

//----------------------------------
#define PLD_PARA_ADDR_VOLT_R_00    0x00
#define PLD_PARA_ADDR_CURR_R_01    0x01

#define PLD_PARA_ADDR_VOLT_W_03    0x03
#define PLD_PARA_ADDR_CURR_W_04    0x04

#define PLD_PARA_ADDR_OUTPUT_W_33  0x33
//----------------------------------
#define SCPI_VOLT       "VOLTage"
#define SCPI_CURR       "CURRent"
#define SCPI_OUTPUT     "OUTPut"
#define SCPI_REMOTE     "SYSTem:REMote"

#define SCPI_OUTPUT_ON      "ON"
#define SCPI_OUTPUT_OFF     "OFF"

#define SCPI_END_FLAG       "\n"




//----------------------------------
uint16_t CtrlPowerSource::CRC16(QByteArray bArry,int len)
{
    uint16_t crc = 0xFFFF;
    for (int i = 0; i < len; ++i) {
        crc ^= static_cast<uint8_t>(bArry[i]);
        for (int j = 0; j < 8; ++j) {
            if (crc & 0x0001) {
                crc = (crc >> 1) ^ 0xA001;
            } else {
                crc >>= 1;
            }
        }
    }
    return crc;
}

bool CtrlPowerSource::isCrcCorrect(QByteArray bArry)
{
    if(bArry.length() <= 2)
    {
        return false;
    }
    else
    {
        uint16_t crcCal = CRC16(bArry, bArry.length());
        if(crcCal == 0)
        {
            return true;
        }
        else
        {
            return false;
        }
    }

}



const PLDUartSet_T uartSetPld =
{
    "IT6922A",
    QSerialPort::Baud9600,
    QSerialPort::Data8,
    QSerialPort::NoParity,
    QSerialPort::OneStop,
    QSerialPort::NoFlowControl,
};

CtrlPowerSource::~CtrlPowerSource()
{
    if(port != nullptr)
    {
        port->close();
    }


}


CtrlPowerSource::CtrlPowerSource()
{
    port = new QSerialPort;
}


bool CtrlPowerSource::connectPort()
{
    if(commStat == true)
    {
        emit LogMsg(tr("%1-%2已连接，无需再次连接---波特率:%3,  数据位:%4,  校验位:%5,  停止位:%6")
               .arg(uartSetPld.name)
               .arg(port->portName())
               .arg(port->baudRate())
               .arg(port->dataBits())
               .arg(port->parity())
               .arg(port->stopBits()),0);
        return true;
    }
    if(!port->open(QIODevice::ReadWrite))
    {
        //打开失败
        emit LogMsg(tr("连接失败：COM口连接异常"),1);
        setCommStat(false);
        return false;
    }
    if(devIdx == 1)
    {
        port->setBaudRate(uartSetPld.baudRate);
        port->setDataBits(uartSetPld.dataBits);
        port->setParity(uartSetPld.parity);
        port->setStopBits(uartSetPld.StopBits);
        port->setFlowControl(uartSetPld.flowCtrl);
    }
    emit LogMsg(tr("连接%1-%2---波特率:%3,  数据位:%4,  校验位:%5,  停止位:%6")
           .arg(uartSetPld.name)
           .arg(port->portName())
           .arg(port->baudRate())
           .arg(port->dataBits())
           .arg(port->parity())
           .arg(port->stopBits()),0);
    setCommStat(true);
    return true;
}

bool CtrlPowerSource::disconnectPort()
{
    emit LogMsg(tr("断开%1-%2").arg(uartSetPld.name).arg(port->portName()),0);
    port->close();
    setCommStat(false);
    return true;
}

void CtrlPowerSource::setCommStat(bool stat)
{
    commStat = stat;
    emit commStatChanged(stat);
}

void CtrlPowerSource::setPortName(QString portName)
{
    port->setPortName(portName);
}

void CtrlPowerSource::setDevIdx(int deviceIdx)
{
    devIdx = deviceIdx;
}

bool CtrlPowerSource::readVoltCurr()
{
    bool res = true;
    //---------------电压电流回读--------------
    QString voltStr,currStr;
    scpiCmdWrite(SCPI_REMOTE,0);
    if(scpiCmdRead(SCPI_VOLT,voltStr))
    {
        emit LogMsg(tr("回读端子测量电压成功：%1V").arg(voltStr),0);
        voltRead = voltStr.toDouble();
    }
    else
    {
        res = false;
        emit LogMsg(tr("回读端子测量电压失败"),1);
    }

    if(scpiCmdRead(SCPI_CURR,currStr))
    {
        emit LogMsg(tr("回读端子测量电流成功：%1A").arg(currStr),0);
        currRead = currStr.toDouble();
    }
    else
    {
        res = false;
        emit LogMsg(tr("回读端子测量电流失败"),1);
    }
    return res;
}

void CtrlPowerSource::readTest()
{
    readVoltCurr();
}

void CtrlPowerSource::stopPld(void)
{
    //---------------输出配置--------------
    emit LogMsg(tr("正在关闭电源输出..."),0);
    scpiCmdWrite(SCPI_REMOTE,0);
    scpiCmdWrite(SCPI_OUTPUT,"OFF");

    QString voltStr;

    for(int retryCnt = 0; retryCnt < 10; retryCnt++)
    {
        if(scpiCmdRead(SCPI_VOLT,voltStr))
        {
            emit LogMsg(tr("电源关闭中，当前电压：%1V").arg(voltStr),0);
            voltRead = voltStr.toDouble();
        }
        if(fabs(voltStr.toDouble()) < 0.2)
        {
            emit LogMsg(tr("关闭电源输出成功"),0);
            return;
        }
        myHelper::Sleep(1000);
    }

    emit LogMsg(tr("关闭电源输出失败"),1);
}

void CtrlPowerSource::startPld(void)
{
//    qDebug() << voltConfig << currConfig;
//    emit LogClear();
    if(!commStat)
    {
        emit LogMsg(tr("串口未连接"),1);
        return;
    }

    if(voltConfig >= 0.0
    && voltConfig <= PLD_MAX_VOLT
    && currConfig >= 0.0
    && currConfig <= PLD_MAX_CURR)
    {

        scpiCmdWrite(SCPI_REMOTE,0);
        //---------------电压电流配置--------------
        if(scpiCmdWrite(SCPI_VOLT,QString::number(voltConfig,'g')))
        {
            emit LogMsg(tr("设置电源电压成功：%1V").arg(QString::number(voltConfig,'f',3)),0);
        }
        else
        {
            emit LogMsg(tr("设置电源电压失败"),1);
        }

        if(scpiCmdWrite(SCPI_CURR,QString::number(currConfig,'g')))
        {
            emit LogMsg(tr("设置电源电电流成功：%1A").arg(QString::number(currConfig,'f',3)),0);
        }
        else
        {
            emit LogMsg(tr("设置电源电流失败"),1);
        }

        //---------------输出配置--------------
        if(scpiCmdWrite(SCPI_OUTPUT,"ON"))
        {
            emit LogMsg(tr("设置电源输出成功"),0);
        }
        else
        {
            emit LogMsg(tr("设置电源输出失败"),1);
        }

        //---------------等待回读--------------
        emit LogMsg(tr("等待输出稳定后的回读,需要几秒时间，请不要做其他操作"),0);

        //---------------电压电流回读--------------
        QString voltStr,currStr;

//        myHelper::Sleep(1500);

//        if(scpiCmdRead(SCPI_VOLT,voltStr))
//        {
//            emit LogMsg(tr("回读端子测量电压：%1V").arg(voltStr),0);
//            voltRead = voltStr.toDouble();
//        }
//        else
//        {
//            emit LogMsg(tr("回读端子测量电压失败---请检查Com口选择或线路连接"),1);
//        }

//        if(scpiCmdRead(SCPI_CURR,currStr))
//        {
//            emit LogMsg(tr("回读端子测量电流成功：%1A").arg(currStr),0);
//            currRead = currStr.toDouble();
//        }
//        else
//        {
//            emit LogMsg(tr("回读端子测量电流失败---请检查Com口选择或线路连接"),1);
//        }

//        if(fabs(voltStr.toDouble() - voltConfig) < 0.05)
//        {
//            emit LogMsg(tr("输出电压已稳定"),0);
//        }
//        else
//        {
//            emit LogMsg(tr("输出电压不稳定"),1);
//        }

        for(int retryCnt = 0; retryCnt < 10; retryCnt++)
        {
            if(scpiCmdRead(SCPI_VOLT,voltStr))
            {
                emit LogMsg(tr("电源开启中，当前电压：%1V").arg(voltStr),0);
                voltRead = voltStr.toDouble();
            }
            if(fabs(voltStr.toDouble() - voltConfig) < 0.05)
            {
                break;
            }
            myHelper::Sleep(1000);
        }
        if(fabs(voltStr.toDouble() - voltConfig) < 0.05)
        {
            emit LogMsg(tr("开启电源输出成功"),0);
        }
        else
        {
            emit LogMsg(tr("开启电源输出失败"),1);
        }

    }
}

bool CtrlPowerSource::writeCmd(QByteArray &sendStr)
{
//    port->clear();
    port->waitForReadyRead(ANSWER_TIME_OUT_MS);
    int recvLen = static_cast<int>(port->bytesAvailable());

    if(recvLen > 0)
    {
        port->readAll();
    }
    port->write(sendStr);
//    emit LogMsg("send:" + sendStr,0);
    return true;
}

bool CtrlPowerSource::readAns(QByteArray &recvStr)
{
    recvStr.clear();

    int recvLen;
    QByteArray temp;
    while(1){
        port->waitForReadyRead(ANSWER_TIME_OUT_MS);
        recvLen = static_cast<int>(port->bytesAvailable());
        temp = port->readAll();
        recvStr.append(temp);
        if(temp.length() <= 0)
        {
            break;
        }
    }

    if(recvStr.length() > 0)
    {
        recvStr.replace("\r","");
        recvStr.replace("\n","");
        recvStr.replace(" ","");
//        emit LogMsg("recv:" + recvStr,0);
        return true;
    }
    else
    {
        port->clear();
        return false;
    }
}

bool CtrlPowerSource::scpiCmdRead(QString cmd, QString &val)
{
    myHelper::Sleep(ANSWER_TIME_OUT_MS);
    QByteArray sendStr;
    QByteArray recvStr;
    double dVal = val.toDouble();
    if(cmd == SCPI_VOLT)
    {
        sendStr.append("MEASure:VOLTage?");
        sendStr.append(SCPI_END_FLAG);
        writeCmd(sendStr);

        if(!readAns(recvStr))
        {
            return false;
        }

        dVal = QString(recvStr).toDouble();

        if(dVal <= PLD_MAX_VOLT && dVal >= 0)
        {
            if(dVal < PLD_DOUBLE_MIN)
            {
                val = "0.0";
            }
            else
            {
                val = QString::number(dVal,'f',4);
            }
            return true;
        }
        else
        {
            return false;
        }

    }
    else if(cmd == SCPI_CURR)
    {
        sendStr.append("MEASure:CURRent?");
        sendStr.append(SCPI_END_FLAG);
        writeCmd(sendStr);

        if(!readAns(recvStr))
        {
            return false;
        }

        dVal = QString(recvStr).toDouble();

        if(dVal <= PLD_MAX_CURR && dVal >= 0)
        {
            if(dVal < PLD_DOUBLE_MIN)
            {
                val = "0.0";
            }
            else
            {
                val = val = QString::number(dVal,'f',4);
            }
            return true;
        }
        else
        {
            return false;
        }
    }
    else if(cmd == SCPI_OUTPUT)
    {

    }

    return false;
}


bool CtrlPowerSource::scpiCmdWrite(QString cmd, QString val)
{
    myHelper::Sleep(ANSWER_TIME_OUT_MS);
    QByteArray sendStr;
    QByteArray recvStr;
    double dVal = val.toDouble();
    if(cmd.startsWith(SCPI_VOLT))
    {
        sendStr.append("SOURce:VOLTage ");
        if(dVal <= PLD_MAX_VOLT && dVal >= 0)
        {
            if(dVal < PLD_DOUBLE_MIN) val = "0.0";
            sendStr.append(val);
        }
        else
        {
            return false;
        }
        sendStr.append(SCPI_END_FLAG);
        writeCmd(sendStr);
        return true;
    }
    else if(cmd.startsWith(SCPI_CURR))
    {
        sendStr.append("SOURce:CURRent ");
        if(dVal <= PLD_MAX_CURR && dVal >= 0)
        {
            if(dVal < PLD_DOUBLE_MIN) val = "0.0";
            sendStr.append(val);
        }
        else
        {
            return false;
        }
        sendStr.append(SCPI_END_FLAG);
        writeCmd(sendStr);
        return true;
    }
    else if(cmd.startsWith(SCPI_OUTPUT))
    {
        sendStr.append("SOURce:OUTput ");
        if(val == SCPI_OUTPUT_ON || val == SCPI_OUTPUT_OFF)
        {
            sendStr.append(val);
        }
        else
        {
            return false;
        }
        sendStr.append(SCPI_END_FLAG);
        writeCmd(sendStr);
        return true;
    }
    else if(cmd.startsWith(SCPI_REMOTE))
    {
        sendStr.append("SYSTem:REMote");
        sendStr.append(SCPI_END_FLAG);
        writeCmd(sendStr);
        return true;
    }

    return false;
}



