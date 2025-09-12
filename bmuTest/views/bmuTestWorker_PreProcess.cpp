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



bool TestWorker::aiTestWaitAfeOpIfStopReturnTrue()
{
    msg_send(tr("等待afe执行操作(休眠、唤醒或采样稳定)，%1s...").arg(AFE_OP_SLEEP_TIME));
    for(int i = 0; i < AFE_OP_SLEEP_TIME; i++)
    {
        msg_send(tr("剩余 %1s...").arg(AFE_OP_SLEEP_TIME - i));
        myHelper::Sleep(1000);
        if(isStop)
        {
            return true;
        }
    }
    return false;

}

QList<uint8_t> TestWorker::getRandomList(uint8_t totalNum)
{
    QList<uint8_t> l;

    for(int i = 0; i < totalNum; i++)
    {
        l.append(i);
    }

    int exChangeTime = QRandomGenerator::global()->bounded(100,200);
    for(int i = 0; i < exChangeTime; i++)
    {
        int preIdx = QRandomGenerator::global()->bounded(0,totalNum/2 - 1);
        int sufIdx = QRandomGenerator::global()->bounded(totalNum/2,totalNum-1);
        l.swapItemsAt(preIdx,sufIdx);
    }
    return l;

}

bool TestWorker::genBalList(bool randomFlag)
{
    int cellNum = current_vol_num/4;

    if(cellNum <= 0 || cellNum > 16)
    {
        return false;
    }

    balCmdList.clear();
    if(randomFlag)
    {
        //随机
        QList<uint8_t> lA = getRandomList(current_vol_num / 4 * 2);
        QList<uint8_t> lB = getRandomList(current_vol_num / 4 * 2);
        QList<uint8_t> lC = getRandomList(current_vol_num / 4 * 2);
        QList<uint8_t> lD = getRandomList(current_vol_num / 4 * 2);

        for(int idx = 0; idx < cellNum * 2; idx++)
        {
            QByteArray bArry;

            bArry.push_back(uint8_t(lA.at(idx)%cellNum));
            bArry.push_back(uint8_t(lB.at(idx)%cellNum));
            bArry.push_back(uint8_t(lC.at(idx)%cellNum));
            bArry.push_back(uint8_t(lD.at(idx)%cellNum));
            bArry.push_back(uint8_t(lA.at(idx)/cellNum + 1));
            bArry.push_back(uint8_t(lB.at(idx)/cellNum + 1));
            bArry.push_back(uint8_t(lC.at(idx)/cellNum + 1));
            bArry.push_back(uint8_t(lD.at(idx)/cellNum + 1));

            balCmdList.append(bArry);
        }
    }
    else
    {
        //顺序
        for(int idx = 0; idx < cellNum * 2; idx++)
        {
            QByteArray bArry;
            for(int i = 0; i < 4; i++)
            {
                bArry.push_back(uint8_t(idx%cellNum));
            }
            if(idx/cellNum == 0)
            {
                for(int i = 0; i < 4; i++)
                {
                    bArry.push_back(uint8_t(1));
                }
            }
            else
            {
                for(int i = 0; i < 4; i++)
                {
                    bArry.push_back(uint8_t(2));
                }
            }
            balCmdList.append(bArry);
        }
    }
    return true;
}

double TestWorker::getAbsHigherHalfAvg(QList<double> list)
{
    //均衡有个开启过程，所以一定会有一段时间电流处于上升状态，如果单纯取平均
    //或者去掉最大最小值取平均，得到的值一定是偏小的
    //所以 只需要去掉值偏小的一半就好了
    //按绝对值排序
    std::sort(list.begin(), list.end(),[](double a, double b){ return fabs(a) > fabs(b);});

    int halfCnt = list.count()/3;
    //去掉绝对值较小的值求和
    double sum = 0;
    for (int i = 0; i < halfCnt; ++i) {
        sum += list[i];
    }
    return (sum/halfCnt);
}

