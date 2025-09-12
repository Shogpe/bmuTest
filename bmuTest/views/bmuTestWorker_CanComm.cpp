#include "bmuTestWorker.h"
#include <qthread.h>
#include <QDebug>
#include <QMenu>
#include <QMetaType>
#include <QSettings>
#include <QShortcut>
#include <Qlist>
#include "can_protocol.h"
#include "config.h"
#include "myhelper.h"

#ifndef MIN
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#endif

#ifndef MAX
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#endif

//测试用打印报文-----
void TestWorker::print_frame(can_message_t msg)
{
     QString aa;
     aa = QString::number(msg.id,16) + ":" +" "
             +QString::number(msg.data[0],16)+" "
             +QString::number(msg.data[1],16)+" "
             +QString::number(msg.data[2],16)+" "
             +QString::number(msg.data[3],16)+" "
             +QString::number(msg.data[4],16)+" "
             +QString::number(msg.data[5],16)+" "
             +QString::number(msg.data[6],16)+" "
             +QString::number(msg.data[7],16)+" ";
     msg_send("下发指令-->" + aa,MSG_OK);
}

static int16_t pu8ToI16(uint8_t* u8data) {
    int16_t v = 0;
    if (!u8data) return 0;
    v = (int16_t)((uint16_t)u8data[1] | (uint16_t)u8data[0] << 8);
    return v;
}
static uint16_t pu8ToU16(uint8_t* u8data) {
    uint16_t v = 0;
    if (!u8data) return 0;
    v = ((uint16_t)u8data[1] | (uint16_t)u8data[0] << 8);
    return v;
}
static uint32_t pu8ToU32(uint8_t* u8data) {
    uint32_t v = 0;
    if (!u8data) return 0;
    int i = 0;
    do {
        v = v << 8 | u8data[i++];
    } while (i < sizeof(v));
    return v;
}


//Pro0 --- 主动均衡MOS矩阵协议的功能
//Pro1 --- 并充液冷协议的功能
//Pro2 --- 液冷功能在Pro1的基础上有改动的内容

//-----------------------------------------------------------------------------------------
//-------------------------------------------帧生成----------------------------------------
//-----------------------------------------------------------------------------------------
static uint32_t Pro0_gen_id(uint32_t proto_no = 0x60, uint8_t saddr = 0xF0, uint8_t daddr = 0, uint8_t err_type = 0x0, bool cnt = 0x0, bool ptp = 0x1) {
    daddr = ptp == 0 ? 0xFF : daddr;
    return (((proto_no & 0xFF) << 21) | ((err_type & 0x07) << 18) | ((ptp & 0x01) << 17) | ((cnt & 0x01) << 16) | ((saddr & 0xFF) << 8) | (daddr & 0xFF));
}
static uint32_t Pro0_gen_request(uint8_t daddr = 0, bool ptp = 0x1) {
    daddr = ptp == 0 ? 0xFF : daddr;
    return (((0x60 & 0xFF) << 21) | ((ptp & 0x01) << 17) | ((0xF0 & 0xFF) << 8) | (daddr & 0xFF));
}

static uint32_t Pro1_gen_id(uint8_t msgType = 0xD0, uint8_t saddr = 0xF1, uint8_t daddr = 0, bool cnt = 0x0, bool ptp = 0x1) {
    daddr = ptp == 0 ? 0xFF : daddr;
    union
    {
        uint32_t u32Word;
        struct
        {
            unsigned da   :8;
            unsigned sa   :8;
            unsigned pdu  :8;
            unsigned dp   :1;
            unsigned exten:1;
            unsigned prior:3;
            unsigned unuse:3;
        } Pro1Bits;
    }temp;
    temp.u32Word = 0x00000000;
    temp.Pro1Bits.prior        = 0x06;
    temp.Pro1Bits.exten        = 0x00;
    temp.Pro1Bits.dp           = cnt;
    temp.Pro1Bits.pdu          = msgType;
    temp.Pro1Bits.sa           = saddr;
    temp.Pro1Bits.da           = daddr;

    return temp.u32Word;
}
static uint32_t Pro1_gen_request(uint8_t daddr = 0, bool ptp = 0x1) {
    daddr = ptp == 0 ? 0xFF : daddr;
    union
    {
        uint32_t u32Word;
        struct
        {
            unsigned da   :8;
            unsigned sa   :8;
            unsigned pdu  :8;
            unsigned dp   :1;
            unsigned exten:1;
            unsigned prior:3;
            unsigned unuse:3;
        } Pro1Bits;
    }temp;
    temp.u32Word = 0x00000000;
    temp.Pro1Bits.prior        = 0x06;
    temp.Pro1Bits.exten        = 0x00;
    temp.Pro1Bits.dp           = 0x00;
    temp.Pro1Bits.pdu          = 0x00;
    temp.Pro1Bits.sa           = 0xF0;
    temp.Pro1Bits.da           = daddr;

    return temp.u32Word;
}



//-----------------------------------------------------------------------------------------
//-------------------------------------------协议指令---------------------------------------
//-----------------------------------------------------------------------------------------

bool TestWorker::Pro1_Write_Sn(uint8_t addr){
    can_message_t msg;

    uint8_t temp[8] = {0};

    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;

    FOR_RETRY(3){
        qDebug()<<"----第"<<RETRY_TIMES_VALUE()<<"次写入条码信息";
        //写入条码
        msg.id = Pro1_gen_id(0xd8,0xf1,addr,0x00,0x01);//D8指令，条码写入指令
        memset(msg.data, 0, msg.dlc);
        for(int i = 0; i < msg.dlc; i++){
            msg.data[i] = sn_code.at(i);
        }
        m_mutex.lock();
        m_can->Write(msg);
        m_mutex.unlock();

        msg.id = Pro1_gen_id(0xd0,0xf1,addr,0x00,0x01);//D0指令，读信息
        memset(msg.data, 0, msg.dlc);
        msg.data[0] = 0xA1;
        msg.data[3] = 0x20;
        m_mutex.lock();
        if (m_can->Write(msg) == STATUS_OK) {
            do {
                // 读数据，直到失败才返回
                QElapsedTimer t;
                t.start();
                if (m_can->Read(msg, 500) == 1) {
                    Packet_Pro1_Typedef CanPacket;
                    packet_unpack(&msg, &CanPacket);
                    if (CanPacket.idMsgType == BMSP_MSG_GET_BMU_SN) {
                        for(int i = 0; i < msg.dlc; i++){
                            temp[i] = CanPacket.u8Data[i];
                            qDebug()<<i<<"===="<< CanPacket.u8Data[i] << uint8_t(sn_code.at(i));
                        }
                    }
                    continue;
                }
                break;
            } while (true);
        }
        m_mutex.unlock();

        uint8_t allMatch = 1;
        for(int i = 0; i < msg.dlc; i++){
            if(uint8_t(sn_code.at(i)) != temp[i]) allMatch = 0;
        }

        if(allMatch) return true;
    }

    return false;
}

void TestWorker::Pro0_io_test_ctrl(uint8_t addr,bool mode, bool ptp) {
    std::vector<uint16_t> cmd;
    cmd.clear();
    if(mode == true){
        cmd.push_back(uint16_t(0x0));
        cmd.push_back(uint16_t(0x55));
        cmd.push_back(uint16_t(100));
        Pro0_set_u16_value(current_addr, (BMSP_MSGTYPE_BYTE_GET << 12) | BMSP_VALUE_BATT_CURR, cmd, 1);
    }else{
        cmd.push_back(uint16_t(0x0));
        cmd.push_back(uint16_t(0x44));
        cmd.push_back(uint16_t(0));
        Pro0_set_u16_value(current_addr, (BMSP_MSGTYPE_BYTE_GET << 12) | BMSP_VALUE_BATT_CURR, cmd, 1);
    }
}


void TestWorker::Pro1_io_test_ctrl(uint8_t addr,bool mode, bool ptp) {
    std::vector<uint16_t> value;
    value.clear();
    can_message_t msg;
    //清均衡故障
    msg.id = Pro1_gen_id(0xD0,0xf1,addr,0x00,ptp);//ptp,A1指令，配置风扇状态
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);
    msg.data[0] = 0xA1;
    if(mode == true){
        msg.data[5] = 0x55;
        msg.data[6] = 100U;
    }else{
        msg.data[5] = 0x44;
        msg.data[6] = 0U;
    }

    m_mutex.lock();
    m_can->Write(msg);//no replay
    m_mutex.unlock();
}

