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
#include "JLink_Driver.h"
#include "mustache.h"
#include "myhelper.h"
#include "FirmwareManager.h"
#include <QRandomGenerator>



TestWorker::TestWorker(QObject* parent) {
    Q_UNUSED(parent)
    m_can = new ECanClass();
    batSim = new Bat_Simulator;
    batSimRequire = false;
//    sn_check("B03030060 25010CC 25071000094    ");
}
TestWorker::~TestWorker() {
    qDebug()<<"~TestWorker entry";
    if (m_can) delete m_can;
    m_can = nullptr;
    disconnect_bat_sim();
    if (batSim) delete batSim;
    batSim = nullptr;
    qDebug()<<"~TestWorker leave";
}



QByteArray TestWorker::sn_check(QString sn) {
    QByteArray sn_decode;

    QString verCode;
    QString dateCode;

    if(sn.length() < 20)
    { // 最小长度验证
        return sn_decode;
    }


    //输入格式
    QRegularExpression  r1(QString("^B(\\d{8}) ?(\\d{11}) *?$"));                   //B03020096 24030600091 或 B0302009624030600091
    QRegularExpression  r2(QString("^B(\\d{8}) ([A-Z0-9]{8}) (\\d{11}) *?$"));      //B03020104 S25010CC 25060601781
    QRegularExpression  r3(QString("^B[0-9](\\d{8}) ([A-Z0-9]{7}) (\\d{11}) *?$")); //B402020003 7154700 25082800073
    QRegularExpression  r4(QString("^B(\\d{8}) ([A-Z0-9]{7}) (\\d{11}) *?$"));      //B03030060 25010CC 25071000094
    QRegularExpressionMatch match1 = r1.match(sn);
    QRegularExpressionMatch match2 = r2.match(sn);
    QRegularExpressionMatch match3 = r3.match(sn);
    QRegularExpressionMatch match4 = r4.match(sn);

    if(match1.hasMatch())
    {
        verCode  = match1.captured(1);
        dateCode = match1.captured(2);
    }
    else if(match2.hasMatch())
    {
        verCode  = match2.captured(1);
        dateCode = match2.captured(3);
    }
    else if(match3.hasMatch())
    {
        verCode  = match3.captured(1);
        dateCode = match3.captured(3);
    }
    else if(match4.hasMatch())
    {
        verCode  = match4.captured(1);
        dateCode = match4.captured(3);
    }
    else
    {
        return sn_decode;
    }

    qDebug() << "verCode" << verCode.length() << "dateCode" << dateCode.length(); // 8 + 11

    //4bits大版本号 - 1bytes小版本号 - 4bits编码大类 - 2bytes流水编号
    int ver = 0xB0000000;
    ver |= verCode.midRef(0,2).toInt()<<20;
    ver |= verCode.midRef(3,1).toInt()<<16;
    ver |= verCode.midRef(4,4).toInt(nullptr, 16);
    sn_decode.append(char(ver>>24));
    sn_decode.append(char(ver>>16));
    sn_decode.append(char(ver>>8));
    sn_decode.append(char(ver>>0));

    int year = dateCode.midRef(1, 1).toInt(nullptr, 16);
    int month = dateCode.midRef(3, 1).toInt(nullptr, 16);
    int day = dateCode.midRef(4, 2).toInt();
    int count = dateCode.midRef(6, 5).toInt();
    if (year >= 0xA) {
        year = 0xA;
    }
    sn_decode.append(char((year << 4) | (month & 0xF)));
    sn_decode.append(char(day));
    sn_decode.append(char(count >> 8));
    sn_decode.append(char(count));

    qDebug() << sn_decode.toHex();

    if (sn_decode.length() != 8)
    {
        sn_decode.clear();
    }
    return sn_decode;
}


void TestWorker::slotInit(QString serial_no)
{
    frmSettings::load_config(cfg);

    memset(&test_data, 0, sizeof(BMU_DATA_T));
    clear_report();
    timecost.start();
    this->sn = serial_no;
    sn_code = sn_check(serial_no);
    if (sn_code.length() == 0) {
        // 序列号警告
        is_error = 1;
        if (is_error) {
            if (cfg.test.snTips) {
                emit showMsg(0, tr("序列号不合格！"));
            } else {
                is_error = 0;
            }
        }
    } else {
        is_error = 0;
    }
    qDebug() << "条码：" << serial_no << ",序列号:" << sn_code.toHex();

    //版本限定
    if(BMU_TYPE("BMU-KB52SA(液冷)")&&(!cfg.test.batSimEn)){
        emit showMsg(0, tr("当前版本液冷测试仅支持模拟电池，请启用模拟电池"));
        is_error = 1;
    }

    if (open_can() < 0) {
        is_error = 1;
        emit showMsg(0, tr("CAN 接口打开失败！请检查。"));
    }

    while (m_can->GetBufferLen()) {
        qDebug() << "clear...";
        can_message_t msg;
        m_can->Read(msg, 1);
    }

    if (BMU_TYPE("BMU-KB16SA(MOS矩阵主动均衡)")) {
            if(cfg.test.fbFanEn)
            {
                Pro0_set_fan_ctrl(current_boma,0);
            }
    }
    emit done(T_INIT, is_error);
}