void TestWorker::removeLowestAbsValue(QList<double> &list)
{
    std::sort(list.begin(), list.end(),[](double a, double b){ return fabs(a) > fabs(b);});

    list.removeLast();
}

bool TestWorker::balCurrentJudgement(double StdCurAvg, double CheckCurSlefAvg, uint8_t dr, uint8_t chId)
{
    if (0x01 == dr) {
        // 放电
        if ((StdCurAvg < cfg.min_balance_i) || (StdCurAvg > (cfg.max_balance_i))) {
            qDebug() << (QString("通道%1 充电均衡[异常],测量电流 %2").arg(chId + 1).arg(StdCurAvg));
            return true;
        }
        // 待测板本身检测 均衡通道为1,均衡电流>3A;
        if (CheckCurSlefAvg < cfg.min_balance_i) {
            qDebug() << (QString("通道%1 充电均衡自检[异常],自检电流 %2").arg(chId + 1).arg(CheckCurSlefAvg));
            return true;
        }
    }else if (0x02 == dr){
        // 充电
        if ((StdCurAvg > -cfg.min_balance_i) || (StdCurAvg < (-cfg.max_balance_i))) {
            qDebug() << (QString("通道%1 放电均衡[异常],测量电流 %2").arg(chId + 1).arg(StdCurAvg));
            return true;
        }
        // 待测板本身检测 均衡通道为1,均衡电流>3A;
        if (CheckCurSlefAvg > -cfg.min_balance_i) {
            qDebug() << (QString("通道%1 充电均衡自检[异常],自检电流 %2").arg(chId + 1).arg(CheckCurSlefAvg));
            return true;
        }
    }
    return false;
}

void TestWorker::add_report(QString title,QString data1,QString data2,QString data3,int err)
{
    QString resStr = QString("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td title=%5>%6</td></tr>")
                         .arg(table.size()+1)
                         .arg(title)
                         .arg(data1)
                         .arg(data2)
                         .arg(data3)
                         .arg(err ? "FAIL" : "PASS");
    table << resStr;
    //方法使用样例：
    // add_report(tr("%1#电压").arg(i+1),
    //            VOLT_STR(bmu2_data.Ucell[i]),
    //            VOLT_STR(test_data.Ucell[i]),
    //            VOLT_STR(diff),is_error);
}
void TestWorker::add_report(QString title,QString data1,QString data2,int err)
{
    QString resStr = QString("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td>%5</td></tr>")
                         .arg(table.size()+1)
                         .arg(title)
                         .arg(data1)
                         .arg(data2)
                         .arg(err ? "FAIL" : "PASS");
    table << resStr;
    //方法使用样例：
    // add_report(tr("%1#电压").arg(i+1),
    //            VOLT_STR(bmu2_data.Ucell[i]),
    //            VOLT_STR(test_data.Ucell[i]),
    //            is_error);
}