void TestWorker::Pro2_io_test_ctrl(uint8_t addr,bool mode, bool ptp) {
    std::vector<uint16_t> value;
    value.clear();
    can_message_t msg;
    //清均衡故障
    msg.id = Pro1_gen_id(0xD0,0xf1,addr,0x00,ptp);//ptp,A1指令，配置风扇状态
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);
    msg.data[0] = 0xc8;
    msg.data[1] = 0x02;
    if(mode == true){
        msg.data[2] = 0x01;

    }else{
        msg.data[2] = 0x02;

    }

    m_mutex.lock();
    m_can->Write(msg);//no replay
    m_mutex.unlock();
}



bool TestWorker::Pro0_cell_volt_calibration(uint8_t addr, double tarVolt) {

    if(!(cfg.test.batSimEn&&batSimRequire))
    {
        return true;//非电池模拟器，跳过校准
    }
    for(int i = 0; i < batSim->batNum; i++)
    {
        batSim->SetVoltCurrent(i,batSim->currSet,int(tarVolt*1000));
    }

    std::vector<uint16_t> cmd;

    double volt,curr;

    FOR_RETRY(5)
    {
        batSim->GetVoltCurr(0,volt,curr,tarVolt);
        if(fabs(tarVolt - volt)<=0.001){
            //电压稳定
            break;
        }
        msg_send(tr("差值：tarVolt:%1 volt%2").arg(double(tarVolt)).arg(double(volt)),MSG_OK);

        if(LAST_RETRY()){
            //电池配置失败
            return false;
        }
    }

    cmd.push_back(uint16_t(tarVolt*1000));
    cmd.push_back(uint16_t(0));
    cmd.push_back(uint16_t(0));
    Pro0_set_u16_value(addr, BMSP_VALUE_CELL_VOLT_CAL, cmd, 1);
    return true;
}

bool TestWorker::Pro1_cell_volt_calibration(uint8_t addr, double tarVolt) {

    if(!(cfg.test.batSimEn&&batSimRequire))
    {
        return true;//非电池模拟器，跳过校准
    }

    union
    {
        uint16_t word;
        uint8_t  buf[2];
    } u16Temp;
    u16Temp.word = uint16_t(tarVolt*1000);

    can_message_t msg;

    msg.id = Pro1_gen_id(0xd0,0xf1,addr,0x00,1);
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);
    msg.data[0] = 0xB2;
    msg.data[1] = 0xAA;
    msg.data[2] = 0x55;


    msg.data[3] = u16Temp.buf[1];
    msg.data[4] = u16Temp.buf[0];

    double volt,curr;

    FOR_RETRY(5){
        batSim->GetVoltCurr(0,volt,curr,tarVolt);
        if(fabs(tarVolt - volt)<=0.001){
            //电压稳定
            break;
        }
        msg_send(tr("差值：tarVolt:%1 volt%2").arg(double(tarVolt)).arg(double(volt)),MSG_OK);
        if(LAST_RETRY())
        {
            return false;
        }
    }
    //电池配置成功
    m_mutex.lock();
    m_can->Write(msg);//no replay
    m_mutex.unlock();
    //------------------------------------
    msg_send(tr("通道：全通道 ，基准电压回读值：%1").arg(double(volt)),MSG_OK);
    msg_send("下发指令-->" ,MSG_OK);
    print_frame(msg);
    //------------------------------------
    return true;
}

bool TestWorker::Pro1_cell_volt_single_calibration(uint8_t addr,uint8_t chl, double tarVolt, double activityVolt) {

    if(!(cfg.test.batSimEn&&batSimRequire))
    {
        return true;//非电池模拟器，跳过校准
    }

    union
    {
        uint16_t word;
        uint8_t  buf[2];
    } u16Temp;


    can_message_t msg;

    msg.id = Pro1_gen_id(0xd0,0xf1,addr,0x00,1);
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);
    msg.data[0] = 0xB2;
    msg.data[1] = 0xAA;
    msg.data[2] = chl;

    double volt,curr;

    FOR_RETRY(5){
        batSim->GetVoltCurr(chl,volt,curr,tarVolt);
        if(fabs(tarVolt - volt)<=0.003 && fabs(activityVolt - volt)<=(cfg.spCaliDiff/1000)){
            //电压稳定且在允许范围内
            u16Temp.word = uint16_t(volt*1000);
            msg.data[3] = u16Temp.buf[1];
            msg.data[4] = u16Temp.buf[0];

            break;
        }
//        msg_send(tr("校准-各项数值：tarVolt:%1 simvolt%2 bmuvolt%3").arg(double(tarVolt)).arg(double(volt)).arg(double(activityVolt)),MSG_OK);

        if(LAST_RETRY())
        {
            msg_send(tr("通道：%1 ，校准失败。").arg(chl+1).arg(double(volt)),1);
            return false;
        }
        QThread::msleep(BAT_CH_SET_DELAY_MS);
    }
    m_mutex.lock();
    m_can->Write(msg);//no replay
    m_mutex.unlock();
    //------------------------------------
    msg_send(tr("通道：%1 ，基准电压回读值：%2").arg(chl+1).arg(double(volt)),MSG_OK);
    //msg_send("下发指令-->" ,MSG_OK);
    print_frame(msg);
    //------------------------------------
    return true;
}

bool TestWorker::Pro1_cell_volt_calibration_clear(uint8_t addr) {

    if(!(cfg.test.batSimEn&&batSimRequire))
    {
        return true;//非电池模拟器，跳过校准
    }

    can_message_t msg;

    msg.id = Pro1_gen_id(0xd0,0xf1,addr,0x00,1);
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);
    msg.data[0] = 0xB5;
    msg.data[1] = 0xAA;
    msg.data[2] = 0x55;


    msg.data[3] = 0x00;
    msg.data[4] = 0x00;

    msg.data[5] = 0x00;
    msg.data[6] = 0x00;
    msg.data[7] = 0x00;


    msg_send(tr("清除校准参数成功"),MSG_OK);
    m_mutex.lock();
    m_can->Write(msg);//no replay
    m_mutex.unlock();
    return true;
}

//输入： BMU地址、均衡模式、开启通道、均衡方向（不用设置ptp，除停止外，默认广播）
void TestWorker::Pro0_set_bal_mode(uint8_t addr, uint8_t mode, uint8_t ch , uint8_t dir) {
    std::vector<uint16_t> cmd;

    cmd.clear();
    cmd.push_back(uint16_t(0xAA55));
    cmd.push_back(uint16_t(0));
    cmd.push_back(uint16_t(0));
    Pro0_set_u16_value(addr, BMSP_VALUE_BALANCE_CLEAR, cmd, 0);


    if(ch < 0) ch = 0;
    if(ch > 15) ch = 15;
    if(mode != MODE_MANU && mode != MODE_STOP)
    {
        mode = MODE_STOP;
    }
    cmd.clear();

    cmd.push_back(uint16_t(mode<<8 | addr));
    cmd.push_back(uint16_t(ch << 8) | dir);
    cmd.push_back((uint16_t(cfg.set_balance_i) << 8) | 0x0A);
    Pro0_set_u16_value(addr, BMSP_VALUE_BALANCE_MODE_SETUP, cmd, 0);

}

//输入： BMU地址、均衡模式、开启通道掩码（不用设置ptp，除停止外，默认ptp）
void TestWorker::Pro1_set_bal_mode(uint8_t addr, uint8_t mode, uint16_t chBit) {

    can_message_t msg;
    //清均衡故障
    msg.id = Pro1_gen_id(0xd0,0xf1,addr,0x00,1);//ptp,D0指令，清均衡故障
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);
    msg.data[0] = 0xC0;
    msg.data[1] = 0xAA;
    msg.data[2] = 0x55;
    m_mutex.lock();
    m_can->Write(msg);//no replay
    m_mutex.unlock();

            //均衡指令
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);
    if(mode == 0x00){
        qDebug()<<"发送Pro1均衡命令，停止均衡";
        msg.id = Pro1_gen_id(0xd3,0xf1,0xff,0x00,0x00);//广播,D3指令，均衡指令
    }else if(mode == 0x88){
        msg.data[0] = mode;
        msg.data[1] = 0x02;
        msg.data[2] = 0x02;
        msg.data[3] = uint8_t(chBit>>8);
        msg.data[4] = uint8_t(chBit>>0);
        msg.data[5] = 0xff;
        qDebug()<<"发送Pro1均衡命令，手动均衡";
        msg.id = Pro1_gen_id(0xd3,0xf1,addr,0x00,1);//ptp,D3指令，均衡指令
    }else if(mode == 0xAA){
        msg.data[0] = mode;
        msg.data[1] = 0x02;
        msg.data[2] = 0x02;
        msg.data[3] = uint8_t(chBit>>8);
        msg.data[4] = uint8_t(chBit>>0);
        msg.data[5] = uint8_t(3600U>>8);
        msg.data[6] = uint8_t(3600U>>0);
        msg.data[7] = 0U;
        qDebug()<<"发送Pro1均衡命令，自动均衡";
        msg.id = Pro1_gen_id(0xd3,0xf1,addr,0x00,1);//ptp,D3指令，均衡指令
    }
    m_mutex.lock();
    m_can->Write(msg);//no replay
    m_mutex.unlock();

}