void TestWorker::slotAIcheck() {



    if(cfg.test.batSimEn&&batSimRequire){
        msg_send(tr("当前在模拟电池环境下测试。"),MSG_OK);
        if(connect_bat_sim()!= BatSim_Err::BatSim_Err_OK){
            is_error = 1;
            // 输出
            emit done(T_EXIT, is_error);
            return;
        }
    }

    //----------采样芯片静态功耗会用的变量---------------
    double batCurrForSP[64];
    //----------------------------------------

    //----------模拟量测试用到的变量----------------
    QList<double> testTarVoltList;
    double stdVolt = double(batSim->voltSet)/1000;
    double testVolt[2] = {3.0,3.6};
    double diff = 0;
    testTarVoltList.append(stdVolt);
    //----------------------------------------

    /*==================== eepRom检测 =========================*/
    bool eepRomErr = false;
    eepRomErr = isEepromErr();

    if(eepRomErr)
    {
        is_error = true;
        emit done(T_EXIT, is_error);
        return;
    }

    /*==================== 电源静态功耗测试 =========================*/
    if(cfg.spSPChk && isSrcSpTest)
    {
        set_bal_stop();
        myHelper::Sleep(WAIT_BAL_STOP_AND_START_MS);
        is_error = 1;
        FOR_RETRY(3)
        {
            if(pld->readVoltCurr())
            {
                is_error = 0;
                break;
            }
        }

        test_data.spSrcPow_mA = pld->curr()*1000 - cfg.spSrcZero;
        if(test_data.spSrcPow_mA < 0)
        {
            test_data.spSrcPow_mA = 0;
        }

        if(test_data.spSrcPow_mA <= cfg.spSrcMax && test_data.spSrcPow_mA >= cfg.spSrcMin)
        {
            is_error = 0;
            msg_send(tr("BMU电源静态功耗[合格]: 测试值%1mA, 最大允许%2mA, 最小允许%3mA")
                 .arg(SPOW_STR(test_data.spSrcPow_mA))
                 .arg(SPOW_STR(cfg.spSrcMax))
                 .arg(SPOW_STR(cfg.spSrcMin)), is_error);
        }
        else
        {
            is_error = 1;
            msg_send(tr("BMU电源静态功耗[不在范围内]: 测试值%1, 最大允许%2, 最小允许%3")
                 .arg(SPOW_STR(test_data.spSrcPow_mA))
                 .arg(SPOW_STR(cfg.spSrcMax))
                 .arg(SPOW_STR(cfg.spSrcMin)), is_error);
        }
        add_report(tr("BMU电源静态功耗"),STDSPOW_STR(cfg.spSrcMax),SPOW_STR(test_data.spSrcPow_mA),"-",is_error);
    }


    emit pldCtrlOn();

    if(aiTestWaitAfeOpIfStopReturnTrue())
    {
        emit done(T_AI_CHK, is_error);
        return;
    }

    /*==================== 测试前校准 =========================*/
    if(cfg.test.calibration){
        // 只有液冷要校准
        msg_send(tr("校准开始..."));

        testTarVoltList.clear();
        testTarVoltList.append(testVolt[0]);
        testTarVoltList.append(testVolt[1]);

        is_error = 0;

        Pro1_cell_volt_calibration_clear(current_addr);

        msg_send(tr("BMU采样线状态：%1").arg(STAT_STR(test_data.Ubreak)),0);
        if(test_data.Ubreak > 0)
        {
            is_error = 1;

            for(int idx = 0; idx < current_vol_num; idx++)
            {
                if((uint64_t(0x1)<<idx)&test_data.Ubreak)
                {
                    msg_send(tr("BMU检测出通道%1:疑似采样线束断线").arg(INDX_STR(idx + 1)),1);
                }
            }
        }


        if(is_error){
            msg_send(tr("校准前检查不通过，不允许校准"),is_error);
            emit done(T_EXIT, is_error);
            return;
        }


        msg_send(tr("配置基准电压 %1V，下发校准指令...").arg(stdVolt),is_error);

        for(int idx = 0; idx < current_vol_num; idx++){

            double volt,curr;
            batSim->SetVoltCurrent(idx,int(stdVolt*1000));
            QThread::msleep(BAT_CH_SET_DELAY_MS);
            FOR_RETRY(5)
            {
                batSim->GetVoltCurr(idx,volt,curr,stdVolt);
                if(fabs(stdVolt - volt)<=0.002){
                    break;
                }
                if(LAST_RETRY()){
                    is_error = 1;
                    msg_send(tr("通道：%1,电压配置失败，配置为%2V，回读为%3V无法正常进行模拟量测试").arg(idx+1).arg(VOLT_STR(stdVolt)).arg(VOLT_STR(volt)),is_error);
                    emit done(T_AI_CHK, is_error);
                    return;
                }
            }
        }


        // 读取待测板 模拟量数据
        if(aiTestWaitAfeOpIfStopReturnTrue())
        {
            emit done(T_AI_CHK, is_error);
            return;
        }
        memset(&test_data, 0, sizeof(test_data));
        FOR_RETRY(3)
        {
            read_bmu_all_data(current_addr, test_data);//连读5次避免响应不及时
        }

        for(int idx = 0; idx < current_vol_num; idx++){
            if(fabs(test_data.Ucell[idx] - stdVolt) > (cfg.spCaliDiff/1000))
            {
                msg_send(tr("校准前比对不通过，通道%1，差值:%2，拒绝校准请求").arg(INDX_STR(idx + 1)).arg(VOLT_STR(fabs(test_data.Ucell[idx] - stdVolt))),is_error);
                is_error = 1;
            }
            else
            {
                if(!Pro1_cell_volt_single_calibration(current_addr,idx,stdVolt,test_data.Ucell[idx]))
                {
                    is_error = 1;
                    break;
                }
            }
        }


        if(is_error){
            msg_send(tr("校准失败..."),is_error);
            emit done(T_EXIT, is_error);
            return;
        }else{
            // 读取待测板 模拟量数据
            if(aiTestWaitAfeOpIfStopReturnTrue())
            {
                emit done(T_AI_CHK, is_error);
                return;
            }
            memset(&test_data, 0, sizeof(test_data));
            FOR_RETRY(READ_ALL_DATA_RETRY_TIMES)
            {
                read_bmu_all_data(current_addr, test_data);//连读多次避免响应不及时
            }

            msg_send(tr("BMU采样线状态：%1").arg(STAT_STR(test_data.Ubreak)),0);
            if(test_data.Ubreak > 0)
            {
                is_error = 1;

                for(int idx = 0; idx < current_vol_num; idx++)
                {
                    if((uint64_t(0x1)<<idx)&test_data.Ubreak)
                    {
                        msg_send(tr("BMU检测出通道%1:疑似采样线束断线").arg(INDX_STR(idx + 1)),1);
                    }
                }
            }
            for(int idx = 0; idx < current_vol_num; idx++){
                if(fabs(test_data.Ucell[idx] - stdVolt) > 0.05)
                {
                    is_error = 1;
                    msg_send(tr("电压校准失败，通道%1，电压值为%2V").arg(INDX_STR(idx)).arg(VOLT_STR(test_data.Ucell[idx])),is_error);
                }
            }
            if(is_error)
            {
                msg_send(tr("校准后检查不通过，校准失败"),is_error);
                emit done(T_EXIT, is_error);
                return;
            }
            else
            {
                msg_send(tr("校准完成"),is_error);
            }
        }
    }

    /*==================== 校准参数读取 =========================*/
    FOR_RETRY(READ_ALL_DATA_RETRY_TIMES)
    {
        read_bmu_all_data(current_addr, test_data);//连读多次避免响应不及时
    }
    uint32_t caliDefaultCnt = 0;
    for(int i = 0; i < current_vol_num; i++)
    {
        if( test_data.voltCali[i] != 0 )
        {
            msg_send(tr("通道%1，校准参数：%2").arg(INDX_STR(i+1)).arg(VOLT_STR(test_data.voltCali[i])));
            if(fabs(test_data.voltCali[i] - 1) < 0.00001)
            {
                caliDefaultCnt++;
            }
        }
        else
        {
            msg_send(tr("通道%1，校准参数：%2").arg(INDX_STR(i+1)).arg("无法读取"));
        }
    }

    if(cfg.test.calibration)
    {
        if(caliDefaultCnt >= current_vol_num)
        {
            is_error = true;
            msg_send("校准参数写入出现异常,校准参数为默认值",1);
            emit done(T_EXIT, is_error);
            return;
        }
    }

    /*==================== pack电压和总压测试 =========================*/
    //允许测试开始的边界条件
    if(true)
    {
        msg_send(tr("模拟量测试开始..."));
        msg_send(tr("待测电压值 %1 个").arg(testTarVoltList.count()));
        foreach(double targetVolt, testTarVoltList)
        {
            msg_send(tr("%1V").arg(targetVolt));
        }
        //参与了测试校准就一定有模拟电池参与
        if((testTarVoltList.count() != 1) && (!cfg.test.calibration))
        {
            msg_send(tr("系统错误：无校准却要测试两次"),1);
        }
        if((!cfg.test.batSimEn) && (cfg.test.calibration))
        {
            msg_send(tr("系统错误：未使能模拟电池却要进行校准"),1);
        }
        if((testTarVoltList.count() == 0) || (testTarVoltList.count() > 2))
        {
            msg_send(tr("系统错误：模拟量测试的标准电压个数不正常：%1" ).arg(testTarVoltList.count()),1);
        }
    }

    //电压相关内容测区间内的最高电压和最低电压，或者测试标准电压
    foreach(double targetVolt, testTarVoltList){

        msg_send(tr("获取模拟量标准值..."));
        memset(&bmu2_data, 0, sizeof(bmu2_data));

        if(cfg.test.batSimEn)
        {
            //配置并回读模拟电池电压
            for(int idx = 0; idx < current_vol_num; idx++){

                double volt,curr;

                batSim->SetVoltCurrent(idx,int(targetVolt*1000));
                QThread::msleep(BAT_CH_SET_DELAY_MS);

                FOR_RETRY(5)
                {
                    batSim->GetVoltCurr(idx,volt,curr,targetVolt);
                    if(fabs(targetVolt - volt)<=0.002){
                        //电压稳定
                        //模拟电池数据代替标准板2
                        bmu2_data.Ucell[idx] = QString::number(volt,'f',4).toDouble();
                        bmu2_data.Udc += bmu2_data.Ucell[idx];
                        break;
                    }

                    if(LAST_RETRY()){
                        is_error = 1;
                        msg_send(tr("电压配置失败，配置为%1V，回读为%2V无法正常进行模拟量测试").arg(VOLT_STR(targetVolt)).arg(VOLT_STR(volt)),is_error);
                        emit done(T_AI_CHK, is_error);
                        return;
                    }
                }
            }
            msg_send(tr("模拟电池电压配置为：%1mV,回读平均值：%2mV").arg(targetVolt*1000).arg(bmu2_data.Udc/current_vol_num));
        }else
        {
            //读取标准板电压
            read_bmu_all_data(0x02, bmu2_data);
        }


        if(aiTestWaitAfeOpIfStopReturnTrue())
        {
            emit done(T_AI_CHK, is_error);
            return;
        }

        msg_send(tr("待测板读取模拟量..."));
        memset(&test_data, 0, sizeof(test_data));
        FOR_RETRY(READ_ALL_DATA_RETRY_TIMES)
        {
            read_bmu_all_data(current_addr, test_data);//连读多次避免响应不及时
        }


        // 总压判定 1.范围合格，2.差值合格
        diff = fabs(test_data.Udc - bmu2_data.Udc);

        if ((test_data.Udc < cfg.min_u_cluster) || (test_data.Udc > cfg.max_u_cluster)) {
            is_error = 1;
            break;
        }
        if (diff < cfg.diff_u_cluster) {
            is_error = 0;
            msg_send(tr("总压合格：%1, %2,差值：%3").arg(VOLT_STR(test_data.Udc)).arg(VOLT_STR(bmu2_data.Udc)).arg(VOLT_STR(diff)));
        } else {
            is_error = 1;
            msg_send(tr("总压[异常]：%1, %2,差值：%3").arg(VOLT_STR(test_data.Udc)).arg(VOLT_STR(bmu2_data.Udc)).arg(VOLT_STR(diff)), is_error);
        }

        add_report(tr("总电压"),VOLT_STR(bmu2_data.Udc),VOLT_STR(test_data.Udc),VOLT_STR(diff),is_error);

        // 电压判定 1.范围合格，2.差值合格
        for (int i = 0; i < current_vol_num; i++) {
            do {
                if ((test_data.Ucell[i] < cfg.min_u_cell) || (test_data.Ucell[i] > cfg.max_u_cell)) {
                    is_error = 1;
                    msg_send(tr("电压%1[不在范围内]: 待测值%2, 标准值%3")
                             .arg(INDX_STR(i + 1))
                                 .arg(VOLT_STR(test_data.Ucell[i]))
                                 .arg(VOLT_STR(bmu2_data.Ucell[i])), is_error);
                    break;
                }
                diff = fabs(test_data.Ucell[i] - bmu2_data.Ucell[i]);
                if (diff > cfg.diff_u_cell) {
                    is_error = 1;
                    msg_send(tr("电压%1[异常]: 待测值%2, 标准值%3,差值 %4")
                             .arg(INDX_STR(i + 1))
                                 .arg(VOLT_STR(test_data.Ucell[i]))
                                 .arg(VOLT_STR(bmu2_data.Ucell[i]))
                                 .arg(VOLT_STR(diff)), is_error);
                    break;
                }
                msg_send(tr("电压%1合格：待测值%2, 标准值%3,差值 %4")
                         .arg(INDX_STR(i + 1))
                         .arg(VOLT_STR(test_data.Ucell[i]))
                         .arg(VOLT_STR(bmu2_data.Ucell[i]))
                         .arg(VOLT_STR(diff)));
                is_error = 0;
            } while (0);

            add_report(tr("%1#电压").arg(i + 1),VOLT_STR(bmu2_data.Ucell[i]),VOLT_STR(test_data.Ucell[i]),VOLT_STR(diff),is_error);

        }
    }

    /*==================== pack温度测试 =========================*/
    for (int i = 0; i < current_temp_num; i++) {
        bmu2_data.Tcell[i] = cfg.bsTempSet;
        if ((test_data.Tcell[i] < cfg.min_t_cell) || (test_data.Tcell[i] > cfg.max_t_cell)) {
            is_error = 1;
            msg_send(tr("温度%1[不在范围内]: 待测值%2, 标准值%3")
                     .arg(INDX_STR(i + 1))
                         .arg(TEMP_STR(test_data.Tcell[i]))
                         .arg(TEMP_STR(bmu2_data.Tcell[i])), is_error);
            break;
        }

        diff = fabs(test_data.Tcell[i] - bmu2_data.Tcell[i]);
        if (diff > cfg.diff_t_cell) {
            is_error = 1;
            msg_send(tr("电芯温度%1[异常]: 待测值%2, 标准值%3,差值 %4")
                     .arg(INDX_STR(i + 1))
                         .arg(TEMP_STR(test_data.Tcell[i]))
                         .arg(TEMP_STR(bmu2_data.Tcell[i]))
                         .arg(TEMP_STR(diff)), is_error);
            break;
        }
        is_error = 0;
        msg_send(tr("电芯温度%1合格：待测值%2, 标准值%3, 差值 %4")
                 .arg(INDX_STR(i + 1))
                 .arg(TEMP_STR(test_data.Tcell[i]))
                 .arg(TEMP_STR(bmu2_data.Tcell[i]))
                 .arg(TEMP_STR(diff)));

        add_report(tr("%1#温度").arg(i + 1),TEMP_STR(bmu2_data.Tcell[i]),TEMP_STR(test_data.Tcell[i]),TEMP_STR(diff),is_error);
    }

    /*==================== 极柱温度测试 =========================*/
    int TpoleNum = 2;
    if(test_data.TpoleExFlag == true)
    {
        msg_send("需要测试扩展极柱温度，极柱温度总共4个");
        TpoleNum = 4;
    }
    else
    {
        msg_send("无需测试扩展极柱温度，极柱温度总共2个");
        TpoleNum = 2;
    }
    for (int i = 0; i < TpoleNum; i++) {
        bmu2_data.Tpole[i] = cfg.bsTempSet;
        diff = fabs(test_data.Tpole[i] - bmu2_data.Tpole[i]);
        if (diff > cfg.diff_t_cell) {
            is_error = 1;
            msg_send(tr("极柱温度%1[异常]:%2,%3,差值 %4")
                     .arg(INDX_STR(i + 1))
                         .arg(TEMP_STR(test_data.Tpole[i]))
                         .arg(TEMP_STR(bmu2_data.Tpole[i]))
                         .arg(TEMP_STR(diff)), is_error);
            break;
        }
        is_error = 0;
        msg_send(tr("极柱温度%1合格:%2,%3,差值 %4")
                 .arg(INDX_STR(i + 1))
                 .arg(TEMP_STR(test_data.Tpole[i]))
                 .arg(TEMP_STR(bmu2_data.Tpole[i]))
                 .arg(TEMP_STR(diff)));

        add_report(tr("%1#极柱温度").arg(i + 1),TEMP_STR(bmu2_data.Tpole[i]),TEMP_STR(test_data.Tpole[i]),TEMP_STR(diff),is_error);
    }

    /*==================== 采样芯片静态功耗测试 =========================*/
    if(cfg.spSPChk&&cfg.test.batSimEn)
    {
        msg_send(tr("AFE采样芯片静态功耗测试..."),0);
        double tempSum = 0;

        QList<double> currList;

        for(int iii = 0; iii < 8; iii++)
        {
            for(int idx = 0; idx < current_vol_num; idx++){
                batSim->GetCurrent(idx,batCurrForSP[idx]);
                currList.append(batCurrForSP[idx]);
            }

        }

        std::sort(currList.begin(), currList.end(),[](double a, double b){ return fabs(a) > fabs(b);});

        for(int ii = currList.length()/4; ii < (currList.length() - currList.length()/4); ii++)
        {
            tempSum += currList[ii];
        }
        test_data.spBatPow_mA = tempSum*1000/(currList.length()/2);
        msg_send(tr("AFE采样芯片静态功耗为： %1 mA").arg(CURR_STR(test_data.spBatPow_mA)),0);

        //采样芯片静态功耗
        if(test_data.spBatPow_mA <= cfg.spBatMax && test_data.spBatPow_mA >= cfg.spBatMin)
        {
            is_error = 0;
            msg_send(tr("采样芯片静态功耗[合格]: 测试值%1mA, 最大允许%2mA, 最小允许%3mA")
                 .arg(SPOW_STR(test_data.spBatPow_mA))
                 .arg(SPOW_STR(cfg.spBatMax))
                 .arg(SPOW_STR(cfg.spBatMin)), is_error);
        }
        else
        {
            is_error = 1;
            msg_send(tr("采样芯片静态功耗[异常]: 测试值%1, 最大允许%2, 最小允许%3")
                 .arg(SPOW_STR(test_data.spBatPow_mA))
                 .arg(SPOW_STR(cfg.spBatMax))
                 .arg(SPOW_STR(cfg.spBatMin)), is_error);
        }
        add_report(tr("AFE静态功耗"),STDSPOW_STR(cfg.spBatMax),SPOW_STR(test_data.spBatPow_mA),"-",is_error);

        msg_send(tr("AFE采样芯片休眠静态功耗测试..."),0);
        emit pldCtrlOff();

        if(aiTestWaitAfeOpIfStopReturnTrue())
        {
            emit done(T_AI_CHK, is_error);
            return;
        }

        for(int idx = 0; idx < current_vol_num; idx++){
            double curr = 0;
            double temp[3] = {0};
            for(int i = 0; i < 4; i++)
            {
                batSim->GetCurrent(idx,temp[i]);
                if(temp[i] >= curr)
                {
                    //取最高的
                    curr = temp[i];
                }
            }

            batCurrForSP[idx] = QString::number(curr,'f',3).toDouble();
            if(batCurrForSP[idx] > cfg.spBatSlp)
            {
                is_error = 1;
                msg_send(tr("afe芯片休眠功耗[不在范围内]: 通道号%1, 测试值%2, 最大允许%3")
                         .arg(INDX_STR(idx+1))
                         .arg(SPOW_STR(batCurrForSP[idx]))
                         .arg(SPOW_STR(cfg.spBatSlp)), is_error);
                add_report(tr("%1#AFE休眠功耗异常").arg(INDX_STR(idx+1)),STDSPOW_STR(cfg.spBatSlp),SPOW_STR(batCurrForSP[idx]),"-",is_error);
            }
            else
            {
                is_error = 0;
                msg_send(tr("AFE芯片休眠功耗[正常]: 通道号%1, 测试值%2, 最大允许%3")
                         .arg(INDX_STR(idx+1))
                         .arg(SPOW_STR(batCurrForSP[idx]))
                         .arg(SPOW_STR(cfg.spBatSlp)), is_error);
                add_report(tr("%1#AFE休眠功耗正常").arg(INDX_STR(idx+1)),STDSPOW_STR(cfg.spBatSlp),SPOW_STR(batCurrForSP[idx]),"-",is_error);
            }
        }

        emit pldCtrlOn();

        if(aiTestWaitAfeOpIfStopReturnTrue())
        {
            emit done(T_AI_CHK, is_error);
            return;
        }

    }


    // 输出
    emit done(T_AI_CHK, is_error);

}