int TestWorker::gen_report() {
    QVariantHash data;
    data["time"] = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    data["operator"] = cfg.test.user;
    data["uuid"] = cpuids.toHex();
    data["uniNO"] = this->sn;
    data["timecost"] = QString::number(timecost.elapsed() / 1000.0);
    // 模拟量测试结果
    data["TABLE"] = this->table.join("");
    int is_error = 0;
    foreach (QString result, table) {
        if (result.indexOf("FAIL") != -1) {
            is_error = 1;
        }
    }
    if (table.size() == 0) is_error = 1;
    data["result"] = is_error ? "FAIL" : "PASS";

    data["max_u_cluster"] = QString::number(cfg.max_u_cluster);
    data["min_u_cluster"] = QString::number(cfg.min_u_cluster);
    data["diff_u_cluster"] = QString::number(cfg.diff_u_cluster);
    data["max_u_cell"] = QString::number(cfg.max_u_cell);
    data["min_u_cell"] = QString::number(cfg.min_u_cell);
    data["diff_u_cell"] = QString::number(cfg.diff_u_cell);
    data["max_t_cell"] = QString::number(cfg.max_t_cell);
    data["min_t_cell"] = QString::number(cfg.min_t_cell);
    data["diff_t_cell"] = QString::number(cfg.diff_t_cell);
    data["min_balance_i"] = QString::number(cfg.min_balance_i);
    data["max_balance_i"] = QString::number(cfg.max_balance_i);
    data["set_balance_i"] = QString::number(cfg.set_balance_i);

//    data["min_spSrc_i"] = QString::number(cfg.spSrcMin);
//    data["max_spSrc_i"] = QString::number(cfg.spSrcMax);
//    data["min_spBat_i"] = QString::number(cfg.spBatMin);
//    data["max_spBat_i"] = QString::number(cfg.spBatMax);
//    data["set_spSrcZero_i"] = QString::number(cfg.spSrcZero);
//    data["max_spBatSlp_i"] = QString::number(cfg.spBatSlp);


    QString caliStr = "";
    for(int i = 0; i < current_vol_num; i++)
    {
        if(test_data.voltCali[i] != 0)
        {
            caliStr += QString("<p> %1#电压校准参数： %2</p>\n").arg(INDX_STR(i+1)).arg(VOLT_STR(test_data.voltCali[i]));
        }
        else
        {
            caliStr += QString("<p> %1#电压校准参数： %2</p>\n").arg(INDX_STR(i+1)).arg("unKnown");
        }
    }
    data["calibration_para"] = caliStr;

    Mustache::Renderer renderer;
    Mustache::QtVariantContext context(data);
    // 读取模板
    QFile templ_file;  //("data/template.html");
    QString locale = myHelper::GetAppValue("locale", "zh_TW").toString();
    if (locale == "zh_TW") {
        templ_file.setFileName("data/template_zh_TW.html");
    } else {
        templ_file.setFileName("data/template.html");
    }

    if (!templ_file.exists()) {  // 文件不存在
        myHelper::ShowMessageBoxError(tr("报告模板不存在！"));
        return 1;
    }
    if (!templ_file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        myHelper::ShowMessageBoxError(tr("报告模板打开失败！"));
        return 1;
    }
    QTextStream aStream(&templ_file);  // 用文本流读取文件
    aStream.setCodec("UTF-8");
    QString templ = aStream.readAll();
    templ_file.close();
    // 输出文件
    int i = 0;
    if (this->sn.length() == 0) {
        if (cpuids.toHex().length() == 0) {
            this->sn = QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss");
        } else {
            this->sn = cpuids.toHex();
        }
    }
    QString pathBase = QString("report/%1/%2").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd"), is_error ? tr("Unqualified") : tr("Qualified"));
    // 检查目录是否存在，若不存在则新建
    QDir dir;
    if (!dir.exists(pathBase)) {
        bool res = dir.mkpath(pathBase);
        qDebug() << "new dir:" << pathBase << res;
    }
    QString fileBaseName = QString("%1/%2%3").arg(pathBase, is_error ? "[FAILED]" : "", this->sn);
    QString fileName;
    do {
        if (0 == i) {
            fileName = fileBaseName + ".html";
        } else {
            fileName = QString("%1_%2.html").arg(fileBaseName).arg(i, 3, 10, QChar('0'));
        }
        qDebug() << fileName;
        if (QFileInfo::exists(fileName) == false) break;
        i++;
    } while (true);
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        myHelper::ShowMessageBoxError(tr("输出报告失败！"));
        return 1;
    }
    QTextStream output(&file);
    output.setCodec("UTF-8");
    output << renderer.render(templ, &context);
    file.close();
    return is_error;
}

int TestWorker::close_can() {
    m_can->Uninitialize();
    return 0;
}