//输入： BMU地址、均衡模式、开启通道组合、均衡方向组合（不用设置ptp，除停止外，默认ptp）
void TestWorker::Pro2_set_bal_mode(uint8_t addr, uint16_t mode, bmu52BalIdx_T idxT, bmu52Baldrc_T drcT) {

    can_message_t msg;
    //清均衡故障
    msg.id = Pro1_gen_id(0xd0,0xf1,addr,0x00,1);//ptp,D0指令，清均衡故障
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);
    msg.data[0] = 0xC0;
    msg.data[1] = 0xAA;
    msg.data[2] = 0x55;
    m_mutex.lock();
    m_can->Write(msg);//no replay
    m_mutex.unlock();

            //均衡指令
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);
    if(mode == 0x00){
        qDebug()<<"发送液冷均衡命令，停止均衡";
        msg.id = Pro1_gen_id(0xd2,0xf1,0xff,0x00,1);//广播,D2指令，均衡指令
    }else{
        mode = 0x88;
        msg.data[0] = mode;
        msg.data[1] = idxT.bytes[1];
        msg.data[2] = idxT.bytes[0];
        msg.data[3] = drcT.bytes;
        msg.data[4] = 0x22;
        msg.data[5] = 0x22;
        msg.data[6] = 0xFF;
        msg.data[7] = 0xFF;

        qDebug()<<QString("发送液冷手动均衡命令：A-%1-%2、B-%3-%4、C-%5-%6、D-%7-%8")
                        .arg(idxT.bits.idxA + 1).arg(drcT.bits.drcA==0x01?"放电":"充电")
                        .arg(idxT.bits.idxB + 1).arg(drcT.bits.drcB==0x01?"放电":"充电")
                        .arg(idxT.bits.idxC + 1).arg(drcT.bits.drcC==0x01?"放电":"充电")
                        .arg(idxT.bits.idxD + 1).arg(drcT.bits.drcD==0x01?"放电":"充电");
        msg_send(QString("发送液冷手动均衡命令：A-%1-%2、B-%3-%4、C-%5-%6、D-%7-%8")
                        .arg(idxT.bits.idxA + 1).arg(drcT.bits.drcA==0x01?"放电":"充电")
                        .arg(idxT.bits.idxB + 1).arg(drcT.bits.drcB==0x01?"放电":"充电")
                        .arg(idxT.bits.idxC + 1).arg(drcT.bits.drcC==0x01?"放电":"充电")
                        .arg(idxT.bits.idxD + 1).arg(drcT.bits.drcD==0x01?"放电":"充电"));
        msg.id = Pro1_gen_id(0xd2,0xf1,addr,0x00,1);//ptp,D2指令，均衡指令
    }
    m_mutex.lock();
    m_can->Write(msg);//no replay
    m_mutex.unlock();
}

void TestWorker::Pro0_set_fan_ctrl(uint8_t addr, int pwm)
{
    can_message_t msg;
    msg.id = Pro0_gen_id(0x60,0xf1,addr,0x00,1);
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    uint16_t value[4] = {0x0000, 0, 0x55, 0};

    if(pwm < 0 )
    {
        pwm = 0;
    }
    if(pwm > 100)
    {
        pwm = 100;
    }
    msg.data[0] = 0x00;
    msg.data[1] = 0x00;
    msg.data[2] = 0x00;
    msg.data[3] = 0x00;

    msg.data[4] = 0x00;
    msg.data[5] = 0x55;
    msg.data[6] = 0x00;
    msg.data[7] = pwm;

    m_can->Write(msg);
}

void TestWorker::Pro1_set_fan_ctrl(uint8_t addr, int pwm)
{

}