int TestWorker::slotEnvCheck() {
    // 读取版本号
    is_error = 1;
    current_vol_num = 0;
    current_temp_num = 0;
    current_boma = 0;
    current_addr = 0;
    std::vector<board_addr> addrs;
    time_t test_start = time(nullptr) + cfg.test.delayFlash;
    time_t test_timeout = test_start + cfg.test.delayFlash;
    int flag = 0x0;  // 3bit
    msg_send(tr("BMU硬体版本：%1").arg(cfg.test.bmuHwVer),MSG_OK);
    do {
        if (time(nullptr) > test_start) {
            get_all_addr(addrs);
            if(cfg.test.batSimEn){
                flag = 0x3;  // 3bit
            }else{
                flag = 0x0;  // 3bit
            }
            for (int i = 0; i < addrs.size(); i++) {
                if (!(flag & 0x01) && (addrs.at(i).addr == 0x01)) {
                    flag |= 0x01;
                }
                if (!(flag & 0x02) && (addrs.at(i).addr == 0x02)) {
                    flag |= 0x02;
                }
                if (((addrs.at(i).addr != 0x01) && (addrs.at(i).addr != 0x02))||cfg.test.batSimEn) {
                    msg_send(tr("待测板指拨:%1,地址：%2").arg(addrs.at(i).boma).arg(addrs.at(i).addr),MSG_OK);
                    is_error = 0;
                    current_boma = addrs.at(i).boma;
                    current_addr = addrs.at(i).addr;
                    flag |= 0x04;
                }
            }

            init_boma = current_boma;
            if (flag == 0b111) {
                current_ver = get_version(current_addr);
                msg_send(tr("待测板版本号：%1,指拨：%2").arg(current_ver).arg(init_boma),MSG_OK);

                if(get_volt_temp_num())
                {
                    msg_send(tr("电压数量：%1，温度数量：%2").arg(current_vol_num).arg(current_temp_num),MSG_OK);
                }
                else
                {
                    msg_send(tr("温度数量或单体电压数量读取失败"),1);
                }


                break;
            }
        } else {
            QThread::msleep(200);
        }
    } while (!isStop && (time(nullptr) < test_timeout));
    if (flag != 0b111) {
        is_error = 1;
        if (!(flag & 0x01)) {
            msg_send(tr("标准板1不存在"), MSG_ERR);
        }
        if (!(flag & 0x02)) {
            msg_send(tr("标准板2不存在"), MSG_ERR);
        }
        if (!(flag & 0x04)) {
            msg_send(tr("待测板不存在"), MSG_ERR);
        }
    }
//B03020104 S25010CC 25060601781
    msg_send("条码："+sn_code.toHex(),MSG_OK);
    if((BMU_TYPE("BMU-KB16SA+(并充)")||BMU_TYPE("BMU-KB52SA(液冷)"))&&(sn_code.length() != 0))
    {
        if(!is_error){
            //写条码
            if(Pro1_Write_Sn(current_addr)){
                msg_send(tr("条码写入成功"),MSG_OK);
            }else{
                msg_send(tr("未写入条码"), MSG_ERR);
            }

        }
    }

    emit done(T_COM_CHK, is_error);
    return is_error;
}