int TestWorker::connect_bat_sim(){

    //避免重复连接
    if(batSim->batBoxRunStat == true){
        msg_send(tr("模拟电池已成功启动"),MSG_OK);
        return BatSim_Err_OK;
    }

    //尝试激活和连接
    batSim->voltSet = int(cfg.bsCellVoltSet*1000);
    batSim->currSet = int(cfg.bsCellCurrSet*1000);
    batSim->resId1 = cfg.bsResIdx1Set;
    batSim->resId2 = cfg.bsResIdx2Set;

    batSim->batId1 = cfg.bsBatIdx1Set;
    batSim->batId2 = cfg.bsBatIdx2Set;
    batSim->batNum = batSim->batId2 - batSim->batId1 + 1;

    batSim->bsResChk = cfg.bsResChk;

    batSim->resSet = cfg.bsResSet*1000;
    batSim->lfPath = cfg.bSLicenseDir;
    batSim->faultVolt = 0;

    if((batSim->batId2 - batSim->batId1 + 1) != current_vol_num)
    {
        msg_send(tr("电池模拟器串数:%1与测试板上报单体数量%2不一致，请确认").arg(batSim->batNum).arg(current_vol_num), MSG_ERR);
        return BatSim_Err_VBat_Cannot_Connect;
    }

    msg_send(tr("连接和配置模拟电池..."),MSG_OK);
    BatSim_Err errCode = batSim->InitBatSim();

    //故障处理
    switch(errCode){
    case BatSim_Err_OK:
        msg_send(tr("成功连接模拟电池,箱号：%1-%2！配置电压：%3 mV，电流：%4 mA").arg(batSim->batId1).arg(batSim->batId2).arg(batSim->voltSet).arg(batSim->currSet),MSG_OK);
        batSim->batBoxRunStat = true;
        if(batSim->resConnectedFlag && batSim->bsResChk){
            msg_send(tr("模拟电阻成功启用！配置箱号：%1-%2 为 %3 kΩ，参考温度为：%4 ℃")
                     .arg(cfg.bsResIdx1Set).arg(cfg.bsResIdx2Set).arg(cfg.bsResSet).arg(cfg.bsTempSet),MSG_OK);
        }else{
            msg_send(tr("模拟电阻没有被启用，使用定值电阻！"),MSG_OK);
        }
        break;

    case BatSim_Err_License_Not_Found:
        is_error = 1;
        msg_send(tr("模拟电池连接失败！请检查。\n error:授权文件不存在"),MSG_ERR);
        return errCode;

    case BatSim_Err_License_CanNot_Open:
        is_error = 1;
        msg_send(tr("模拟电池连接失败！请检查。\n error:打开授权文件失败"),MSG_ERR);
        return errCode;

    case BatSim_Err_License_Not_Correct:
        is_error = 1;
        msg_send(tr("模拟电池连接失败！请检查。\n error:授权码不正确"),MSG_ERR);
        return errCode;

    case BatSim_Err_Uart_Cannot_Connect:
        is_error = 1;
        msg_send(tr("模拟电池连接失败！请检查。\n error:串口连接失败"),MSG_ERR);
        return errCode;

    case BatSim_Err_VBat_Cannot_Connect:
        is_error = 1;
        msg_send(tr("模拟电池连接失败！请检查。\n error:未正确连接到所有的模拟电池"),MSG_ERR);
        return errCode;

    case BatSim_Err_VBat_Volt_Set_Error:
        is_error = 1;
        if(batSim->faultVolt!=0){
            msg_send( tr("模拟电池初始电压配置失败，\n电池箱%1，配置电压为 %2 mV，回读电压为 %3 mV")
                         .arg(batSim->faultIdx).arg(batSim->faultVoltSet).arg(batSim->faultVolt),MSG_ERR);
        }else{
            msg_send( tr("模拟电池初始电压配置失败，请检查连线"),MSG_ERR);
        }

        return errCode;

    case BatSim_Err_ResBox_Cannot_Connect:
        msg_send(tr("模拟电阻连接失败，请检查。"),MSG_ERR);
        return BatSim_Err_OK;

    case BatSim_Err_ResBox_Res_Set_Error:
        msg_send(tr("模拟电阻配置失败，请检查。"),MSG_ERR);
        return BatSim_Err_OK;

    case BatSim_Err_ResBox_OutPut_Error:
        msg_send(tr("模拟电阻输出失败，请检查。"),MSG_ERR);
        return BatSim_Err_OK;

    default:
        is_error = 1;
       msg_send(tr("模拟电池连接失败！\n error:其他未知错误"),MSG_ERR);
        break;
    }

    msg_send(tr("模拟电池初始化耗时:"));
    QString str[7];
    str[0] = tr("注册：%1ms").arg(batSim->timeCache[1] - batSim->timeCache[0]);
    str[1] = tr("串口连接：%1ms").arg(batSim->timeCache[2] - batSim->timeCache[1]);
    str[2] = tr("电池连接：%1ms").arg(batSim->timeCache[3] - batSim->timeCache[2]);
    str[3] = tr("电池配置：%1ms").arg(batSim->timeCache[4] - batSim->timeCache[3]);
    str[4] = tr("电阻连接：%1ms").arg(batSim->timeCache[5] - batSim->timeCache[4]);
    str[5] = tr("电阻配置：%1ms").arg(batSim->timeCache[6] - batSim->timeCache[5]);
    str[6] = tr("电阻输出：%1ms").arg(batSim->timeCache[7] - batSim->timeCache[6]);
    for(int i = 0; i<7; i++){
        if((batSim->timeCache[i+1] - batSim->timeCache[i])>0){
            msg_send(str[i]);
        }
    }

    return errCode;
}