// 解析报文函数
// 无下一帧报文时返回false
bool TestWorker::Pro0_parseData(can_message_t& msg, BMU_DATA_T& data) {

    Packet_Pro0_Typedef CanPacket;

    do {
        if (true == packet_unpack(&msg, &CanPacket)) {
            if (CanPacket.id.ProtoNo != BMSP_PROTNO) continue;  // 非BMU数据下一循环
            if (CanPacket.id.ErrType != BMSP_ERR_OK) continue;  // 有错误下一循环
            // 回应类型不对或BMU地址超范围均结束本次循环
            if (CanPacket.u8MsgType != BMSP_MSGTYPE_BYTE_GET_REPLY && CanPacket.u8MsgType != BMSP_MSGTYPE_BYTE_SET_REPLY &&
                CanPacket.u8MsgType != BMSP_MSGTYPE_BYTE_READ_REPLY) {
                continue;
            }

            if (CanPacket.id.SrcAddr >= SYS_MAX_BmuNum) continue;
            // qDebug() << "主动均衡" << CanPacket.u8MsgType << CanPacket.u16ValueType
            //          << CanPacket.u8Data[0]<< CanPacket.u8Data[1]<< CanPacket.u8Data[2]
            //          << CanPacket.u8Data[3]<< CanPacket.u8Data[4]<< CanPacket.u8Data[5];

            BMU_DATA_T* pBmuData = &data;
            uint16_t value_type = CanPacket.u16ValueType;
            switch (value_type) {
                case BMSP_VALUE_BUS_VOLT_POLE:  // 0x001总电压和极柱温度
                    pBmuData->Udc = pu8ToU16(&CanPacket.u8Data[0]) / 1000.0;
                    pBmuData->Tpole[0] = pu8ToI16(&CanPacket.u8Data[2]) / 10.0;
                    pBmuData->Tpole[1] = pu8ToI16(&CanPacket.u8Data[4]) / 10.0;
                    break;
                case BMSP_VALUE_TEMP1_3:  // 0x002电池包温度1-3
                case BMSP_VALUE_TEMP4_6:  // 0x003电池包温度4-6
                case BMSP_VALUE_TEMP7_9:  // 0x004电池包温度7-9
                case BMSP_VALUE_TEMP10_12:  // 0x005电池包温度10-12
                {
                    uint16_t offset_id = (value_type - BMSP_VALUE_TEMP1_3) * 3U;
                    uint16_t loop = MIN(SYS_MAX_BMU_PackTNum - offset_id, 3);
                    for (uint8_t i = 0; i < loop; i++) {
                        pBmuData->Tcell[i + offset_id] = pu8ToI16(&CanPacket.u8Data[2 * i]) / 10.0;
                    };
                } break;
                case BMSP_VALUE_BMU_OW_STATUS:  // 0x006断线状态和温升
                    pBmuData->Ubreak = pu8ToU16(&CanPacket.u8Data[0]);
                    pBmuData->Trise = pu8ToU16(&CanPacket.u8Data[2]) / 10.0;
                    pBmuData->TriseID = pu8ToU16(&CanPacket.u8Data[4]);
                    break;
                case BMSP_VALUE_V_CELL1_3:    // 0x007单体1-3电压
                case BMSP_VALUE_V_CELL4_6:    // 0x008单体4-6电压
                case BMSP_VALUE_V_CELL7_9:    // 0x009单体7-9电压
                case BMSP_VALUE_V_CELL10_12:  // 0x00A单体10-12电压
                case BMSP_VALUE_V_CELL13_15:  // 0x00B单体13-15电压
                case BMSP_VALUE_V_CELL16_18:  // 0x00C单体16-18电压/@SYS_MAX_BMU_CellNum
                {
                    uint16_t offset_id = (value_type - BMSP_VALUE_V_CELL1_3) * 3U;
                    uint16_t loop = MIN(SYS_MAX_BMU_CellNum - offset_id, 3);
                    for (uint8_t i = 0; i < loop; i++) {
                        if (i + offset_id >= SYS_MAX_BMU_CellNum) break;
                        pBmuData->Ucell[i + offset_id] = pu8ToU16(&CanPacket.u8Data[2 * i]) / 10000.0;
                    };
                } break;
                case BMSP_VALUE_CHG_CELL1_3:
                case BMSP_VALUE_CHG_CELL4_6:
                case BMSP_VALUE_CHG_CELL7_9:
                case BMSP_VALUE_CHG_CELL10_12:
                case BMSP_VALUE_CHG_CELL13_15:
                case BMSP_VALUE_CHG_CELL16_18: {
                    uint16_t offset_id = (value_type - BMSP_VALUE_CHG_CELL1_3) * 3U;
                    uint16_t loop = MIN(SYS_MAX_BMU_CellNum - offset_id, 3);
                    for (uint8_t i = 0; i < loop; i++) {
                        if (i + offset_id >= SYS_MAX_BMU_CellNum) break;
                        pBmuData->Echg[i + offset_id] = pu8ToU16(&CanPacket.u8Data[2 * i]);
                    };
                } break;
                case BMSP_VALUE_DISCHG_CELL1_3:
                case BMSP_VALUE_DISCHG_CELL4_6:
                case BMSP_VALUE_DISCHG_CELL7_9:
                case BMSP_VALUE_DISCHG_CELL10_12:
                case BMSP_VALUE_DISCHG_CELL13_15:
                case BMSP_VALUE_DISCHG_CELL16_18: {
                    uint16_t offset_id = (value_type - BMSP_VALUE_CHG_CELL1_3) * 3U;
                    uint16_t loop = MIN(SYS_MAX_BMU_CellNum - offset_id, 3);
                    for (uint8_t i = 0; i < loop; i++) {
                        if (i + offset_id >= SYS_MAX_BMU_CellNum) break;
                        pBmuData->Edischg[i + offset_id] = pu8ToU16(&CanPacket.u8Data[2 * i]);
                    };
                } break;

                case BMSP_VALUE_PTEMP_EXPEND:
                    msg_send("读取到 BMSP_VALUE_PTEMP_EXPEND");
                    print_frame(msg);
                    pBmuData->TpoleExFlag = true;
                    pBmuData->Tpole[2] = pu8ToI16(&CanPacket.u8Data[4]) / 10.0;
                    pBmuData->Tpole[3] = pu8ToI16(&CanPacket.u8Data[6]) / 10.0;
                    break;

                case BMSP_VALUE_BALANCE_STATUS:  // 0x101均衡状态
                    // BMU运行状态-均衡
                    pBmuData->BalanceMode = CanPacket.u8Data[0];
                    pBmuData->BalanceIset = int8_t(CanPacket.u8Data[1]);
                    pBmuData->BalanceNchg = CanPacket.u8Data[2];
                    pBmuData->BalanceNdischg = CanPacket.u8Data[3];
                    pBmuData->BalanceStatus = pu8ToU16(&CanPacket.u8Data[4]);
                    break;
                case BMSP_VALUE_BMU_VERSION:  // 0x102BMU软硬件版本
                    pBmuData->HardVer = pu8ToU16(&CanPacket.u8Data[0]);
                    pBmuData->SoftVer = ((uint32_t)pu8ToU16(&CanPacket.u8Data[2])) | ((uint32_t)pu8ToU16(&CanPacket.u8Data[4]) << 16);
                    break;
                case BMSP_VALUE_BMU_RUN_STATE:  // 0x103BMU运行状态
                    pBmuData->Err = pu8ToU16(&CanPacket.u8Data[0]);
                    pBmuData->Ubreak2 = pu8ToU16(&CanPacket.u8Data[2]);
                    pBmuData->Status = pu8ToU16(&CanPacket.u8Data[4]);
                    break;
                case 0x104:  // 均衡信息
                    pBmuData->BalanceIa = double(pu8ToI16(&CanPacket.u8Data[0])) / 1000.0;
                    pBmuData->Balance24 = pu8ToU16(&CanPacket.u8Data[2]) / 1000.0;
                    pBmuData->BalanceErr = pu8ToU16(&CanPacket.u8Data[4]);
                    // msg_send(tr("读到电流%1").arg(pBmuData->BalanceIa));
                    break;

                case BMSP_VALUE_FAN_FB:
                    pBmuData->u8Fan1Pwm = CanPacket.u8Data[0];
                    pBmuData->u8Fan2Pwm = CanPacket.u8Data[1];

                    pBmuData->u8Fan1Stat = CanPacket.u8Data[2];
                    pBmuData->u8Fan2Stat = CanPacket.u8Data[3];

                    pBmuData->u8Fan1Frq = CanPacket.u8Data[4];
                    pBmuData->u8Fan2Frq = CanPacket.u8Data[5];
                    break;

                case BMSP_VALUE_READ_ADDR_TRIGGER:  // 0xFE0 读指拨+地址
                    pBmuData->boma = pu8ToU16(&CanPacket.u8Data[0]);
                    pBmuData->addr = pu8ToU16(&CanPacket.u8Data[2]);
                    break;
                default:
                    break;
            }
        }
    } while (0);
    return CanPacket.id.CNT;
}