void TestWorker::slotBALANCE_CHK() {

    if(cfg.test.batSimEn&&batSimRequire){
        msg_send(tr("当前在模拟电池环境下测试。"),MSG_OK);
        if(connect_bat_sim()!= BatSim_Err::BatSim_Err_OK){
            is_error = 1;
            emit done(T_EXIT, is_error);
            return;
        }
    }

    /*==================== 恢复到标准电压准备均衡测试 =========================*/
    if(cfg.test.batSimEn&&batSimRequire){
        double stdVolt = double(batSim->voltSet)/1000;
        msg_send(tr("配置模拟器电压 %1V...").arg(stdVolt),is_error);

        for(int idx = 0; idx < current_vol_num; idx++){

            double volt,curr;
            batSim->SetVoltCurrent(idx,int(stdVolt*1000));
            QThread::msleep(BAT_CH_SET_DELAY_MS);
            FOR_RETRY(5)
            {
                batSim->GetVoltCurr(idx,volt,curr,stdVolt);
                if(fabs(stdVolt - volt)<=0.002){
                    break;
                }
                if(LAST_RETRY()){
                    is_error = 1;
                    msg_send(tr("通道：%1,电压配置失败，配置为%2V，回读为%3V无法正常进行均衡测试").arg(idx+1).arg(VOLT_STR(stdVolt)).arg(VOLT_STR(volt)),is_error);
                    emit done(T_AI_CHK, is_error);
                    return;
                }
            }
        }
    }



    if(BMU_TYPE("BMU-KB52SA(液冷)")){

        //获取液冷均衡指令列表
        if(!genBalList(cfg.chkRandomBal))
        {
            is_error = 1;
            emit done(T_EXIT, is_error);
            msg_send(tr("通道数量不正确，不进行均衡测试"),is_error);
            return;
        }

        uint16_t FilterNum = 9 + cfg.test.delayBalance*3;

        double test_current[4] = {0};
        QList<double> StdCurList[4];
        QList<double> CheckSelfCurList[4];

        double CheckCurSlefAvg[4];
        double StdCurAvg[4];

        int chId[4];
        int chgMd[4];

        int idxErrorFlag[4];

        int balMayNotWorkCnt = 0;

        //int tmpIdxCnt[4];
        bmu52BalIdx_T idX_t;
        bmu52Baldrc_T drX_t;


        for(int i = 0;i<balCmdList.count();i++){
            idX_t.bits.idxA = QByteArray(balCmdList.at(i)).at(0);
            idX_t.bits.idxB = QByteArray(balCmdList.at(i)).at(1);
            idX_t.bits.idxC = QByteArray(balCmdList.at(i)).at(2);
            idX_t.bits.idxD = QByteArray(balCmdList.at(i)).at(3);
            drX_t.bits.drcA = QByteArray(balCmdList.at(i)).at(4);
            drX_t.bits.drcB = QByteArray(balCmdList.at(i)).at(5);
            drX_t.bits.drcC = QByteArray(balCmdList.at(i)).at(6);
            drX_t.bits.drcD = QByteArray(balCmdList.at(i)).at(7);

            msg_send(tr("-->第%1组均衡开启：通道A-%2 %3、通道B-%4 %5、通道C-%6 %7、通道D-%8 %9...")
                     .arg(INDX_STR(i + 1))
                     .arg(idX_t.bits.idxA+1,2).arg(drX_t.bits.drcA==1?"放电":"充电")
                     .arg(idX_t.bits.idxB+1,2).arg(drX_t.bits.drcB==1?"放电":"充电")
                     .arg(idX_t.bits.idxC+1,2).arg(drX_t.bits.drcC==1?"放电":"充电")
                     .arg(idX_t.bits.idxD+1,2).arg(drX_t.bits.drcD==1?"放电":"充电"),0);
            QElapsedTimer  tms;
            tms.start();
            int cnt = cfg.cnt_balance;

            for(int idx = 0; idx < 4; idx++)
            {
               CheckSelfCurList[idx].clear();
               CheckCurSlefAvg[idx] = 0;
               StdCurList[idx].clear();
               StdCurAvg[idx] = 0;
               idxErrorFlag[idx] = 1;
               chId[idx] = (idx*(current_vol_num/4) + ((idX_t.word>>(idx*4))&0x0f));
               chgMd[idx]  = (drX_t.bytes>>(idx*2))&0x03;
            }

            //=====快速单次测试=====
            if(cfg.chkBalFastTest)
            {
                //不受到 重试次数 和 均衡超时 影响
                balMayNotWorkCnt = 0;
                set_bal_stop();
                myHelper::Sleep(WAIT_BAL_STOP_AND_START_MS);
                set_bal_start(current_addr, 0x88, idX_t, drX_t);
                myHelper::Sleep(WAIT_BAL_STOP_AND_START_MS);

                time_t test_timeout = time(nullptr) + cfg.test.delayBalance;
                while(time(nullptr) < test_timeout)
                {
                    //开启均衡被拒绝时，需要重新开均衡
#if BAL_CMD_RESEND
                    if(balMayNotWorkCnt > RESTART_BAL_AFTER_ERROR_CNT)
                    {
                        msg_send(tr("[重新发送均衡指令]"));
                        balMayNotWorkCnt = 0;
                        set_bal_stop();
                        myHelper::Sleep(WAIT_BAL_STOP_AND_START_MS);
                        set_bal_start(current_addr, 0x88, idX_t, drX_t);
                        myHelper::Sleep(WAIT_BAL_STOP_AND_START_MS);
                    }
#endif

                    FOR_RETRY(READ_ALL_DATA_RETRY_TIMES)
                    {
                        read_bmu_only_bal_current(current_addr, test_data);
                    }
                    if(  fabs(test_data.BalI52[0])==0
                       &&fabs(test_data.BalI52[1])==0
                       &&fabs(test_data.BalI52[2])==0
                       &&fabs(test_data.BalI52[3])==0)
                    {
                        //无效读取
                        balMayNotWorkCnt++;
                        myHelper::Sleep(WAIT_BAL_STOP_AND_START_MS);
                        continue;
                    }

                    for(int idx = 0; idx < 4; idx++)
                    {
                        batSim->GetCurrent(chId[idx] , test_current[idx]);
                        if(isStop) break;
                    }

                    for(int idx = 0; idx < 4; idx++)
                    {
                        if(idxErrorFlag[idx])
                        {
                            CheckCurSlefAvg[idx] = test_data.BalI52[idx];
                            StdCurAvg[idx] = test_current[idx];

                            idxErrorFlag[idx] = balCurrentJudgement(StdCurAvg[idx], CheckCurSlefAvg[idx], chgMd[idx], chId[idx]);
                        }
                        if(isStop) break;
                    }

                    is_error = idxErrorFlag[0] || idxErrorFlag[1] || idxErrorFlag[2] || idxErrorFlag[3];
                    if(!is_error)
                    {
                        break;
                    }

                    if(isStop) break;
                }

            }
            //=====多次测试取平均=====
            else
            {
                do
                {
                    balMayNotWorkCnt = 0;
                    set_bal_stop();
                    myHelper::Sleep(WAIT_BAL_STOP_AND_START_MS);
                    set_bal_start(current_addr, 0x88, idX_t, drX_t);
                    myHelper::Sleep(WAIT_BAL_STOP_AND_START_MS);

                    time_t test_timeout = time(nullptr) + cfg.test.delayBalance;
                    while (!isStop && (time(nullptr) < test_timeout))
                    {
                        FOR_RETRY(READ_ALL_DATA_RETRY_TIMES)
                        {
                            read_bmu_only_bal_current(current_addr, test_data);
                        }
                        if(  fabs(test_data.BalI52[0])==0
                           &&fabs(test_data.BalI52[1])==0
                           &&fabs(test_data.BalI52[2])==0
                           &&fabs(test_data.BalI52[3])==0)
                        {
                            //无效读取
                            myHelper::Sleep(WAIT_BAL_STOP_AND_START_MS);
                            continue;
                        }
                        for(int idx = 0; idx < 4; idx++)
                        {
                            batSim->GetCurrent(chId[idx] , test_current[idx]);

                            StdCurList[idx].append(test_current[idx]);
                            if(StdCurList[idx].count() > FilterNum)
                            {
                                removeLowestAbsValue(StdCurList[idx]);
                            }

                            CheckSelfCurList[idx].append(test_data.BalI52[idx]);
                            if(CheckSelfCurList[idx].count() > FilterNum)
                            {
                                removeLowestAbsValue(CheckSelfCurList[idx]);
                            }
                        }

                        for(int idx = 0; idx < 4; idx++)
                        {
                            if(idxErrorFlag[idx])
                            {
                                if((StdCurList[idx].count() >= FilterNum)&&(CheckSelfCurList[idx].count() >= FilterNum))
                                {
                                    idxErrorFlag[idx] = 0;
                                    CheckCurSlefAvg[idx] = getAbsHigherHalfAvg(CheckSelfCurList[idx]);
                                    StdCurAvg[idx] = getAbsHigherHalfAvg(StdCurList[idx]);

                                    idxErrorFlag[idx] = balCurrentJudgement(StdCurAvg[idx], CheckCurSlefAvg[idx], chgMd[idx], chId[idx]);
                                }
                            }
                            if(isStop) break;
                        }

                        is_error = idxErrorFlag[0] || idxErrorFlag[1] || idxErrorFlag[2] || idxErrorFlag[3];
                        if(!is_error)
                        {
                            cnt = 1;
                            break;
                        }

                    }

                    if (is_error)
                    {
                        if(1 == cnt)
                        {
                            msg_send(QString("第%1次测试不合格，测试不通过").arg(cfg.cnt_balance - cnt + 1));
                        }
                        else
                        {
                            msg_send(QString("第%1次测试不合格，正在重新测试...").arg(cfg.cnt_balance - cnt + 1));
                        }
                    }

                }while ((--cnt)&&(!isStop));
            }


            //报告
            for(int idx = 0; idx < 4; idx++){

                msg_send(tr("通道%1 %2均衡%3,测量电流 %4A,自检电流：%5A")
                             .arg(INDX_STR(chId[idx] + 1))
                             .arg((chgMd[idx] == 0x01 ? tr("放电") : tr("充电")))
                             .arg((idxErrorFlag[idx] ? tr("[异常]") : tr("合格")))
                             .arg(CURR_STR(StdCurAvg[idx]))
                             .arg(CURR_STR(CheckCurSlefAvg[idx])),idxErrorFlag[idx]);

                add_report(tr("%1#%2均衡").arg(chId[idx] + 1).arg((chgMd[idx] == 0x01 ? tr("放电") : tr("充电"))),
                           CURR_STR(StdCurAvg[idx]),CURR_STR(CheckCurSlefAvg[idx]),idxErrorFlag[idx]);
            }
            msg_send(tr("第%1组均衡测试结束，%2,耗时%3ms<--")
                         .arg(INDX_STR(i+1))
                         .arg((is_error ? tr("[异常]") : tr("合格")))
                         .arg(tms.elapsed())
                     ,is_error);


            if (isStop) break;
        }
        set_bal_stop();

    }else if(BMU_TYPE("BMU-KB16SA+(并充)")){

        QList<double> StdCurList[16];
        QList<double> CheckSelfCurList[16];

        double CheckCurSlefAvg[16];
        double StdCurAvg[16];

        uint16_t FilterNum = 10;

        int idxErrorFlag[16];

        uint16_t oddCh  = 0x5555;
        uint16_t eveCh  = 0xAAAA;
        uint16_t testCh = 0x0000;

        for(int i = 0; i < 2; i++){
            if(i == 0){
                testCh = oddCh;//测试奇数通道
                msg_send(tr("通道：1、3、5、7、9、11、13、15  奇数通道，并充均衡测试开始..."));
            }
            else if(i == 1){
                testCh = eveCh;//测试偶数通道
                msg_send(tr("通道：2、4、6、8、10、12、14、16 偶数通道，并充均衡测试开始..."));
            }
            else{
                qDebug()<<"不正常";
            }
            time_t test_timeout = time(nullptr) + cfg.test.delayBalance;

            int cnt = cfg.cnt_balance;
            double test_current[16] = {0};

            do {
                qDebug()<<QString("第 %1 次均衡测试开始===").arg(cfg.cnt_balance+1-cnt);
                for(int idx = 0; idx < 16; idx++){
                   StdCurList[idx].clear();
                   CheckSelfCurList[idx].clear();
                   CheckCurSlefAvg[idx] = 0;
                   StdCurAvg[idx] = 0;
                   idxErrorFlag[idx] = 1;
                }



                test_timeout = time(nullptr) + cfg.test.delayBalance;

                myHelper::Sleep(WAIT_BAL_STOP_AND_START_MS);
                set_bal_start(current_addr,MODE_MANU,testCh);

                do {

                    is_error = 0;
                    memset(&test_data, 0, sizeof(test_data));
                    memset(&bmu1_data, 0, sizeof(bmu1_data));
                    memset(&bmu2_data, 0, sizeof(bmu2_data));
                    // 读取待测板 模拟量数据
                    FOR_RETRY(READ_ALL_DATA_RETRY_TIMES)
                    {
                        read_bmu_all_data(current_addr, test_data);//连读多次避免响应不及时
                    }
                    // 读取标准板1 模拟量数据
                    read_bmu_all_data(0x01, bmu1_data);
                    // 读取标准板2 模拟量数据
                    read_bmu_all_data(0x02, bmu2_data);

                    QThread::msleep(200);

                    //qDebug()<<QString("---------------第 %1 组数据：").arg(StdCurList[i].count());
                    for(int idx = i; idx < current_vol_num; idx+=2){
                        if(idxErrorFlag[idx] == 0){
                            continue;
                        }
                        int chId = (idx);
                        if(cfg.test.batSimEn){
                            //读模拟电池电流
                            batSim->GetCurrent(chId ,  test_current[idx]);

                        }else{
                            test_current[idx] = (bmu2_data.Ucell[idx] - bmu1_data.Ucell[idx]) * 1000 / (cfg.test.resFixValue);
                            //qDebug() << idx+1 << test_data.BalIchA00[idx] << test_current[idx];
                        }

                        if (test_data.BalIchA00[idx] > 0.5 && test_current[idx] > 0.5 && test_data.BalIchA00[idx] < 5.0 && test_current[idx] < 5.0) {

                            StdCurList[idx].append(test_current[idx]);
                            CheckSelfCurList[idx].append(test_data.BalIchA00[idx]);

                            if (StdCurList[idx].count() >= FilterNum) {

                                CheckCurSlefAvg[idx] = getAbsHigherHalfAvg(CheckSelfCurList[idx]);
                                StdCurAvg[idx] = getAbsHigherHalfAvg(StdCurList[idx]);

                                qDebug() << " 平均计算电流" << StdCurAvg[idx] << "  平均自检电流" << CheckCurSlefAvg[idx];

                                idxErrorFlag[idx] = 0;
                                // 充电
                                if ((StdCurAvg[idx] < cfg.min_balance_i) || (StdCurAvg[idx] > (cfg.max_balance_i))) {
                                    qDebug() << (QString("通道%1 充电均衡[异常],测量电流 %2").arg(idx + 1).arg(StdCurAvg[idx]));
                                    idxErrorFlag[idx] = 1;
                                }
                                // 待测板本身检测 均衡通道为1,均衡电流>3A;
                                if (CheckCurSlefAvg[idx] < cfg.min_balance_i) {
                                    qDebug() << (QString("通道%1 充电均衡自检[异常],自检电流 %2").arg(idx + 1).arg(CheckCurSlefAvg[idx]));
                                    idxErrorFlag[idx] = 1;
                                }

                                if(idxErrorFlag[idx]){
                                    qDebug() << QString("通道%1").arg (idx+1);
                                    qDebug() << "计算电流" << StdCurList[idx];
                                    qDebug() << "自检电流" << CheckSelfCurList[idx];
                                }else{
                                    qDebug() << (QString("---------通道%1 充电均衡[合格]").arg(idx + 1));
                                }


                                StdCurList[idx].clear();
                                CheckSelfCurList[idx].clear();
                            }

                        }
                        is_error |= idxErrorFlag[idx];
                    }
                    if (is_error == 0) break;


                } while (!isStop && (time(nullptr) < test_timeout));
                set_bal_stop();

                qDebug()<<tr("============该轮测试总结果：%1==========").arg((is_error ? tr("[异常]") : tr("合格")));
                // 中断
                if (isStop) break;
                // 成功则不再尝试
                if (is_error == 0) break;

            } while (--cnt);

            for(int idx = i; idx < current_vol_num; idx+=2){
                msg_send(tr("通道%1 %2均衡%3,测量电流 %4,自检电流：%5")
                             .arg(INDX_STR(idx+1))
                             .arg("充电")
                             .arg((idxErrorFlag[idx] ? tr("[异常]") : tr("合格")))
                             .arg(CURR_STR(StdCurAvg[idx]))
                             .arg(CURR_STR(CheckCurSlefAvg[idx]))
                         ,idxErrorFlag[idx]);

                add_report(tr("%1#%2均衡").arg(idx + 1).arg("充电"),
                           CURR_STR(StdCurAvg[idx]),CURR_STR(CheckCurSlefAvg[idx]),idxErrorFlag[idx]);
            }

            msg_send(tr("%1通道 并充均衡测试结果:%2")
                         .arg(i==0?tr("奇数") : tr("偶数"))
                         .arg(is_error ? tr("[异常]") : tr("合格"))
                     ,is_error);


            set_bal_stop();
            if (isStop) break;
        }
    }else{
        is_error = 1;

        QList<double> StdCurList;
        QList<double> CheckSelfCurList;

        double CheckCurSlefAvg = 0;
        double StdCurAvg = 0;

        uint16_t FilterNum = 6;
        // 发送均衡指令 -> 读取标准板1 模拟量数据 -> 读取标准板2 模拟量数据 -> 二者电压比较是否在合格范围
        for (int i = 0; i < current_vol_num * 2; i++) {
            time_t test_timeout = time(nullptr) + cfg.test.delayBalance;
            std::vector<uint16_t> cmd;
            uint8_t test_index = i / 2;

            uint8_t charge_mode = (i % 2) ? 1 : 2;  // 1:放 2:充

            msg_send(tr("通道%1 %2均衡测试开始，等待电流稳定后开始采样...").arg(INDX_STR(test_index + 1)).arg(charge_mode == 1 ? tr("放电") : tr("充电")));
            int cnt = cfg.cnt_balance;
            double test_current = 0;

            do {
                qDebug() << "cnt" << cnt;

                test_current = 0;

                StdCurList.clear();
                CheckSelfCurList.clear();

                CheckCurSlefAvg = 0;
                StdCurAvg = 0;

                test_timeout = time(nullptr) + cfg.test.delayBalance;
                is_error = 1;

                set_bal_start(current_addr,MODE_MANU,test_index,charge_mode);
                myHelper::Sleep(WAIT_BAL_STOP_AND_START_MS);
                do {

                    memset(&test_data, 0, sizeof(test_data));

                    // 读取待测板 模拟量数据
                    FOR_RETRY(READ_ALL_DATA_RETRY_TIMES)
                    {
                        read_bmu_all_data(current_addr, test_data);//连读多次避免响应不及时
                    }

                    double dCurrent;
                    int batIdx = test_index;
                    FOR_RETRY(5)
                    {
                        //读模拟电池电流
                        if((batSim->GetCurrent(batIdx , dCurrent))
                            && fabs(dCurrent)>=0.2){
                            break;
                        }
                    }

                    test_current = 0 - dCurrent;//电流方向跟电池内部的电流方向是反的
                    // msg_send(tr("标准电流：%1为%2").arg(INDX_STR(batIdx)).arg(test_current),MSG_OK);

                    if (fabs(test_data.BalanceIa) > 0.5 && fabs(test_current) > 0.5 && fabs(test_data.BalanceIa) < 5.0 && fabs(test_current) < 5.0) {
                        StdCurList.append(test_current);
                        CheckSelfCurList.append(test_data.BalanceIa);

                        if (StdCurList.count() >= FilterNum) {

                            CheckCurSlefAvg = getAbsHigherHalfAvg(CheckSelfCurList);
                            StdCurAvg = getAbsHigherHalfAvg(StdCurList);

                            StdCurList.clear();
                            CheckSelfCurList.clear();
                        } else {
                            continue;
                        }

                    } else {
                        continue;
                    }

                    qDebug() << " 平均计算电流" << StdCurAvg << "  平均自检电流" << CheckCurSlefAvg;

                    if (1 == charge_mode) {
                        // 放电,上限不超过下限2A
                        if ((StdCurAvg > -cfg.min_balance_i) || (StdCurAvg < -(cfg.max_balance_i))) {
                            qDebug() << (QString("通道%1 放电均衡[异常],测量电流 %2").arg(test_index + 1).arg(StdCurAvg));
                            is_error = 1;
                            continue;
                        }
                        // 待测板本身检测 均衡通道为1,均衡电流>3A;
                        if ((1 != test_data.BalanceNdischg) || (CheckCurSlefAvg > -cfg.min_balance_i)) {
                            qDebug() << (QString("通道%1 放电均衡自检[异常],自检电流 %2").arg(test_index + 1).arg(CheckCurSlefAvg));
                            is_error = 1;
                            continue;
                        }
                        is_error = 0;
                        break;
                    } else {
                        // 充电
                        if ((StdCurAvg < cfg.min_balance_i) || (StdCurAvg > (cfg.max_balance_i))) {
                            qDebug() << (QString("通道%1 充电均衡[异常],测量电流 %2").arg(test_index + 1).arg(StdCurAvg));
                            is_error = 1;
                            continue;
                        }
                        // 待测板本身检测 均衡通道为1,均衡电流>3A;
                        if ((1 != test_data.BalanceNchg) || (CheckCurSlefAvg < cfg.min_balance_i)) {
                            qDebug() << (QString("通道%1 充电均衡自检[异常],自检电流 %2").arg(test_index + 1).arg(CheckCurSlefAvg));
                            is_error = 1;
                            continue;
                        }
                        is_error = 0;
                        break;
                    }

                } while (!isStop && (time(nullptr) < test_timeout));

                // 中断
                if (isStop) break;
                // 成功则不再尝试
                if (is_error == 0) break;
            } while (--cnt);
            msg_send(tr("通道%1 %2均衡%3,测量电流 %4,自检电流：%5")
                         .arg(INDX_STR(test_index + 1))
                         .arg((1 == charge_mode) ? tr("放电") : tr("充电"))
                         .arg((is_error ? tr("[异常]") : tr("合格")))
                         .arg(CURR_STR(StdCurAvg))
                         .arg(CURR_STR(CheckCurSlefAvg)),
                     is_error);
            add_report(tr("%1#%2均衡").arg(test_index + 1).arg(((1 == charge_mode) ? tr("放电") : tr("充电"))),
                       CURR_STR(StdCurAvg),CURR_STR(CheckCurSlefAvg),is_error);

            set_bal_stop();
            if (isStop) break;
        }

    }

    // 输出
    emit done(T_BALANCE_CHK, is_error);
}