int TestWorker::close_bat_sim()
{
    int res = 0;
    if(batSim && batSim->BatBoxClose != nullptr){
        batSim->batBoxRunStat = false;
        for(int idx = batSim->batId1; idx <= batSim->batId2; idx++){
            if(!batSim->BatBoxClose(idx)){
                res = BatSim_Err_VBat_Closs_Error;
                break;
            }
        }
    }
    return res;
}

int TestWorker::disconnect_bat_sim()
{
    if(batSim){
        batSim->batBoxRunStat = false;
        if(batSim->DeInitBatSim() == BatSim_Err_OK){
            msg_send(tr("模拟电池关闭成功。"),0);
        }else{
            msg_send(tr("模拟电池关闭失败，请检查线路。"),MSG_ERR);
        }
    }
    return 0;
}



void TestWorker::msg_send(QString text, int error)
{
    emit LogMsg(text, error);
}

int TestWorker::open_can()
{
    if (cfg.can.baudrate == "500K") {
        m_can->canSetBaudRate(CAN_500K);
    } else {
        m_can->canSetBaudRate(CAN_125K);
    }
    m_can->canSetMode(VCI_MODE_NORMAL);
    int status = m_can->Initialize(USBCAN2, 0, 0);
    if (status == STATUS_OK) {
        return 1;
    } else {
        return -1;
    }
}

int TestWorker::slotFlash() {
    is_error = 0;
    if (cfg.test.autoFlash) {
        if(cfg.test.flashx2){
            doFlashx2();
        }else{
            if (QFile::exists(cfg.binDir)) {
                if (!FirmwareManager::instance().ReadAndFlash(cfg.test.type, cfg.binDir, cpuids)) {
                    is_error = 1;
                    msg_send(tr("烧录出错!!!"), is_error);
                } else {
                    msg_send(tr("完成，等待启动..."));
                    QThread::msleep(2 * 1000);
                }
            } else {
                is_error = 1;
                msg_send(tr("烧录文件不存在!!!"), is_error);
            }
        }
    } else {
    }
    emit done(T_FLASH, is_error);
    return is_error;
}

int TestWorker::slotFlashOnly() {
    is_error = 0;

    if(cfg.test.flashx2){
        doFlashx2();
    }else{
        if (QFile::exists(cfg.binDir)) {
            if (!FirmwareManager::instance().ReadAndFlash(cfg.test.type, cfg.binDir, cpuids)) {
                is_error = 1;
                msg_send(tr("烧录出错!!!"), is_error);
            } else {
                msg_send(tr("完成，等待启动..."));
                QThread::msleep(2 * 1000);
            }
        } else {
            is_error = 1;
            msg_send(tr("烧录文件不存在!!!"), is_error);
        }
    }

//    emit done(T_FLASHONLY, is_error);
    return is_error;
}