// 解析报文函数
// 无下一帧报文时返回false
bool TestWorker::Pro1_parseData(can_message_t& msg, BMU_DATA_T& data) {

    Packet_Pro1_Typedef CanPacket;
    uint8_t BmuOffsetAddr;  // BMU偏移地址
    do {
        if (true == packet_unpack(&msg, &CanPacket)) {
            if (CanPacket.idHeader != 25U
                &&CanPacket.idHeader != 24U) continue;  // 非A00数据下一循环
            // 回应类型不对或BMU地址超范围均结束本次循环

                    // 双CAN模式下,0-SYS_MAX_CANxBmuNum-1U为CAN1数据
                    //  SYS_MAX_CANxBmuNum为CAN2数据
                    // 单CAN
            if (CanPacket.idSrcAddr >= SYS_MAX_BmuNum) continue;
            BmuOffsetAddr = CanPacket.idSrcAddr;

            BMU_DATA_T* pBmuData = &data;
            uint16_t value_type = CanPacket.idMsgType;
            switch (value_type) {

                            // 0x00 总电压和极柱温度
                case BMSP_MSG_PACK_SUMMARY_INFO_1:
                    pBmuData->Udc = pu8ToU16(&CanPacket.u8Data[0]) / 100.0;
                    pBmuData->Tpole[0] = (pu8ToI16(&CanPacket.u8Data[2])-500) / 10.0;
                    pBmuData->Tpole[1] = (pu8ToI16(&CanPacket.u8Data[4])-500) / 10.0;
                    //qDebug()<<"收到A00总压";
                    break;

                            // 0x01 状态信息
                case BMSP_MSG_PACK_SUMMARY_INFO_2:
                    pBmuData->Status = pu8ToU16(&CanPacket.u8Data[0]);
                    pBmuData->Err = pu8ToU16(&CanPacket.u8Data[2]);

//                    msg_send(QString("收到状态数据： %1 %2 %3 %4")
//                                .arg(pu8ToU16(&CanPacket.u8Data[0]))
//                                .arg(pu8ToU16(&CanPacket.u8Data[2]))
//                                .arg(pu8ToU16(&CanPacket.u8Data[4]))
//                                .arg(pu8ToU16(&CanPacket.u8Data[6])));
                    break;

                case BMSP_MSG_PTEMP_EXPEND:
//                    msg_send("读取到 BMSP_MSG_PTEMP_EXPEND" );
                    print_frame(msg);
                    pBmuData->TpoleExFlag = true;
                    pBmuData->Tpole[2] = (pu8ToI16(&CanPacket.u8Data[0])-500) / 10.0;
                    pBmuData->Tpole[3] = (pu8ToI16(&CanPacket.u8Data[2])-500) / 10.0;
                    break;
                            // 0x0A-0x0B 通道电流
                case BMSP_MSG_BALANCE_SUMMARY_STATUS_3:
                    if(BMU_TYPE("BMU-KB16SA+(并充)"))
                    {
                        uint16_t offset_id = (value_type - BMSP_MSG_BALANCE_SUMMARY_STATUS_3) * 8U;
                        uint16_t loop = MIN(SYS_MAX_BMU_CellNum - offset_id, 8);
                        //qDebug()<<QString("收到A00通道电流 %1 - %2").arg(offset_id).arg(offset_id+8);

                        for (uint8_t i = 0; i < loop; i++) {
                            if (i + offset_id >= current_vol_num) break;
                            pBmuData->BalIchA00[i + offset_id] = double((CanPacket.u8Data[i] - 100)) / 10.0;
                        };
                    }
                    if(BMU_TYPE("BMU-KB52SA(液冷)"))
                    {
                        for (uint8_t i = 0; i < 4; i++) {
                            pBmuData->BalI52[i] = double((CanPacket.u8Data[i] - 100)) / 10.0;
                            //                  qDebug()<< i << pBmuData->BalI52[i];
                        };
                    }
                    break;

                case BMSP_MSG_BALANCE_SUMMARY_STATUS_4:
                    if(BMU_TYPE("BMU-KB16SA+(并充)"))
                    {
                        uint16_t offset_id = (value_type - BMSP_MSG_BALANCE_SUMMARY_STATUS_3) * 8U;
                        uint16_t loop = MIN(SYS_MAX_BMU_CellNum - offset_id, 8);
                        //qDebug()<<QString("收到A00通道电流 %1 - %2").arg(offset_id).arg(offset_id+8);

                        for (uint8_t i = 0; i < loop; i++) {
                            if (i + offset_id >= current_vol_num) break;
                            pBmuData->BalIchA00[i + offset_id] = double((CanPacket.u8Data[i] - 100)) / 10.0;
                            //                        qDebug()<< i+offset_id << pBmuData->BalIchA00[i + offset_id];
                        };
                    }
                    break;

                            // 0x28-0x2F电池包温度1-32
                case BMSP_MSG_TEMP1_4:
                case BMSP_MSG_TEMP5_8:
                case BMSP_MSG_TEMP9_12:
                case BMSP_MSG_TEMP13_16:
                case BMSP_MSG_TEMP17_20:
                case BMSP_MSG_TEMP21_24:
                case BMSP_MSG_TEMP25_28:
                case BMSP_MSG_TEMP29_32:
                {
                    uint16_t offset_id = (value_type - BMSP_MSG_TEMP1_4) * 4U;
                    uint16_t loop = MIN(SYS_MAX_BMU_PackTNum - offset_id, 4);
                    for (uint8_t i = 0; i < loop; i++) {
                        if (i + offset_id >= current_temp_num) break;
                        pBmuData->Tcell[i + offset_id] = (pu8ToI16(&CanPacket.u8Data[2 * i]) - 500) / 10.0;
                    };
                    //qDebug()<<QString("收到A00pack 温度 %1 - %2").arg(offset_id).arg(offset_id+4);
                }
                break;

                            // 0x41断线状态
                case BMSP_MSG_CELL_WIRE_STATUS:
                    pBmuData->Ubreak = 0;
                    pBmuData->Ubreak |= ((uint64_t)pu8ToU16(&CanPacket.u8Data[0])&0xff)<<0;
                    pBmuData->Ubreak |= ((uint64_t)pu8ToU16(&CanPacket.u8Data[2])&0xff)<<16;
                    pBmuData->Ubreak |= ((uint64_t)pu8ToU16(&CanPacket.u8Data[4])&0xff)<<32;
                    pBmuData->Ubreak |= ((uint64_t)pu8ToU16(&CanPacket.u8Data[6])&0x0f)<<48;
                    //qDebug()<<"收到断线状态";
                    break;

                case BMSP_MSG_SN_CODE:
                    pBmuData->SN[0] = pu8ToU16(&CanPacket.u8Data[0]);
                    pBmuData->SN[1] = pu8ToU16(&CanPacket.u8Data[2]);
                    pBmuData->SN[2] = pu8ToU16(&CanPacket.u8Data[4]);
                    pBmuData->SN[3] = pu8ToU16(&CanPacket.u8Data[6]);
                    break;
                // 0x10-0x1f电池包电压1-64
                case BMSP_MSG_V_CELL1_4:
                case BMSP_MSG_V_CELL5_8:
                case BMSP_MSG_V_CELL9_12:
                case BMSP_MSG_V_CELL13_16:
                case BMSP_MSG_V_CELL17_20:
                case BMSP_MSG_V_CELL21_24:
                case BMSP_MSG_V_CELL25_28:
                case BMSP_MSG_V_CELL29_32:
                case BMSP_MSG_V_CELL33_36:
                case BMSP_MSG_V_CELL37_40:
                case BMSP_MSG_V_CELL41_44:
                case BMSP_MSG_V_CELL45_48:
                case BMSP_MSG_V_CELL49_52:
                case BMSP_MSG_V_CELL53_56:
                case BMSP_MSG_V_CELL57_60:
                case BMSP_MSG_V_CELL61_64:
                {
                    uint16_t offset_id = (value_type - BMSP_MSG_V_CELL1_4) * 4U;
                    uint16_t loop = MIN(SYS_MAX_BMU_CellNum - offset_id, 4);
                    for (uint8_t i = 0; i < loop; i++) {
                        if (i + offset_id >= current_vol_num) break;
                        pBmuData->Ucell[i + offset_id] = pu8ToU16(&CanPacket.u8Data[2 * i]) / 1000.0;
                    };
                    //qDebug()<<QString("收到A00pack 电压 %1 - %2").arg(offset_id).arg(offset_id+4);
                }
                break;

                case 0xA0:
                case 0xA1:
                case 0xA2:
                case 0xA3:
                case 0xA4:
                case 0xA5:
                case 0xA6:
                case 0xA7:
                case 0xA8:
                case 0xA9:
                case 0xAA:
                case 0xAB:
                case 0xAC:
                case 0xAD:
                case 0xAE:
                case 0xAF:{
                    uint16_t offset_id = (value_type - 0xA0) * 4U;
                    uint16_t loop = MIN(SYS_MAX_BMU_CellNum - offset_id, 4);
                    for (uint8_t i = 0; i < loop; i++) {
                        if (i + offset_id >= SYS_MAX_BMU_CellNum) break;
                        pBmuData->voltCali[i + offset_id] = pu8ToU16(&CanPacket.u8Data[2 * i]) / 10000.0;
                        if(fabs(pBmuData->voltCali[i + offset_id] - 1) >= 0.5)
                        {
                            pBmuData->voltCali[i + offset_id] = 0;
                        }
                    };

                }break;
            }
        }
    } while (0);
    return CanPacket.idNext;
}


std::vector<uint16_t> TestWorker::Pro0_get_u16_value(uint8_t addr, uint16_t type) {
    std::vector<uint16_t> value;
    value.clear();
    can_message_t msg;
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;

    m_mutex.lock();
    if(BMU_TYPE("BMU-KB16SA+(并充)")||BMU_TYPE("BMU-KB52SA(液冷)")){
        //不支持
    }else{
        uint16_t command = (BMSP_MSGTYPE_BYTE_READ << 12) | (type & 0xFFF);

        msg.id = Pro0_gen_request(addr, 1);

        memset(msg.data, 0, msg.dlc);
        msg.data[0] = (command >> 8) & 0xFF;
        msg.data[1] = command & 0xFF;


        if (m_can->Write(msg) == STATUS_OK) {
            do {
                if (m_can->Read(msg, 500) == 1) {
                    Packet_Pro0_Typedef CanPacket;
                    packet_unpack(&msg, &CanPacket);
                    if (CanPacket.u16ValueType == (type & 0xFFF)) {
                        value.push_back(pu8ToU16(&CanPacket.u8Data[0]));
                        value.push_back(pu8ToU16(&CanPacket.u8Data[2]));
                        value.push_back(pu8ToU16(&CanPacket.u8Data[4]));
                    }
                }
                if (m_can->GetBufferLen() > 0) continue;
                break;  // 处理完毕退出循环
            } while (true);
        }
    }

    m_mutex.unlock();
    return value;
}