void TestWorker::slotBOMA_CHK() {
    //
    if(BMU_TYPE("BMU-KB52SA(液冷)")){
        is_error = 0;
        emit done(T_BOMA_CHK, is_error);
        return;
    }

    uint8_t target_boma = (~init_boma) & 0x1F;
    qDebug() << "目标指拨：" << QString::number(target_boma, 16);
    const int wait = cfg.test.delayAct;
    time_t test_timeout = time(nullptr) + wait;

    std::vector<board_addr> addrs;
    this->is_boma_ok = false;
    is_error = 1;
    msg_send(tr("指拨测试启动..."),MSG_OK);
    msg_send(tr("目标指拨:%1").arg(STAT_STR(target_boma)),MSG_OK);
    emit update_data(0, this->current_boma, wait);
    do {
        addrs.clear();
        get_all_addr(addrs);
        for (int i = 0; i < addrs.size(); i++) {
            if ((0x01 != addrs.at(i).boma) && (0x02 != addrs.at(i).boma)) {
                this->current_boma = addrs.at(i).boma;
            }
        }
        emit update_data(1, this->current_boma, test_timeout - time(nullptr));
        if (this->current_boma == target_boma) {
            this->is_boma_ok = true;
            is_error = 0;
            break;
        }
    } while (!isStop && (time(nullptr) < test_timeout));
    emit update_data(2, this->current_boma, 0);
    msg_send(tr("实际指拨:%2,测试结果:%3").arg(STAT_STR(current_boma)).arg(is_boma_ok ? tr("成功") : tr("失败")), is_error);
    add_report(tr("指拨测试"),STAT_STR(current_boma),STAT_STR(target_boma),is_error);
    emit done(T_BOMA_CHK, is_error);
}