void TestWorker::doFlashx2(){
    //检查jlink
    if(cfg.jlinkSn2.startsWith(cfg.jlinkSn1)){
        is_error = 1;
        msg_send(tr("未进行烧录，请不要将两块板配置为同一个jlink"), is_error);
    }
    //烧录底板
    if (QFile::exists(cfg.binDir2)) {
        msg_send("--->烧录底板...");
        msg_send(tr("芯片类型:%1,jlink序列号:%2,速率%3k")
                 .arg(cfg.test.type2)
                 .arg(cfg.jlinkSn2)
                 .arg(JLINK_SWD_SPEED));
        if (!FirmwareManager::instance().ReadAndFlash(cfg.test.type2, cfg.binDir2, cpuids2, cfg.jlinkSn2)) {
            is_error = 1;
            msg_send(tr("底板烧录出错!!!\n请检查jlink序列号选择、芯片型号、固件选取和连线后重试"), is_error);
        } else {
            msg_send(tr("底板烧录完成！"));
            QThread::msleep(2 * 1000);
        }
    } else {
        is_error = 1;
        msg_send(tr("烧录文件不存在!!!"), is_error);
    }

    //烧录上板
    if(!is_error){
        if (QFile::exists(cfg.binDir)) {
            msg_send("--->烧录上板...");
            msg_send(tr("芯片类型:%1,jlink序列号:%2,速率%3k")
                     .arg(cfg.test.type)
                     .arg(cfg.jlinkSn1)
                     .arg(JLINK_SWD_SPEED));
            if (!FirmwareManager::instance().ReadAndFlash(cfg.test.type, cfg.binDir, cpuids, cfg.jlinkSn1)) {
                is_error = 1;
                msg_send(tr("上板烧录出错!!!\n请检查jlink序列号选择、芯片型号、固件选取和连线后重试"), is_error);
            } else {
                msg_send(tr("上板烧录完成！"));
                QThread::msleep(2 * 1000);
            }
        } else {
            is_error = 1;
            msg_send(tr("烧录文件不存在!!!"), is_error);
        }
    }
}

void TestWorker::doFlashOnly(){
    frmSettings::load_config(cfg);
    this->slotFlashOnly();
}


void TestWorker::debug_progress()
{

    emit done(T_IDLE, 0);
}


bool TestWorker::isEepromErr()
{
    msg_send("eepRom和频繁重启测试...");

    bool snReadErr = false;
    bool eepRomErr = false;

    FOR_RETRY(3)
    {
        msg_send(tr("第%1次重启测试，请等待几秒...").arg(RETRY_TIMES_VALUE()+1));
        set_bmu_reset(current_addr);

        //保证延时时间充足
        myHelper::Sleep(2000);

        FOR_RETRY(READ_ALL_DATA_RETRY_TIMES)
        {
            read_bmu_all_data(current_addr, test_data);
        }

        for(int i = 0; i < 4; i ++)
        {
            QString str = QString("回读条码信息[%1]：%2").arg(i).arg("0x"+QString::number(test_data.SN[i], 16));
            if(test_data.SN[i] == 0xFFFF)
            {
                snReadErr = true;
                msg_send(str,1);
            }
            else
            {
                msg_send(str,0);
            }
        }
        //查看eepRom是否正常
        msg_send(tr("故障/告警状态位：0x%1").arg(test_data.Err,4, 16, QLatin1Char('0')),0);
        if(test_data.Err&0x0400)
        {
            msg_send(tr("疑似eepRom故障，无法写入eepRom或无法读取eepRom或未写入过任何数据的新eepRom"),1);
            eepRomErr = true;
        }
        else
        {
            msg_send(tr("eepRom正常"),0);
        }

        //考虑到有的板子可能没有写入条码，有的板子是新eepRom，这里仅两者都故障才算故障
        if(snReadErr && eepRomErr)
        {
            msg_send("测试失败",1);
            return true;
        }
    }

    msg_send("测试成功",0);
    return false;

}