std::vector<uint16_t> TestWorker::Pro1_get_u16_value(uint8_t addr, uint16_t type) {
    std::vector<uint16_t> value;
    value.clear();
    can_message_t msg;
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;

    m_mutex.lock();
    if(BMU_TYPE("BMU-KB16SA+(并充)")||BMU_TYPE("BMU-KB52SA(液冷)")){
        if(type == BMSP_VALUE_VOLTAGE_NUM)
        {
            msg.id = Pro1_gen_id(0xd0,0xf1,addr,0x00,0x01);//D0指令，A1读信息
            memset(msg.data, 0, msg.dlc);
            msg.data[0] = 0xA1;
            msg.data[3] = 0x02;
            if (m_can->Write(msg) == STATUS_OK) {
                do {
                    if (m_can->Read(msg, 500) == 1) {
                        Packet_Pro1_Typedef CanPacket;
                        packet_unpack(&msg, &CanPacket);
                        if (CanPacket.idMsgType == (BMSP_MSG_CELL_SUMMARY_INFO)) {
                            value.push_back(CanPacket.u8Data[6]);
                        }
                    }
                    if (m_can->GetBufferLen() > 0) continue;
                    break;  // 处理完毕退出循环
                } while (true);
            }
        }
        else if(type == BMSP_VALUE_TEMP_NUM)
        {
            msg.id = Pro1_gen_id(0xd0,0xf1,addr,0x00,0x01);//D0指令，A1读信息
            memset(msg.data, 0, msg.dlc);
            msg.data[0] = 0xA1;
            msg.data[3] = 0x04;
            if (m_can->Write(msg) == STATUS_OK) {
                do {
                    if (m_can->Read(msg, 500) == 1) {
                        Packet_Pro1_Typedef CanPacket;
                        packet_unpack(&msg, &CanPacket);
                        if (CanPacket.idMsgType == (BMSP_MSG_TEMP_SUMMARY_INFO)) {
                            value.push_back(CanPacket.u8Data[6]);
                        }
                    }
                    if (m_can->GetBufferLen() > 0) continue;
                    break;  // 处理完毕退出循环
                } while (true);
            }
        }
        else
        {
           //其他内容不支持
        }
    }
    m_mutex.unlock();
    return value;
}

void TestWorker::Pro0_set_u16_value(uint8_t addr, uint16_t type, std::vector<uint16_t> cmd, bool ptp) {

    if(BMU_TYPE("BMU-KB16SA+(并充)")||BMU_TYPE("BMU-KB52SA(液冷)")){
        return;//不支持
    }
    std::vector<uint16_t> value;
    value.clear();
    uint16_t command = (BMSP_MSGTYPE_BIT_GET << 12) | (type & 0xFFF);
    can_message_t msg;
    msg.id = Pro0_gen_request(addr, ptp);
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);
    msg.data[0] = (command >> 8) & 0xFF;
    msg.data[1] = command & 0xFF;
    msg.data[2] = (cmd.at(0) >> 8) & 0xFF;
    msg.data[3] = cmd.at(0) & 0xFF;
    msg.data[4] = (cmd.at(1) >> 8) & 0xFF;
    msg.data[5] = cmd.at(1) & 0xFF;
    msg.data[6] = (cmd.at(2) >> 8) & 0xFF;
    msg.data[7] = cmd.at(2) & 0xFF;
    m_mutex.lock();
    if (m_can->Write(msg) == STATUS_OK) {
        do {
            if (m_can->Read(msg, 500) == 1) {
                Packet_Pro0_Typedef CanPacket;
                packet_unpack(&msg, &CanPacket);
                if (CanPacket.u16ValueType == (type & 0xFFF)) {
                    value.push_back(pu8ToU16(&CanPacket.u8Data[0]));
                    value.push_back(pu8ToU16(&CanPacket.u8Data[2]));
                    value.push_back(pu8ToU16(&CanPacket.u8Data[4]));
                }
            }
            if (m_can->GetBufferLen() > 0) continue;
            break;  // 处理完毕退出循环
        } while (true);
    }
    m_mutex.unlock();

}

void TestWorker::Pro1_set_u16_value(uint8_t addr, uint16_t type, std::vector<uint16_t> cmd, bool ptp) {
    if(BMU_TYPE("BMU-KB16SA+(并充)")||BMU_TYPE("BMU-KB52SA(液冷)")){
        std::vector<uint16_t> value;
        value.clear();
        can_message_t msg;
        msg.id = Pro1_gen_id(type,0xf1,addr,0x00,ptp);
        msg.dlc = 8;
        msg.RTR = 0;
        msg.IDE = 1;
        memset(msg.data, 0, msg.dlc);
        msg.data[0] = (cmd.at(0) >> 8) & 0xFF;
        msg.data[1] = cmd.at(0) & 0xFF;
        msg.data[2] = (cmd.at(1) >> 8) & 0xFF;
        msg.data[3] = cmd.at(1) & 0xFF;
        msg.data[4] = (cmd.at(2) >> 8) & 0xFF;
        msg.data[5] = cmd.at(2) & 0xFF;
        msg.data[6] = (cmd.at(3) >> 8) & 0xFF;
        msg.data[7] = cmd.at(3) & 0xFF;
        m_mutex.lock();
//        print_frame(msg);
        if (m_can->Write(msg) == STATUS_OK) {
            do {
                if (m_can->Read(msg, 500) == 1) {
                    Packet_Pro1_Typedef CanPacket;
                    packet_unpack(&msg, &CanPacket);
                    if (CanPacket.idMsgType == (type & 0xFF)) {
                        value.push_back(pu8ToU16(&CanPacket.u8Data[0]));
                        value.push_back(pu8ToU16(&CanPacket.u8Data[2]));
                        value.push_back(pu8ToU16(&CanPacket.u8Data[4]));
                        value.push_back(pu8ToU16(&CanPacket.u8Data[6]));
                    }
                }
                if (m_can->GetBufferLen() > 0) continue;
                break;  // 处理完毕退出循环
            } while (true);
        }

        m_mutex.unlock();
    }
}


//-----------------------------------------------------------------------------------------
//-------------------------------------------通配方法---------------------------------------
//-----------------------------------------------------------------------------------------
//获取所有地址
int TestWorker::get_all_addr(std::vector<board_addr>& addrs) {

    qDebug()<<"get all Addr";
    addrs.clear();
    can_message_t msg;


    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);



    //如果不用模拟电池，需要额外读取标准板
    if(!cfg.test.batSimEn){
        msg.id = Pro0_gen_request(0, 0);
        msg.data[0] = 0x3F;
        msg.data[1] = 0xE0;
        m_mutex.lock();
        if (m_can->Write(msg) == STATUS_OK) {
            do {
                // 读数据，直到失败才返回
                QElapsedTimer t;
                t.start();
                if (m_can->Read(msg, 500) == 1) {
                    Packet_Pro0_Typedef CanPacket;
                    packet_unpack(&msg, &CanPacket);
                    if (CanPacket.u16ValueType == BMSP_VALUE_READ_ADDR_TRIGGER) {
                        board_addr addr;
                        addr.boma = pu8ToU16(&CanPacket.u8Data[0]);
                        addr.addr = pu8ToU16(&CanPacket.u8Data[2]);
                        addrs.push_back(addr);
                    }
                    continue;
                }
                qDebug() << "read stander cost：" << t.elapsed();
                break;
            } while (true);
        }
        m_mutex.unlock();
    }

    //读取待测板
    if(BMU_TYPE("BMU-KB16SA+(并充)")||BMU_TYPE("BMU-KB52SA(液冷)")){
        msg.id = Pro1_gen_id(0xfe,0xf1,0xff,0x00,0x00);//fe指令，读拨码
        memset(msg.data, 0, msg.dlc);
        msg.data[0] = BMSP_CMD_GET_CAN_ADDR;
        m_mutex.lock();
        if (m_can->Write(msg) == STATUS_OK) {
            do {
                // 读数据，直到失败才返回
                QElapsedTimer t;
                t.start();
                if (m_can->Read(msg, 500) == 1) {
                    Packet_Pro1_Typedef CanPacket;
                    packet_unpack(&msg, &CanPacket);
                    if (CanPacket.idMsgType == BMSP_MSG_BMU_ADDR_CMD) {
                        board_addr addr;
                        addr.boma = CanPacket.u8Data[0];
                        addr.addr = CanPacket.u8Data[1];
                        addrs.push_back(addr);
                    }
                    continue;
                }
                qDebug() << "read test cost：" << t.elapsed();
                break;
            } while (true);
        }
        m_mutex.unlock();

    }else if(BMU_TYPE("BMU-KB16SA(MOS矩阵主动均衡)")){
        msg.id = Pro0_gen_request(0, 0);
        memset(msg.data, 0, msg.dlc);
        msg.data[0] = 0x3F;
        msg.data[1] = 0xE0;
        qDebug() << "->get all addr";
        m_mutex.lock();
        if (m_can->Write(msg) == STATUS_OK) {
            do {
                // 读数据，直到失败才返回
                QElapsedTimer t;
                t.start();
                if (m_can->Read(msg, 500) == 1) {
                    Packet_Pro0_Typedef CanPacket;
                    packet_unpack(&msg, &CanPacket);
                    if (CanPacket.u16ValueType == BMSP_VALUE_READ_ADDR_TRIGGER) {
                        board_addr addr;
                        addr.boma = pu8ToU16(&CanPacket.u8Data[0]);
                        addr.addr = pu8ToU16(&CanPacket.u8Data[2]);
                        addrs.push_back(addr);
                    }

                    continue;
                }
                qDebug() << "read cost：" << t.elapsed();
                break;
            } while (true);
        }
        m_mutex.unlock();
    }


    //去掉重复的部分
    std::sort(addrs.begin(), addrs.end(),
              [](const board_addr& a, const board_addr& b) {
        return std::tie(a.boma, a.addr) < std::tie(b.boma, b.addr);
    });

    auto last = std::unique(addrs.begin(), addrs.end(), [](const board_addr& a, const board_addr& b) {
        return (a.boma == b.boma) && (a.addr == b.addr);
    });

    addrs.erase(last, addrs.end());

    return 0;
}