void TestWorker::slotIO_CHK() {
    if(BMU_TYPE("BMU-KB52SA(液冷)")){
        memset(&test_data, 0, sizeof(test_data));
        read_bmu_all_data(current_addr, test_data);

        uint8_t target_status;

        int wait;

        if(cfg.chkNoFireTest)
        {
            init_status = (test_data.Status >> 2) & 0x2;
            target_status = (~init_status) & 0x2;
            wait = 1;
        }
        else
        {
            init_status = (test_data.Status >> 2) & 0x3;
            target_status = (~init_status) & 0x3;
            wait = cfg.test.delayAct;
        }
        qDebug() << tr("init_status %1 test_data.Status %2 target_status %3").arg(init_status, 2, 16).arg(test_data.Status, 4, 16).arg(target_status, 2, 16);
        // qDebug() << "目标状态：" << QString::number(target_status, 16);

        time_t test_timeout = time(nullptr) + wait;

        is_error = 1;
        msg_send(tr("IO测试启动..."),MSG_OK);
        msg_send(tr("当前IO状态:%1 ,目标状态:%2").arg(STAT_STR(init_status)).arg(target_status),MSG_OK);
        emit update_data(3, this->init_status, wait);
        do {
            if ((init_status & 0b10) != 0b10) {  // ADDR OUT 当前为L
                io_test_ctrl(current_addr, true, 1);
//                msg_send(tr("控制ADDR OUT输出H"),MSG_OK);
            } else {  // ADDR OUT 当前为H
                io_test_ctrl(current_addr, false, 1);
//                msg_send(tr("控制ADDR OUT输出L"),MSG_OK);
            }
            // 读取待测板 模拟量数据
            memset(&test_data, 0, sizeof(test_data));
            read_bmu_all_data(current_addr, test_data);

            this->current_status = (test_data.Status >> 2) & 0x3;
            // qDebug()<< tr("current_status %1 test_data.Status %2").arg(current_status,4,16).arg(test_data.Status,4,16);

            emit update_data(4, this->current_status, test_timeout - time(nullptr));
            // qDebug()<< tr("current_status %1 test_data.Status %2").arg(current_status,4,16).arg(test_data.Status,4,16);
            if (this->current_status == target_status) {
                is_error = 0;
                break;
            }
        } while (!isStop && (time(nullptr) < test_timeout));
        emit update_data(5, this->current_status, 0);

        msg_send(tr("当前IO状态:%2,测试结果:%3").arg(STAT_STR(current_status)).arg(is_error ? tr("失败") : tr("成功")), is_error);
        add_report(tr("IO测试"),
                   IO_STAT_CHANGE_STR(init_status, target_status),
                   IO_STAT_CHANGE_STR(init_status, current_status),is_error);
        emit done(T_IO_CHK, is_error);

    }else if (BMU_TYPE("BMU-KB16SA+(并充)")) {
        /* 改用 风扇输出PWM控制气溶胶DI口
         * 1.读取当前状态
         * 2.控制风扇开启，读取状态
         * 3.控制风扇关闭，读取状态
         */
        memset(&test_data, 0, sizeof(test_data));
        read_bmu_all_data(current_addr, test_data);
        init_status = (test_data.Status >> 2) & 0x3;
        if(init_status != 0x0&&init_status != 0x3)
        {
            msg_send(tr("IO状态初始化..."),MSG_OK);
            io_test_ctrl(current_addr,true,1);
            memset(&test_data, 0, sizeof(test_data));
            QThread::msleep(100);
            read_bmu_all_data(current_addr, test_data);

        }
        msg_send(tr("IO状态初始化成功"),MSG_OK);
        init_status = (test_data.Status >> 2) & 0x3;
        uint8_t target_status = (~init_status) & 0x3;
        qDebug() << tr("init_status %1 test_data.Status %2 target_status %3").arg(init_status, 2, 16).arg(test_data.Status, 4, 16).arg(target_status, 2, 16);
        // qDebug() << "目标状态：" << QString::number(target_status, 16);
        const int wait = cfg.test.delayAct;
        time_t test_timeout = time(nullptr) + wait;

        is_error = 1;
        msg_send(tr("IO测试启动..."),MSG_OK);
        msg_send(tr("当前IO状态:%1 ,目标状态:%2").arg(STAT_STR(init_status)).arg(STAT_STR(target_status)),MSG_OK);
        emit update_data(3, this->init_status, wait);
        do {
            if ((init_status & 0b10) == 0b10) {  // 风扇已开启
                io_test_ctrl(current_addr,false,1);
            } else {  // 风扇已关闭
                io_test_ctrl(current_addr,true,1);
            }
            // 读取待测板 模拟量数据
            memset(&test_data, 0, sizeof(test_data));
            read_bmu_all_data(current_addr, test_data);

            this->current_status = (test_data.Status >> 2) & 0x3;

            emit update_data(4, this->current_status, test_timeout - time(nullptr));
            if (this->current_status == target_status) {
                is_error = 0;
                break;
            }
        } while (!isStop && (time(nullptr) < test_timeout));
        emit update_data(5, this->current_status, 0);
        msg_send(tr("当前IO状态:%2,测试结果:%3").arg(STAT_STR(init_status)).arg(STAT_STR(current_status)).arg(is_error ? tr("失败") : tr("成功")), is_error);
        add_report(tr("IO测试"),STAT_STR(current_status),STAT_STR(init_status),is_error);
        emit done(T_IO_CHK, is_error);


    }else if (BMU_TYPE("BMU-KB16SA(MOS矩阵主动均衡)")) {
        if(cfg.test.fbFanEn)
        {
            is_error = 1;

            msg_send(tr("IO测试启动..."),MSG_OK);

            //--------------------------------风机-------------------------------------
            msg_send(tr("  反馈调速风机测试："));

            int fanTestRes[3] = {1,1,1};
            int fanTestPwm[3] = {100, 60, 15};
            for(int i = 0; i < 3; i++)
            {
                msg_send(tr("    %1----配置风扇转速%2%").arg(i+1).arg(fanTestPwm[i]));

                FOR_RETRY(20)
                {
                    Pro0_set_fan_ctrl(current_addr,fanTestPwm[i]);
                    QThread::msleep(500);
                    read_bmu_all_data(current_addr, test_data);

                    int fan1Pwm = test_data.u8Fan1Pwm;
                    int fan2Pwm = test_data.u8Fan2Pwm;

                    if((abs(fan1Pwm - fanTestPwm[i]) < 2)
                     &&(abs(fan2Pwm - fanTestPwm[i]) < 2)
                            &&(test_data.u8Fan1Stat != 0xAA)
                            &&(test_data.u8Fan2Stat != 0xAA))
                    {
                        fanTestRes[i] = 0;
                        break;
                    }
                    else
                    {
                        QString str = QString("第%1次回读数据：风机1:%2%  风机2:%3%，等待调速满足要求...")
                                .arg(RETRY_TIMES_VALUE()).arg(test_data.u8Fan1Pwm).arg(test_data.u8Fan2Pwm);
                        qDebug() << str;
                    }
                }
                if(fanTestRes[i])
                {
                    msg_send(tr("    反馈转速1异常：%1%").arg(test_data.u8Fan1Pwm),MSG_ERR);
                    msg_send(tr("    反馈转速2异常：%1%").arg(test_data.u8Fan2Pwm),MSG_ERR);
                    add_report(tr("风机%1%").arg(fanTestPwm[i]),
                               PWM_STD_STR(fanTestPwm[i]),
                               PWM_TEST_STR(test_data.u8Fan1Pwm,test_data.u8Fan2Pwm),fanTestRes[i]);
                }
                else
                {
                    msg_send(tr("    反馈转速1正常：%1%").arg(test_data.u8Fan1Pwm));
                    msg_send(tr("    反馈转速2正常：%1%").arg(test_data.u8Fan2Pwm));
                    add_report(tr("风机%1%").arg(fanTestPwm[i]),
                               PWM_STD_STR(fanTestPwm[i]),
                               PWM_TEST_STR(test_data.u8Fan1Pwm,test_data.u8Fan2Pwm),fanTestRes[i]);
                }
            }

            if(fanTestRes[0] + fanTestRes[1] + fanTestRes[2] == 0)
            {
                is_error = 0;
                msg_send(tr("  反馈调速风机测试通过"));

            }
            else
            {
                is_error = 1;
                msg_send(tr("  反馈调速风机测试未通过"),MSG_ERR);
            }

            //--------------------------------干接点-------------------------------------
            msg_send(tr("  干接点测试："));

            read_bmu_all_data(current_addr, test_data);
            int fireStat = ((test_data.Status>>2)&0x01);

            msg_send(tr("    当前干接点状态：%1  %2 ,目标状态：%3 %4")
                     .arg(fireStat).arg(FIRE_STAT(fireStat)).arg(!fireStat).arg(FIRE_STAT(!fireStat)));

            int fireTestRes = 1;
            const int wait = cfg.test.delayAct;
            time_t test_timeout = time(nullptr) + wait;

            emit update_data(6, fireStat, wait);

            do {
                read_bmu_all_data(current_addr, test_data);

                current_status = ((test_data.Status>>2)&0x01);

                emit update_data(4, current_status, test_timeout - time(nullptr));

                if (current_status == !fireStat)
                {
                    fireTestRes = 0;
                    break;
                }
            } while (!isStop && (time(nullptr) < test_timeout));
            emit update_data(5, current_status, 0);

            msg_send(tr("    当前干接点状态：%1  %2,测试结果：%3")
                     .arg(current_status)
                     .arg(FIRE_STAT(current_status))
                     .arg(fireTestRes ? tr("失败") : tr("成功")), fireTestRes);
            add_report(tr("干接点"),tr("测试前")+FIRE_STAT(fireStat),tr("测试结果")+FIRE_STAT(current_status),is_error);

            //--------------------------------地址线-------------------------------------
            msg_send(tr("  地址线测试："));
            int AddrRes = 1;

            QString res[3];
            FOR_RETRY(2)
            {
                msg_send(tr("    第%1次发送地址线自测指令").arg(RETRY_TIMES_VALUE()));
                std::vector<uint16_t> values = Pro0_get_u16_value(current_addr,0x401);
                res[0] = "1-无输出测试";
                res[1] = "2-A1输出测试";
                res[2] = "3-A2输出测试";
                for(int i = 0; i < 3; i ++)
                {
                    if(values[i] == 0xAA55)
                    {
                        res[i] += " 成功";
                    }
                    else
                    {
                        res[i] += " 失败";
                    }
                }

                if(values[0] == 0xAA55 && values[1] == 0xAA55 && values[2] == 0xAA55)
                {
                    AddrRes = 0;
                    msg_send(tr("    地址线自测:%1 ,%2, %3").arg(res[0]).arg(res[1]).arg(res[2]), AddrRes);
                    break;
                }
                else
                {
                    AddrRes = 1;
                    msg_send(tr("    地址线自测:%1 ,%2, %3").arg(res[0]).arg(res[1]).arg(res[2]), AddrRes);
                }

            }

            add_report(tr("ADDR自测"),AddrRes?tr("测试失败"):tr("测试成功"),"",AddrRes);

            //--------------------------------汇总-------------------------------------
            is_error = fanTestRes[0] || fanTestRes[1] || fanTestRes[2] || fireTestRes || AddrRes;

            emit done(T_IO_CHK, is_error);
        }
        else
        {
            init_status = (test_data.Status >> 2) & 0x3;
            uint8_t target_status = (~init_status) & 0x3;
            qDebug() << tr("init_status %1 test_data.Status %2 target_status %3")
                        .arg(init_status, 2, 16).arg(test_data.Status, 4, 16).arg(target_status, 2, 16);

            const int wait = cfg.test.delayAct;
            time_t test_timeout = time(nullptr) + wait;

            is_error = 1;
            msg_send(tr("IO测试启动..."),MSG_OK);
            msg_send(tr("当前IO状态:%1 ,目标状态:%2").arg(STAT_STR(init_status)).arg(target_status),MSG_OK);
            emit update_data(3, this->init_status, wait);
            do {
                if ((init_status & 0b10) == 0b10) {  // 风扇已开启
                    io_test_ctrl(current_addr,false,1);
                } else {  // 风扇已关闭
                    io_test_ctrl(current_addr,true,1);
                }
                // 读取待测板 模拟量数据
                memset(&test_data, 0, sizeof(test_data));
                read_bmu_all_data(current_addr, test_data);

                this->current_status = (test_data.Status >> 2) & 0x3;

                emit update_data(4, this->current_status, test_timeout - time(nullptr));

                if (this->current_status == target_status) {
                    is_error = 0;
                    break;
                }
            } while (!isStop && (time(nullptr) < test_timeout));
            emit update_data(5, this->current_status, 0);
            msg_send(tr("当前IO状态：%2,测试结果：%3").arg(STAT_STR(current_status)).arg(is_error ? tr("失败") : tr("成功")), is_error);
            add_report(tr("IO测试"),STAT_STR(current_status),STAT_STR(init_status),is_error);
            emit done(T_IO_CHK, is_error);
        }
    } else {
        init_status = (test_data.Status >> 2) & 0x3;
        uint8_t target_status = (~init_status) & 0x3;
        qDebug() << "目标状态：" << QString::number(target_status, 16);
        const int wait = cfg.test.delayAct;
        time_t test_timeout = time(nullptr) + wait;

        is_error = 1;
        msg_send(tr("IO测试启动..."),MSG_OK);
        msg_send(tr("目标状态:%1").arg(STAT_STR(target_status)),MSG_OK);
        emit update_data(3, this->init_status, wait);
        do {
            // 读取待测板 模拟量数据
            memset(&test_data, 0, sizeof(test_data));
            read_bmu_all_data(current_addr, test_data);

            this->current_status = (test_data.Status >> 2) & 0x3;

            emit update_data(4, this->current_status, test_timeout - time(nullptr));
            if (this->current_status == target_status) {
                is_error = 0;
                break;
            }
        } while (!isStop && (time(nullptr) < test_timeout));
        emit update_data(5, this->current_status, 0);

        msg_send(tr("当前IO状态：%2,测试结果：%3").arg(STAT_STR(current_status)).arg(is_error ? tr("失败") : tr("成功")), is_error);
        add_report(tr("IO测试"),STAT_STR(current_status),STAT_STR(init_status),is_error);
        emit done(T_IO_CHK, is_error);
    }
}