//获取目标板 版本号字串
QString TestWorker::get_version(uint8_t addr) {
    QString version;

    can_message_t msg;
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    msg.id = Pro0_gen_request(addr, 1);
    memset(msg.data, 0, msg.dlc);

    m_mutex.lock();
    if(BMU_TYPE("BMU-KB16SA+(并充)")||BMU_TYPE("BMU-KB52SA(液冷)")){
        msg.id = Pro1_gen_id(0xd0,0xf1,addr,0x00,0x01);//D0指令，A1读信息
        memset(msg.data, 0, msg.dlc);
        msg.data[0] = 0xA1;
        msg.data[3] = 0x10;
        if (m_can->Write(msg) == STATUS_OK) {
            do {
                // 读数据，直到失败才返回
                if (m_can->Read(msg, 500) == 1) {
                    Packet_Pro1_Typedef CanPacket;
                    packet_unpack(&msg, &CanPacket);
                    if (CanPacket.idMsgType == BMSP_MSG_BMU_VERSION) {

                        QString bighv   = QString("%1").arg(CanPacket.u8Data[0]-10+"A");
                        QString smallhv = QString::number(CanPacket.u8Data[1], 10).rightJustified(2, '0');
                        QString bigpv   = QString::number(CanPacket.u8Data[2], 10).rightJustified(2, '0');
                        QString smallpv = QString::number(CanPacket.u8Data[3], 10).rightJustified(2, '0');
                        QString bigsv   = QString::number(CanPacket.u8Data[4], 10).rightJustified(2, '0');
                        QString smallsv = QString::number(CanPacket.u8Data[5], 10).rightJustified(2, '0');

                        version = bighv + smallhv + "." + bigpv + "." + smallpv + "." + bigsv + "." + smallsv;
                    }
                }
                if (m_can->GetBufferLen() > 0) continue;
                break;  // 处理完毕退出循环
            } while (1);
        }
    }else{
        uint16_t command = (BMSP_MSGTYPE_BYTE_READ << 12) | BMSP_VALUE_BMU_VERSION;
        msg.id = Pro0_gen_request(addr, 1);
        memset(msg.data, 0, msg.dlc);
        msg.data[0] = (command >> 8) & 0xFF;
        msg.data[1] = command & 0xFF;
        if (m_can->Write(msg) == STATUS_OK) {
            do {
                // 读数据，直到失败才返回
                if (m_can->Read(msg, 500) == 1) {
                    Packet_Pro0_Typedef CanPacket;
                    packet_unpack(&msg, &CanPacket);
                    if (CanPacket.u16ValueType == BMSP_VALUE_BMU_VERSION) {

                        QString bigpv = QString::number(CanPacket.u8Data[2], 10).rightJustified(2, '0');
                        QString smallpv = QString::number(CanPacket.u8Data[3], 10).rightJustified(2, '0');
                        QString bigsv = QString::number(CanPacket.u8Data[4], 10).rightJustified(2, '0');
                        QString smallsv = QString::number(CanPacket.u8Data[5], 10).rightJustified(2, '0');

                        version = bigpv + "." + smallpv + "." + bigsv + "." + smallsv;
                    }
                }
                if (m_can->GetBufferLen() > 0) continue;
                break;  // 处理完毕退出循环
            } while (1);
        }
    }

    m_mutex.unlock();
    return version;
}

//清除故障并启动均衡
void TestWorker::set_bal_start(uint8_t addr, uint8_t mode, uint8_t ch , uint8_t dir){
    if(BMU_TYPE("BMU-KB16SA(MOS矩阵主动均衡)")){
        Pro0_set_bal_mode(addr,mode,ch,dir);
    }
}
void TestWorker::set_bal_start(uint8_t addr, uint8_t mode, uint16_t chBit){
    if(BMU_TYPE("BMU-KB16SA+(并充)")){
        Pro1_set_bal_mode(addr,mode,chBit);
    }
}
void TestWorker::set_bal_start(uint8_t addr, uint16_t mode, bmu52BalIdx_T idxT, bmu52Baldrc_T drcT){
    if(BMU_TYPE("BMU-KB52SA(液冷)")){
        Pro2_set_bal_mode(addr,mode,idxT,drcT);
    }
}

//通用停止均衡指令
void TestWorker::set_bal_stop(){
    if(BMU_TYPE("BMU3.0")){

    }else if(BMU_TYPE("BMU-KB16SA(MOS矩阵主动均衡)")){
        Pro0_set_bal_mode(0x00,MODE_STOP,0,0);
    }else if(BMU_TYPE("BMU-KB16SA+(并充)")){
        Pro1_set_bal_mode(0x00,MODE_STOP,0);
    }else if(BMU_TYPE("BMU-KB52SA(液冷)")){
        bmu52BalIdx_T idX_t = {{0}};
        bmu52Baldrc_T drX_t = {{0}};
        Pro2_set_bal_mode(0x00,MODE_STOP,idX_t,drX_t);
    }
}

//通用休眠命令
void TestWorker::set_afe_sleep(uint8_t addr, bool flg){
    uint16_t u16Op;
    if(flg){
        u16Op = 0xAA55;
    }else{
        u16Op = 0xAA00;
    }

    if(BMU_TYPE("BMU3.0")){

    }else if(BMU_TYPE("BMU-KB16SA(MOS矩阵主动均衡)")){
        std::vector<uint16_t> cmd;
        cmd.clear();
        cmd.push_back(uint16_t(u16Op));
        cmd.push_back(uint16_t(0));
        cmd.push_back(uint16_t(0));
        Pro0_set_u16_value(addr, 0x204, cmd, 1);
    }else if(BMU_TYPE("BMU-KB16SA+(并充)")||BMU_TYPE("BMU-KB52SA(液冷)")){
        std::vector<uint16_t> cmd;
        cmd.clear();
        cmd.push_back((uint16_t)(0xA200|uint8_t(u16Op>>8)));
        cmd.push_back((uint16_t)(((u16Op&0xFF)<<8)));
        cmd.push_back((uint16_t)(0x0000));
        cmd.push_back((uint16_t)(0x0000));
        Pro1_set_u16_value(addr, 0xD0, cmd, 0);
//        Debug "sleep"
//        Debug >>  "18D0F1FF:A2 AA 55 00 00 00 00 00 "
//        Debug "wakeUp"
//        Debug >>  "18D0F1FF:A2 55 AA 00 00 00 00 00 "
    }
}

void TestWorker::set_bmu_reset(uint8_t addr)
{
    uint16_t u16Op= 0xAA55;

    msg_send("发送重启bmu指令");

    if(BMU_TYPE("BMU3.0")){

    }else if(BMU_TYPE("BMU-KB16SA(MOS矩阵主动均衡)")){
        std::vector<uint16_t> cmd;
        cmd.clear();
        cmd.push_back(uint16_t(u16Op));
        cmd.push_back(uint16_t(0));
        cmd.push_back(uint16_t(0));
        Pro0_set_u16_value(addr, 0x205, cmd, 1);
    }else if(BMU_TYPE("BMU-KB16SA+(并充)")||BMU_TYPE("BMU-KB52SA(液冷)")){
        std::vector<uint16_t> cmd;
        cmd.clear();
        cmd.push_back((uint16_t)(0xA300|uint8_t(u16Op>>8)));
        cmd.push_back((uint16_t)(((u16Op&0xFF)<<8)));
        cmd.push_back((uint16_t)(0x0000));
        cmd.push_back((uint16_t)(0x0000));
        Pro1_set_u16_value(addr, 0xD0, cmd, 0);

    }
}