int TestWorker::slotExit(int do_report) {
    int is_error = 0;
    if (!do_report) {
        is_error = gen_report();
    } else {
        foreach (QString result, table) {
            if (result.indexOf("FAIL") != -1) {
                is_error = 1;
            }
        }
        if (table.size() == 0) is_error = 1;
        msg_send(tr("未输出报告文件!!!"), 1);
    }
    msg_send(tr("关闭接口"),MSG_OK);
    close_can();

    msg_send(tr("关闭模拟电池..."),MSG_OK);
    close_bat_sim();
    //disconnect_bat_sim();

    emit done(T_EXIT, is_error);
    return is_error;
}

void TestWorker::stopTest() {
    qDebug() << "stop";
    isStop = true;
}

void TestWorker::startTest() {
    qDebug() << "start";
    isStop = false;
}

void TestWorker::doTest(int state) {
#if BMU_TEST_DEBUG
    qDebug() << "debug running";
    debug_progress();
#else
    qDebug() << "do" << state;
    if (isStop) state = TestWorker::T_IDLE;
    switch (state) {
        case TestWorker::T_INIT: {
            this->slotInit(this->sn);
        } break;
        case TestWorker::T_FLASH: {
            this->slotFlash();
        } break;
        case TestWorker::T_COM_CHK: {
            this->slotEnvCheck();
        } break;
        case TestWorker::T_AI_CHK: {
            this->slotAIcheck();
        } break;
        case TestWorker::T_BALANCE_CHK: {
            this->slotBALANCE_CHK();
        } break;
        case TestWorker::T_BOMA_CHK: {
            this->slotBOMA_CHK();
        } break;
        case TestWorker::T_IO_CHK: {
            this->slotIO_CHK();
        } break;
        case TestWorker::T_EXIT: {
            this->slotExit(0);
        } break;
        default: {
            emit done(T_IDLE, 0);
        } break;
    };
#endif
}