//读取所有数据
bool TestWorker::read_bmu_all_data(uint8_t addr, BMU_DATA_T& data) {
    bool ok = false;

    can_message_t msg;

    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);

    m_mutex.lock();

            //(&test_data == &data)这个条件是用来判断读取的数据是否为标准板
            //标准板一定是Pro0的板子
            //并充液冷不使用模拟电池时，这里需要判断一下，避免用错了协议
    if((BMU_TYPE("BMU-KB16SA+(并充)")||BMU_TYPE("BMU-KB52SA(液冷)"))
        && (&test_data == &data)){
        // msg_send("Pro1--读数据");
        msg.id = Pro1_gen_id(0xd0,0xf1,addr,0x00,0x01);//D0指令，A1读信息
        memset(msg.data, 0, msg.dlc);
        msg.data[0] = 0xA1;
        msg.data[3] = 0x2f;
        msg.data[4] = 0x0f;
        msg.data[7] = 0x10;
        if (m_can->Write(msg) == STATUS_OK) {
            do {
                if (m_can->Read(msg, 500) == 1) {
                    ok = true;
                    if (Pro1_parseData(msg, data)) {
                        continue;
                    }
                }
                if (m_can->GetBufferLen() > 0) continue;
                break;
            } while (true);
        }

    }else{
        // msg_send("Pro0--读数据");
        // qDebug()<<"Pro0--读数据";
        uint16_t command = (BMSP_MSGTYPE_BYTE_GET << 12) | (BMSP_VALUE_BATT_CURR & 0xFFF);
        msg.id = Pro0_gen_request(addr, 1);
        msg.data[0] = command >> 8;
        msg.data[1] = command & 0xFF;

        if (m_can->Write(msg) == STATUS_OK) {
            do {
                if (m_can->Read(msg, 500) == 1) {
                    ok = true;
                    if (Pro0_parseData(msg, data)) {
                        continue;
                    }
                }
                if (m_can->GetBufferLen() > 0) continue;
                break;
            } while (true);
        }

    }

    m_mutex.unlock();
    return ok;
}

bool TestWorker::read_bmu_only_bal_current(uint8_t addr, BMU_DATA_T &data)
{
    bool ok = false;

    can_message_t msg;

    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);

    m_mutex.lock();

            //(&test_data == &data)这个条件是用来判断读取的数据是否为标准板
            //标准板一定是Pro0的板子
            //并充液冷不使用模拟电池时，这里需要判断一下，避免用错了协议
    if((BMU_TYPE("BMU-KB16SA+(并充)")||BMU_TYPE("BMU-KB52SA(液冷)"))
        && (&test_data == &data)){
        // msg_send("Pro1--读数据");
        msg.id = Pro1_gen_id(0xd0,0xf1,addr,0x00,0x01);//D0指令，A1读信息
        memset(msg.data, 0, msg.dlc);
        msg.data[0] = 0xA1;
        msg.data[3] = 0x08;
        msg.data[4] = 0x00;
        msg.data[7] = 0x00;
        if (m_can->Write(msg) == STATUS_OK) {
            do {
                if (m_can->Read(msg, 500) == 1) {
                    ok = true;
                    if (Pro1_parseData(msg, data)) {
                        continue;
                    }
                }
                if (m_can->GetBufferLen() > 0) continue;
                break;
            } while (true);
        }

    }else{
        // msg_send("Pro0--读数据");
        // qDebug()<<"Pro0--读数据";
        uint16_t command = (BMSP_MSGTYPE_BYTE_GET << 12) | (BMSP_VALUE_BATT_CURR & 0xFFF);
        msg.id = Pro0_gen_request(addr, 1);
        msg.data[0] = command >> 8;
        msg.data[1] = command & 0xFF;

        if (m_can->Write(msg) == STATUS_OK) {
            do {
                if (m_can->Read(msg, 500) == 1) {
                    ok = true;
                    if (Pro0_parseData(msg, data)) {
                        continue;
                    }
                }
                if (m_can->GetBufferLen() > 0) continue;
                break;
            } while (true);
        }

    }

    m_mutex.unlock();
    return ok;
}


bool TestWorker::read_bmu_only_sn(uint8_t addr, BMU_DATA_T &data)
{
    bool ok = false;

    can_message_t msg;

    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);

    m_mutex.lock();

            //(&test_data == &data)这个条件是用来判断读取的数据是否为标准板
            //标准板一定是Pro0的板子
            //并充液冷不使用模拟电池时，这里需要判断一下，避免用错了协议
    if((BMU_TYPE("BMU-KB16SA+(并充)")||BMU_TYPE("BMU-KB52SA(液冷)"))
        && (&test_data == &data)){
        // msg_send("Pro1--读数据");
        msg.id = Pro1_gen_id(0xd0,0xf1,addr,0x00,0x01);//D0指令，A1读信息
        memset(msg.data, 0, msg.dlc);
        msg.data[0] = 0xA1;
        msg.data[3] = 0x20;
        msg.data[4] = 0x00;
        msg.data[7] = 0x00;
        if (m_can->Write(msg) == STATUS_OK) {
            do {
                if (m_can->Read(msg, 500) == 1) {
                    ok = true;
                    if (Pro1_parseData(msg, data)) {
                        continue;
                    }
                }
                if (m_can->GetBufferLen() > 0) continue;
                break;
            } while (true);
        }

    }else{
        // msg_send("Pro0--读数据");
        // qDebug()<<"Pro0--读数据";
        uint16_t command = (BMSP_MSGTYPE_BYTE_GET << 12) | (BMSP_VALUE_BATT_CURR & 0xFFF);
        msg.id = Pro0_gen_request(addr, 1);
        msg.data[0] = command >> 8;
        msg.data[1] = command & 0xFF;

        if (m_can->Write(msg) == STATUS_OK) {
            do {
                if (m_can->Read(msg, 500) == 1) {
                    ok = true;
                    if (Pro0_parseData(msg, data)) {
                        continue;
                    }
                }
                if (m_can->GetBufferLen() > 0) continue;
                break;
            } while (true);
        }

    }

    m_mutex.unlock();
    return ok;
}

//校准所有单体电压
bool TestWorker::set_cell_volt_calibration(uint8_t addr, double tarVolt)
{
    if(BMU_TYPE("BMU-KB16SA+(并充)")||BMU_TYPE("BMU-KB52SA(液冷)")){
        return Pro1_cell_volt_calibration(addr, tarVolt);
    }else{
        return Pro0_cell_volt_calibration(addr, tarVolt);
    }
}





bool TestWorker::get_volt_temp_num()
{
    bool success = true;
    if(BMU_TYPE("BMU-KB16SA+(并充)")||BMU_TYPE("BMU-KB52SA(液冷)"))
    {
        if(BMU_TYPE("BMU-KB52SA(液冷)")){
            std::vector<uint16_t> cmd;
            cmd.clear();
            cmd.push_back((uint16_t)(0xC901));
            cmd.push_back((uint16_t)(0x3400));
            cmd.push_back((uint16_t)(0x0000));
            cmd.push_back((uint16_t)(0x0000));
            Pro1_set_u16_value(current_addr,0xD0,cmd,1);
        }
        std::vector<uint16_t> values = Pro1_get_u16_value(current_addr, BMSP_VALUE_VOLTAGE_NUM);
        if (values.size() > 0) {
            current_vol_num = values.at(0);            
        } else {
            success = false;
        }
        values.clear();
        values = Pro1_get_u16_value(current_addr, BMSP_VALUE_TEMP_NUM);
        if (values.size() > 0) {
            current_temp_num = values.at(0);
        } else {
            success = false;
        }
    }
    else
    {
        std::vector<uint16_t> values = Pro0_get_u16_value(current_addr, 0x20A);
        if (values.size() > 0) {
            current_vol_num = values.at(0);
            current_temp_num = values.at(1);
        } else {
            success = false;
        }
    }
    return success;

}

void TestWorker::io_test_ctrl(uint8_t addr,bool mode, bool ptp){
    if(BMU_TYPE("BMU3.0")){

    }else if(BMU_TYPE("BMU-KB16SA(MOS矩阵主动均衡)")){
        Pro0_io_test_ctrl(addr,mode,ptp);
    }else if(BMU_TYPE("BMU-KB16SA+(并充)")){
        Pro1_io_test_ctrl(addr,mode,ptp);
    }else if(BMU_TYPE("BMU-KB52SA(液冷)")){
        Pro2_io_test_ctrl(addr,mode,ptp);
    }
}

