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

#define SLEEP_BY_CUT_POWER_SUPPLY   1

static QList<uint8_t> getRandomList(uint8_t totalNum)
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

TestWorker::TestWorker(QObject* parent) {
    Q_UNUSED(parent)
    m_can = new ECanClass();
    batSim = new Bat_Simulator;
    batSimRequire = false;

    //------test--------
//    current_vol_num = 52;
//    QList<uint8_t> lA = getRandomList(current_vol_num / 4 * 2);
//    QList<uint8_t> lB = getRandomList(current_vol_num / 4 * 2);
//    QList<uint8_t> lC = getRandomList(current_vol_num / 4 * 2);
//    QList<uint8_t> lD = getRandomList(current_vol_num / 4 * 2);

//    int cellNum = current_vol_num/4;
//    balCmdList.clear();


//    for(int idx = 0; idx < cellNum * 2; idx++)
//    {
//        QByteArray bArry;

//        bArry.push_back(uint8_t(lA.at(idx)%cellNum));
//        bArry.push_back(uint8_t(lB.at(idx)%cellNum));
//        bArry.push_back(uint8_t(lC.at(idx)%cellNum));
//        bArry.push_back(uint8_t(lD.at(idx)%cellNum));
//        bArry.push_back(uint8_t(lA.at(idx)/cellNum + 1));
//        bArry.push_back(uint8_t(lB.at(idx)/cellNum + 1));
//        bArry.push_back(uint8_t(lC.at(idx)/cellNum + 1));
//        bArry.push_back(uint8_t(lD.at(idx)/cellNum + 1));

//        balCmdList.append(bArry);
//    }

//    bmu52BalIdx_T idX_t;
//    bmu52Baldrc_T drX_t;

//    for(int i = 0;i<balCmdList.count();i++){
//        idX_t.bits.idxA = QByteArray(balCmdList.at(i)).at(0);
//        idX_t.bits.idxB = QByteArray(balCmdList.at(i)).at(1);
//        idX_t.bits.idxC = QByteArray(balCmdList.at(i)).at(2);
//        idX_t.bits.idxD = QByteArray(balCmdList.at(i)).at(3);
//        drX_t.bits.drcA = QByteArray(balCmdList.at(i)).at(4);
//        drX_t.bits.drcB = QByteArray(balCmdList.at(i)).at(5);
//        drX_t.bits.drcC = QByteArray(balCmdList.at(i)).at(6);
//        drX_t.bits.drcD = QByteArray(balCmdList.at(i)).at(7);
//        qDebug() << tr("-->第%1组均衡开启：通道A-%2 %3、通道B-%4 %5、通道C-%6 %7、通道D-%8 %9...")
//                         .arg(INDX_STR(i + 1))
//                         .arg(idX_t.bits.idxA+1,2).arg(drX_t.bits.drcA==1?"放电":"充电")
//                         .arg(idX_t.bits.idxB+1,2).arg(drX_t.bits.drcB==1?"放电":"充电")
//                         .arg(idX_t.bits.idxC+1,2).arg(drX_t.bits.drcC==1?"放电":"充电")
//                         .arg(idX_t.bits.idxD+1,2).arg(drX_t.bits.drcD==1?"放电":"充电");
//    }
    //------test--------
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
QByteArray TestWorker::sn_check(QString sn) {
    QByteArray sn_decode;
    //QRegExp r(QString("A([0-9]{4})S([0-9]{11})$"));
    QRegExp r(QString("B([0-9]{8}) ([0-9]{11})$"));
    //    sn = "B03020096 24030600091";
    int pos = r.indexIn(sn);
    if (pos >= 0) {
                qDebug() << r.matchedLength();  // 17

        qDebug() << r.capturedTexts();  //("A0320S19080701949", "0320", "19080701949")

//                qDebug() << r.cap(0);           //"A0320S19080701949"
//                qDebug() << r.cap(1);           //"0320"
//                qDebug() << r.cap(2);           //"19080701949"
//                qDebug() << r.pos(0);           // 9
//                qDebug() << r.pos(1);           // 10
//                qDebug() << r.pos(2);           // 15

        //4bits大版本号 - 1bytes小版本号 - 4bits编码大类 - 2bytes流水编号
        int ver = 0xB0000000;
        ver |= r.cap(1).midRef(0,2).toInt()<<20;
        ver |= r.cap(1).midRef(3,1).toInt()<<16;
        ver |= r.cap(1).midRef(4,4).toInt(nullptr, 16);
        sn_decode.append(char(ver>>24));
        sn_decode.append(char(ver>>16));
        sn_decode.append(char(ver>>8));
        sn_decode.append(char(ver>>0));

        int year = r.cap(2).midRef(1, 1).toInt(nullptr, 16);
        int month = r.cap(2).midRef(3, 1).toInt(nullptr, 16);
        int day = r.cap(2).midRef(4, 2).toInt();
        int count = r.cap(2).midRef(6, 5).toInt();
        if (year >= 0xA) {
            year = 0xA;
        }
        sn_decode.append(char((year << 4) | (month & 0xF)));
        sn_decode.append(char(day));
        sn_decode.append(char(count >> 8));
        sn_decode.append(char(count));
    }
    qDebug() << sn_decode.toHex();

    if (sn_decode.length() != 8) sn_decode.clear();
    return sn_decode;
}
int TestWorker::open_can() {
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

int TestWorker::close_bat_sim(){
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

int TestWorker::disconnect_bat_sim(){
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



void TestWorker::msg_send(QString text, int error) { emit LogMsg(text, error); }
/**
 * @brief 广播获取指拨及地址
 * @param addrs
 * @return
 */

void TestWorker::slotInit(QString serial_no) {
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
                    myHelper::Sleep(2 * 1000);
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
                myHelper::Sleep(2 * 1000);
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
            myHelper::Sleep(2 * 1000);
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
                myHelper::Sleep(2 * 1000);
            }
        } else {
            is_error = 1;
            msg_send(tr("烧录文件不存在!!!"), is_error);
        }
    }
}

void TestWorker::slotAIcheck() {

    //----------采样芯片静态功耗会用的变量---------------
    double batCurrForSP[64];
    double batVoltForSP[64];
    //----------------------------------------

    int retryCnt;

    set_afe_sleep(current_addr,false);

    if(cfg.test.batSimEn&&batSimRequire){
        msg_send(tr("当前在模拟电池环境下测试。"),MSG_OK);
        if(connect_bat_sim()!= BatSim_Err::BatSim_Err_OK){
            is_error = 1;
            // 输出
            emit done(T_EXIT, is_error);
            return;
        }
    }


    if(cfg.spSPChk && isSrcSpTest)
    {
        //电源静态功耗
        int retryCnt = 3;
        is_error = 1;
        while(retryCnt-->0)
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


#if SLEEP_BY_CUT_POWER_SUPPLY
    emit pldCtrlOn();
#endif
    int sleeptime = 1000;
    if(BMU_TYPE("BMU-KB52SA(液冷)"))
    {
        sleeptime = 1000;
    }
    else
    {
        sleeptime = 100;
    }

    if(cfg.test.calibration){
        // 只有液冷要校准
        msg_send(tr("校准开始..."));

        is_error = 0;

        retryCnt = 10;
        Pro1_cell_volt_calibration_clear(current_addr);
        msg_send(tr("等待afe芯片启动和采样稳定，%1s...").arg(retryCnt));
        while(retryCnt-->0){
            // 读取待测板 模拟量数据
            Sleep(1000);
        }

        double stdVolt = double(batSim->voltSet)/1000;
        double testVolt[2] = {3.0,3.6};
        double diff = 0;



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

            float volt,curr;
            QThread::msleep(50);
            batSim->SetVoltCurrent(idx,int(stdVolt*1000));

            int retryCnt = 5;
            while(retryCnt-->0){
                batSim->GetVoltCurrent(idx,volt,curr,stdVolt);
                if(fabs(stdVolt-double(volt))<=0.002){
                    break;
                }
            }
            if(retryCnt <= 0){
                is_error = 1;
                msg_send(tr("电压配置失败，配置为%1V，回读为%2V无法正常进行模拟量测试").arg(stdVolt).arg(volt),is_error);
                emit done(T_AI_CHK, is_error);
                return;
            }
        }


        // 读取待测板 模拟量数据
        retryCnt = 5;
        while(retryCnt-->0){
            // 读取待测板 模拟量数据
            Sleep(1000);
            memset(&test_data, 0, sizeof(test_data));
            read_bmu_all_data(current_addr, test_data);
        }

        for(int idx = 0; idx < current_vol_num; idx++){
            if(fabs(test_data.Ucell[idx] - stdVolt) > (cfg.spCaliDiff/1000))
            {
                msg_send(tr("校准前比对不通过，通道%1，差值:%2").arg(INDX_STR(idx + 1)).arg(VOLT_STR(fabs(test_data.Ucell[idx] - stdVolt))),is_error);
                is_error = 1;
            }
        }


        for(int idx = 0; idx < current_vol_num; idx++)
        {
            if(!Pro1_cell_volt_single_calibration(current_addr,idx,stdVolt,test_data.Ucell[idx])){
                is_error = 1;
                break;
            }
        }



        if(is_error){
            msg_send(tr("校准失败..."),is_error);
            emit done(T_EXIT, is_error);
            return;
        }else{
            // 读取待测板 模拟量数据
            retryCnt = 5;
            while(retryCnt-->0){
                // 读取待测板 模拟量数据
                Sleep(500);
                memset(&test_data, 0, sizeof(test_data));
                read_bmu_all_data(current_addr, test_data);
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

        msg_send(tr("模拟量测试开始..."));

        for(int i = 0; i < current_vol_num; i++)
        {
            if( test_data.voltCali[i] != 0 )
            {
                msg_send(tr("通道%1，校准参数：%2").arg(INDX_STR(i+1)).arg(VOLT_STR(test_data.voltCali[i])));
            }
        }

        //电压相关内容测区间内的最高电压和最低电压,包含0则重测校准电压
        for(int testCnt = 0; testCnt<2; testCnt++){

            memset(&bmu2_data, 0, sizeof(bmu2_data));

            for(int idx = 0; idx < current_vol_num; idx++){

                float volt,curr;
                QThread::msleep(50);
                batSim->SetVoltCurrent(idx,int(testVolt[testCnt]*1000));

                int retryCnt = 5;
                while(retryCnt-->0){
                    batSim->GetVoltCurrent(idx,volt,curr,testVolt[testCnt]);
                    if(fabs(testVolt[testCnt]-double(volt))<=0.002){
                        //电压稳定
                        //batSim->GetVoltCurrent(idx,volt,curr,testVolt[testCnt]);
                        bmu2_data.Ucell[idx] = QString::number(volt,'f',4).toDouble();
                        bmu2_data.Udc += bmu2_data.Ucell[idx];
                        //msg_send(tr("正常 retryCnt:%1 id:%2 abs:%3").arg(retryCnt).arg(idx+1).arg(fabs(testVolt[testCnt]-double(volt))),1);
                        break;
                    }
                    msg_send(tr("延迟 retryCnt:%1 id:%2 abs:%3").arg(retryCnt).arg(idx+1).arg(fabs(testVolt[testCnt]-double(volt))));
                    //Sleep(1000);
                }
                if(retryCnt <= 0){
                    is_error = 1;
                    msg_send(tr("电压配置失败，配置为%1V，回读为%2V无法正常进行模拟量测试").arg(testVolt[testCnt]).arg(volt),is_error);
                    emit done(T_AI_CHK, is_error);
                    return;
                }
//                batVoltForSP[idx] = QString::number(volt,'f',4).toDouble();
//                batCurrForSP[idx] = QString::number(curr,'f',6).toDouble();
            }

            msg_send(tr("模拟电池电压配置为：%1mV,回读平均值：%2mV").arg(testVolt[testCnt]*1000).arg(bmu2_data.Udc/current_vol_num));
            msg_send(tr("待测板读取模拟量..."));


            int retryCnt = 5;
            while(retryCnt-->0){
                // 读取待测板 模拟量数据
                Sleep(1000);
                memset(&test_data, 0, sizeof(test_data));
                read_bmu_all_data(current_addr, test_data);
            }

            // 二者比较是否在合格范围
            diff = fabs(test_data.Udc - bmu2_data.Udc);
            do {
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
            } while (0);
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

        // 温度判定 1.范围合格，2.差值合格
        bmu2_data.Tpole[0] = cfg.bsTempSet;
        bmu2_data.Tpole[1] = cfg.bsTempSet;
        for(int idx = 0; idx < current_temp_num; idx++){
            bmu2_data.Tcell[idx] = cfg.bsTempSet;
        }
        for (int i = 0; i < current_temp_num; i++) {
            do {
    //            bmu2_data.Tcell[i] = 25.0f;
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
            } while (0);

            add_report(tr("%1#温度").arg(i + 1),TEMP_STR(bmu2_data.Tcell[i]),TEMP_STR(test_data.Tcell[i]),TEMP_STR(diff),is_error);
        }
        for (int i = 0; i < 2; i++) {
            do {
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
            } while (0);

            add_report(tr("%1#极柱温度").arg(i + 1),TEMP_STR(bmu2_data.Tpole[i]),TEMP_STR(test_data.Tpole[i]),TEMP_STR(diff),is_error);
        }

        for(int idx = 0; idx < current_vol_num; idx++){

            float volt,curr;
            QThread::msleep(50);
            batSim->SetVoltCurrent(idx,int(stdVolt*1000));

            int retryCnt = 5;
            while(retryCnt-->0){
                batSim->GetVoltCurrent(idx,volt,curr,stdVolt);
                if(fabs(stdVolt-double(volt))<=0.002){
                    break;
                }
            }
            if(retryCnt <= 0){
                is_error = 1;
                msg_send(tr("电压配置失败，配置为%1V，回读为%2V无法正常进行模拟量测试").arg(stdVolt).arg(volt),is_error);
                emit done(T_AI_CHK, is_error);
                return;
            }
        }

    }else{

        read_bmu_all_data(current_addr, test_data);
        for(int i = 0; i < current_vol_num; i++)
        {
            if( test_data.voltCali[i] != 0 )
            {
                msg_send(tr("通道%1，校准参数：%2").arg(INDX_STR(i+1)).arg(VOLT_STR(test_data.voltCali[i])));
            }
        }
        msg_send(tr("模拟量测试开始..."));

        is_error = 0;

        if(cfg.test.batSimEn){
            double stdVolt = double(batSim->voltSet)/1000;

            msg_send(tr("配置基准电压 %1V...").arg(stdVolt),is_error);



            for(int idx = 0; idx < current_vol_num; idx++)
            {

                float volt,curr;
                QThread::msleep(50);
                batSim->SetVoltCurrent(idx,int(stdVolt*1000));

                int retryCnt = 5;
                while(retryCnt-->0){
                    batSim->GetVoltCurrent(idx,volt,curr,stdVolt);
                    if(fabs(stdVolt-double(volt))<=0.002){
                        //电压稳定

                        bmu2_data.Ucell[idx] = QString::number(volt,'f',4).toDouble();
                        bmu2_data.Udc += bmu2_data.Ucell[idx];
                        break;
                    }
                }
                if(retryCnt <= 0){
                    is_error = 1;
                    msg_send(tr("电压配置失败，配置为%1V，回读为%2V无法正常进行模拟量测试").arg(stdVolt).arg(volt),is_error);
                    emit done(T_AI_CHK, is_error);
                    return;
                }
            }

        }

        // 读取待测板 模拟量数据
        memset(&test_data, 0, sizeof(test_data));
        memset(&bmu2_data, 0, sizeof(bmu2_data));
        read_bmu_all_data(current_addr, test_data);

        int retryCnt = 10;

        msg_send(tr("等待afe芯片启动和采样稳定，%1s...").arg(retryCnt*sleeptime /1000 ));
        while(retryCnt-->0){
            // 读取待测板 模拟量数据
            Sleep(sleeptime);
            memset(&test_data, 0, sizeof(test_data));
            read_bmu_all_data(current_addr, test_data);
        }

                // 读取标准板2 模拟量数据
        if(cfg.test.batSimEn){
            //模拟电池数据代替标准板2
            for(int idx = 0; idx < current_vol_num; idx++){
                float volt = 0;
                float curr = 0;
                batSim->GetVoltCurrent(idx,volt,curr);
                bmu2_data.Ucell[idx] = QString::number(volt,'f',4).toDouble();
                bmu2_data.Udc += bmu2_data.Ucell[idx];
//                batVoltForSP[idx] = QString::number(volt,'f',4).toDouble();
//                batCurrForSP[idx] = QString::number(curr,'f',6).toDouble();
            }



            bmu2_data.Tpole[0] = cfg.bsTempSet;
            bmu2_data.Tpole[1] = cfg.bsTempSet;
            for(int idx = 0; idx < current_temp_num; idx++){
                bmu2_data.Tcell[idx] = cfg.bsTempSet;
            }

        }else{
            retryCnt = 5;
            while(retryCnt-->0){
                // 读取待测板 模拟量数据
                Sleep(sleeptime);
                read_bmu_all_data(0x02, bmu2_data);
            }

        }


        // 二者比较是否在合格范围
        double diff = fabs(test_data.Udc - bmu2_data.Udc);

        do {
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
        } while (0);

        add_report(tr("总电压"),VOLT_STR(bmu2_data.Udc),VOLT_STR(test_data.Udc),VOLT_STR(diff),is_error);

        // 电压判定 1.范围合格，2.差值合格
        for (int i = 0; i < current_vol_num; i++) {
            do {
                if ((test_data.Ucell[i] < cfg.min_u_cell) || (test_data.Ucell[i] > cfg.max_u_cell)) {
                    is_error = 1;
                    msg_send(tr("电压%1[不在范围内]: 待测值%2, 标准值%3").arg(INDX_STR(i + 1)).arg(VOLT_STR(test_data.Ucell[i])).arg(VOLT_STR(bmu2_data.Ucell[i])), is_error);
                    break;
                }
                diff = fabs(test_data.Ucell[i] - bmu2_data.Ucell[i]);
                if (diff > cfg.diff_u_cell) {
                    is_error = 1;
                    msg_send(tr("电压%1[异常]: 待测值%2, 标准值%3,差值 %4").arg(INDX_STR(i + 1)).arg(VOLT_STR(test_data.Ucell[i])).arg(VOLT_STR(bmu2_data.Ucell[i])).arg(VOLT_STR(diff)), is_error);
                    break;
                }
                msg_send(tr("电压%1合格：待测值%2, 标准值%3,差值 %4").arg(INDX_STR(i + 1)).arg(VOLT_STR(test_data.Ucell[i])).arg(VOLT_STR(bmu2_data.Ucell[i])).arg(VOLT_STR(diff)));
                is_error = 0;
            } while (0);

            add_report(tr("%1#电压").arg(i + 1),VOLT_STR(bmu2_data.Ucell[i]),VOLT_STR(test_data.Ucell[i]),VOLT_STR(diff),is_error);

        }

        // 温度判定 1.范围合格，2.差值合格
        for (int i = 0; i < current_temp_num; i++) {
            do {
                bmu2_data.Tcell[i] = 25.0f;
                if ((test_data.Tcell[i] < cfg.min_t_cell) || (test_data.Tcell[i] > cfg.max_t_cell)) {
                    is_error = 1;
                    msg_send(tr("温度%1[不在范围内]: 待测值%2, 标准值%3").arg(INDX_STR(i + 1)).arg(TEMP_STR(test_data.Tcell[i])).arg(TEMP_STR(bmu2_data.Tcell[i])).arg(TEMP_STR(diff)), is_error);
                    break;
                }
                diff = fabs(test_data.Tcell[i] - bmu2_data.Tcell[i]);
                if (diff > cfg.diff_t_cell) {
                    is_error = 1;
                    msg_send(tr("电芯温度%1[异常]: 待测值%2, 标准值%3,差值 %4").arg(INDX_STR(i + 1)).arg(test_data.Tcell[i]).arg(bmu2_data.Tcell[i]).arg(diff), is_error);
                    break;
                }
                is_error = 0;
                msg_send(tr("电芯温度%1合格：待测值%2, 标准值%3, 差值 %4").arg(INDX_STR(i + 1)).arg(TEMP_STR(test_data.Tcell[i])).arg(TEMP_STR(bmu2_data.Tcell[i])).arg(TEMP_STR(diff)), is_error);
            } while (0);

            add_report(tr("%1#温度").arg(i + 1),
                       TEMP_STR(bmu2_data.Tcell[i]),TEMP_STR(test_data.Tcell[i]),TEMP_STR(diff),is_error);
        }
        for (int i = 0; i < 2; i++) {
            do {
                bmu2_data.Tpole[i] = cfg.bsTempSet;
                diff = fabs(test_data.Tpole[i] - bmu2_data.Tpole[i]);
                if (diff > cfg.diff_t_cell) {
                    is_error = 1;
                    msg_send(tr("极柱温度%1[异常]:%2,%3,差值 %4").arg(INDX_STR(i + 1)).arg(test_data.Tpole[i]).arg(bmu2_data.Tpole[i]).arg(diff), is_error);
                    break;
                }
                is_error = 0;
                msg_send(tr("极柱温度%1合格:待测值%2,标准值%3,差值 %4").arg(INDX_STR(i + 1)).arg(TEMP_STR(test_data.Tpole[i])).arg(TEMP_STR(bmu2_data.Tpole[i])).arg(TEMP_STR(diff)),MSG_OK);
            } while (0);

            add_report(tr("%1#极柱温度").arg(i + 1),
                       TEMP_STR(bmu2_data.Tpole[i]),TEMP_STR(test_data.Tpole[i]),TEMP_STR(diff),is_error);
        }



    }

    if(cfg.spSPChk&&cfg.test.batSimEn)
    {
        msg_send(tr("AFE采样芯片静态功耗测试..."),0);
        double tempSum = 0;

        for(int iii = 0; iii < 3; iii++)
        {
            for(int idx = 0; idx < current_vol_num; idx++){
                float volt = 0;
                float curr = 0;
                batSim->GetVoltCurrent(idx,volt,curr);;
                batCurrForSP[idx] = QString::number(curr,'f',6).toDouble();
                tempSum += batCurrForSP[idx];
            }
        }
        test_data.spBatPow_mA = tempSum/current_vol_num/3;
        msg_send(tr("AFE采样芯片静态功耗为： %1 mA").arg(test_data.spBatPow_mA),0);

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
#if SLEEP_BY_CUT_POWER_SUPPLY
    emit pldCtrlOff();
#else
    set_afe_sleep(current_addr,true);
#endif

        int retryCnt = 10;
        msg_send(tr("等待afe芯片完全休眠，%1s...").arg(retryCnt));
        while(retryCnt-->0){
            Sleep(1000);
        }

        for(int idx = 0; idx < current_vol_num; idx++){
            float volt = 0;
            float curr = 0;
            float temp[3] = {0};
            for(int i = 0; i < 4; i++)
            {
                batSim->GetVoltCurrent(idx,volt,temp[i]);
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

#if SLEEP_BY_CUT_POWER_SUPPLY
    emit pldCtrlOn();
#else
    set_afe_sleep(current_addr,false);
#endif

        retryCnt = 10;
        msg_send(tr("等待afe芯片完全唤醒，%1s...").arg(retryCnt));
        while(retryCnt-->0){
            Sleep(1000);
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
            Sleep(200);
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

    if((BMU_TYPE("BMU-KB16SA+(并充)")||BMU_TYPE("BMU-KB52SA(液冷)"))
            &&(sn_code.length() != 0)){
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
            // 输出
            emit done(T_EXIT, is_error);
            return;
        }
    }

    if(BMU_TYPE("BMU-KB52SA(液冷)")){

        balCmdList.clear();
        int cellNum = current_vol_num/4;

        if(cellNum <= 0 || cellNum > 16)
        {
            is_error = 1;
            // 输出
            emit done(T_EXIT, is_error);
            msg_send(tr("通道数量不正确，不进行均衡测试"),is_error);
            return;
        }

        if(cfg.chkRandomBal)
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

        double test_current[4] = {0};
        //double test_volt[4] = {0};
        QList<double> CountCurList[4];
        QList<double> CheckSelfCurList[4];

        QList<double> CountCurListTemp[4];
        QList<double> CheckSelfCurListTemp[4];

        double CheckCurSlefSum[4];
        double CountCurSum[4];

        double CheckCurSlefAvg[4];
        double CountCurAvg[4];

        int idxErrorFlag[4];
        uint16_t FilterNum = 1;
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

            set_bal_stop();
            Sleep(200);

            msg_send(tr("-->第%1组均衡开启：通道A-%2 %3、通道B-%4 %5、通道C-%6 %7、通道D-%8 %9...")
                     .arg(INDX_STR(i + 1))
                     .arg(idX_t.bits.idxA+1,2).arg(drX_t.bits.drcA==1?"放电":"充电")
                     .arg(idX_t.bits.idxB+1,2).arg(drX_t.bits.drcB==1?"放电":"充电")
                     .arg(idX_t.bits.idxC+1,2).arg(drX_t.bits.drcC==1?"放电":"充电")
                     .arg(idX_t.bits.idxD+1,2).arg(drX_t.bits.drcD==1?"放电":"充电"),0);
            QElapsedTimer  tms;
            tms.start();
            int cnt = cfg.cnt_balance;

            do{
                for(int idx = 0; idx < 4; idx++){
                   CountCurList[idx].clear();
                   CheckSelfCurList[idx].clear();
                   CheckCurSlefAvg[idx] = 0;
                   CountCurAvg[idx] = 0;
                   CheckCurSlefSum[idx] = 0;
                   CountCurSum[idx] = 0;
                   idxErrorFlag[idx] = 1;
                }

                time_t test_timeout = time(nullptr) + cfg.test.delayBalance;


                set_bal_stop();
                Sleep(200);
                set_bal_start(current_addr, 0x88, idX_t, drX_t);
                while (!isStop && (time(nullptr) < test_timeout)){

                    is_error = 0;
                    float fVolt[4];
                    float fCurrent[4];

                    memset(&test_data, 0, sizeof(test_data));
                    memset(&test_current, 0, sizeof(test_current));

                    // 读取待测板 模拟量数据
                    read_bmu_all_data(current_addr, test_data);
                    if(  fabs(test_data.BalI52[0])<=cfg.min_balance_i
                       ||fabs(test_data.BalI52[1])<=cfg.min_balance_i
                       ||fabs(test_data.BalI52[2])<=cfg.min_balance_i
                       ||fabs(test_data.BalI52[3])<=cfg.min_balance_i){
                        //无效读取
                        continue;
                    }

                    for(int idx = 0; idx < 4; idx++){

                        if(idxErrorFlag[idx] == 0){
                            continue;
                        }
                        int chId = (idx*13 + ((idX_t.word>>(idx*4))&0x0f));
                        int chgMd  = (drX_t.bytes>>(idx*2))&0x03;
                        int retryCnt = 100;
                        while(retryCnt-->0){
                            //读模拟电池电流
                            fCurrent[idx] = fabs(test_data.BalI52[3-idx])*1001;
                            if(test_data.BalI52[idx]<0){
                                fCurrent[idx] = 0-fCurrent[idx];
                            }else{
                                fCurrent[idx] = fabs(fCurrent[idx]);
                            }
                            if(fabs(fCurrent[idx])>=(cfg.min_balance_i*1000)){
                                break;
                            }
                        }
                        if(retryCnt <= 0){
                            is_error = 1;
                            msg_send(tr("读取模拟电池电流失败-->通道%1,测量电流 %2,自检电流：%3")
                                                                 .arg(INDX_STR(chId + 1))
                                                                 .arg(QString::number(fCurrent[idx]/1000,'f',2).toDouble())
                                                                 .arg(test_data.BalI52[idx]),1);
                            emit done(T_EXIT, is_error);
                            return;
                        }


                        test_current[idx] = QString::number(fCurrent[idx]/1000,'f',2).toDouble();

                        if (fabs(test_data.BalI52[idx]) > 0.5
                         && fabs(test_current[idx]) > 0.5
                         && fabs(test_data.BalI52[idx]) < 5
                         && fabs(test_current[idx]) < 5) {

                            CountCurList[idx].append(test_current[idx]);
                            CheckSelfCurList[idx].append(test_data.BalI52[idx]);

                            if(FilterNum == 1){
                                CheckCurSlefAvg[idx] = test_data.BalI52[idx];
                                CountCurAvg[idx] = test_current[idx];

                                idxErrorFlag[idx] = 0;

                                if (0x01 == chgMd) {
                                    // 放电
                                    if ((CountCurAvg[idx] < cfg.min_balance_i) || (CountCurAvg[idx] > (cfg.max_balance_i))) {
                                        //qDebug() << (QString("通道%1 充电均衡[异常],测量电流 %2").arg(chId).arg(CountCurAvg[idx]));
                                        idxErrorFlag[idx] = 1;
                                    }
                                    // 待测板本身检测 均衡通道为1,均衡电流>3A;
                                    if (CheckCurSlefAvg[idx] < cfg.min_balance_i) {
                                        //qDebug() << (QString("通道%1 充电均衡自检[异常],自检电流 %2").arg(chId).arg(CheckCurSlefAvg[idx]));
                                        idxErrorFlag[idx] = 1;
                                    }
                                }else if (0x02 == chgMd){
                                    // 充电
                                    if ((CountCurAvg[idx] > -cfg.min_balance_i) || (CountCurAvg[idx] < (-cfg.max_balance_i))) {
                                        //qDebug() << (QString("通道%1 放电均衡[异常],测量电流 %2").arg(chId).arg(CountCurAvg[idx]));
                                        idxErrorFlag[idx] = 1;
                                    }
                                    // 待测板本身检测 均衡通道为1,均衡电流>3A;
                                    if (CheckCurSlefAvg[idx] > -cfg.min_balance_i) {
                                        //qDebug() << (QString("通道%1 充电均衡自检[异常],自检电流 %2").arg(chId).arg(CheckCurSlefAvg[idx]));
                                        idxErrorFlag[idx] = 1;
                                    }
                                }


                                if(idxErrorFlag[idx]){
                                    qDebug() << QString("通道%1").arg (chId + 1);
                                    qDebug() << "计算电流_40" << CountCurList[idx];
                                    qDebug() << "自检电流_40" << CheckSelfCurList[idx];
                                }else{
                                    qDebug() << (QString("---------通道%1 充电均衡[合格]").arg(chId + 1));
                                }

                                CountCurList[idx].clear();
                                CheckSelfCurList[idx].clear();
                            }else{
                                if (CountCurList[idx].count() >= FilterNum) {
                                    std::sort(CountCurList[idx].begin(), CountCurList[idx].end());
                                    std::sort(CheckSelfCurList[idx].begin(), CheckSelfCurList[idx].end());

                                    CheckCurSlefSum[idx] = 0;
                                    CountCurSum[idx] = 0;

                                    for (int i = 0; i < (FilterNum/2); ++i) {
                                        CountCurSum[idx] += CountCurList[idx][i + (FilterNum/4)];
                                        CheckCurSlefSum[idx] += CheckSelfCurList[idx][i + (FilterNum/4)];
                                    }

                                    CheckCurSlefAvg[idx] = CheckCurSlefSum[idx] / (FilterNum/2);
                                    CountCurAvg[idx] = CountCurSum[idx] / (FilterNum/2);

                                    idxErrorFlag[idx] = 0;

                                    if (0x01 == chgMd) {
                                        // 放电
                                        if ((CountCurAvg[idx] < cfg.min_balance_i) || (CountCurAvg[idx] > (cfg.max_balance_i))) {
                                            //qDebug() << (QString("通道%1 充电均衡[异常],测量电流 %2").arg(chId).arg(CountCurAvg[idx]));
                                            idxErrorFlag[idx] = 1;
                                        }
                                        // 待测板本身检测 均衡通道为1,均衡电流>3A;
                                        if (CheckCurSlefAvg[idx] < cfg.min_balance_i) {
                                            //qDebug() << (QString("通道%1 充电均衡自检[异常],自检电流 %2").arg(chId).arg(CheckCurSlefAvg[idx]));
                                            idxErrorFlag[idx] = 1;
                                        }
                                    }else if (0x02 == chgMd){
                                        // 充电
                                        if ((CountCurAvg[idx] > -cfg.min_balance_i) || (CountCurAvg[idx] < (-cfg.max_balance_i))) {
                                            //qDebug() << (QString("通道%1 放电均衡[异常],测量电流 %2").arg(chId).arg(CountCurAvg[idx]));
                                            idxErrorFlag[idx] = 1;
                                        }
                                        // 待测板本身检测 均衡通道为1,均衡电流>3A;
                                        if (CheckCurSlefAvg[idx] > -cfg.min_balance_i) {
                                            //qDebug() << (QString("通道%1 充电均衡自检[异常],自检电流 %2").arg(chId).arg(CheckCurSlefAvg[idx]));
                                            idxErrorFlag[idx] = 1;
                                        }
                                    }


                                    if(idxErrorFlag[idx]){
                                        qDebug() << QString("通道%1").arg (chId + 1);
                                        qDebug() << "计算电流_40" << CountCurList[idx];
                                        qDebug() << "自检电流_40" << CheckSelfCurList[idx];
                                    }else{
                                        qDebug() << (QString("---------通道%1 充电均衡[合格]").arg(chId + 1));
                                    }

                                    CountCurList[idx].clear();
                                    CheckSelfCurList[idx].clear();
                                }
                            }

                        }else{

                        }
                        is_error |= idxErrorFlag[idx];
                    }
                    if (is_error == 0) {
                        cnt = 1;break;
                    }
                }
            } while (--cnt);

            for(int idx = 0; idx < 4; idx++){

                int chId = (idx*13 + ((idX_t.word>>(idx*4))&0x0f));
                int chgMd  = (drX_t.bytes>>(idx*2))&0x03;
                msg_send(tr("通道%1 %2均衡%3,测量电流 %4A,自检电流：%5A")
                             .arg(INDX_STR(chId + 1))
                             .arg((chgMd == 0x01 ? tr("放电") : tr("充电")))
                             .arg((idxErrorFlag[idx] ? tr("[异常]") : tr("合格")))
                             .arg(CURR_STR(CountCurAvg[idx]))
                             .arg(CURR_STR(CheckCurSlefAvg[idx])),idxErrorFlag[idx]);

                add_report(tr("%1#%2均衡").arg(chId + 1).arg((chgMd == 0x01 ? tr("放电") : tr("充电"))),
                           CURR_STR(CountCurAvg[idx]),CURR_STR(CheckCurSlefAvg[idx]),idxErrorFlag[idx]);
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

        QList<double> CountCurList[16];
        QList<double> CheckSelfCurList[16];

        QList<double> CountCurListTemp[16];
        QList<double> CheckSelfCurListTemp[16];

        double CheckCurSlefSum[16];
        double CountCurSum[16];

        double CheckCurSlefAvg[16];
        double CountCurAvg[16];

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
                   CountCurList[idx].clear();
                   CheckSelfCurList[idx].clear();
                   CheckCurSlefAvg[idx] = 0;
                   CountCurAvg[idx] = 0;
                   CheckCurSlefSum[idx] = 0;
                   CountCurSum[idx] = 0;
                   idxErrorFlag[idx] = 1;
                }



                test_timeout = time(nullptr) + cfg.test.delayBalance;

                QThread::msleep(250);
                set_bal_start(current_addr,MODE_MANU,testCh);

                do {

                    is_error = 0;
                    memset(&test_data, 0, sizeof(test_data));
                    memset(&bmu1_data, 0, sizeof(bmu1_data));
                    memset(&bmu2_data, 0, sizeof(bmu2_data));
                    // 读取待测板 模拟量数据
                    read_bmu_all_data(current_addr, test_data);
                    // 读取标准板1 模拟量数据
                    read_bmu_all_data(0x01, bmu1_data);
                    // 读取标准板2 模拟量数据
                    read_bmu_all_data(0x02, bmu2_data);

                    QThread::msleep(150);

                    //qDebug()<<QString("---------------第 %1 组数据：").arg(CountCurList[i].count());
                    for(int idx = i; idx < current_vol_num; idx+=2){
                        if(idxErrorFlag[idx] == 0){
                            continue;
                        }
                        int chId = (idx);
                        if(cfg.test.batSimEn){
                            float fVolt = 0;
                            float fCurrent = 0;
                            //读模拟电池电流
                            batSim->GetVoltCurrent(chId , fVolt, fCurrent);
                            test_current[idx] = QString::number(fCurrent/1000,'f',2).toDouble();
                        }else{
                            test_current[idx] = (bmu2_data.Ucell[idx] - bmu1_data.Ucell[idx]) * 1000 / (cfg.test.resFixValue);
                            //qDebug() << idx+1 << test_data.BalIchA00[idx] << test_current[idx];
                        }

                        if (test_data.BalIchA00[idx] > 0.5 && test_current[idx] > 0.5 && test_data.BalIchA00[idx] < 5.0 && test_current[idx] < 5.0) {

                            CountCurList[idx].append(test_current[idx]);
                            CheckSelfCurList[idx].append(test_data.BalIchA00[idx]);

                            if (CountCurList[idx].count() >= FilterNum) {
                                std::sort(CountCurList[idx].begin(), CountCurList[idx].end());
                                std::sort(CheckSelfCurList[idx].begin(), CheckSelfCurList[idx].end());

                                CheckCurSlefSum[idx] = 0;
                                CountCurSum[idx] = 0;

                                for (int i = 0; i < (FilterNum/2); ++i) {
                                    CountCurSum[idx] += CountCurList[idx][i + (FilterNum/4)];
                                    CheckCurSlefSum[idx] += CheckSelfCurList[idx][i + (FilterNum/4)];
                                }

                                CheckCurSlefAvg[idx] = CheckCurSlefSum[idx] / (FilterNum/2);
                                CountCurAvg[idx] = CountCurSum[idx] / (FilterNum/2);


                                qDebug() << " 平均计算电流" << CountCurAvg[idx] << "  平均自检电流" << CheckCurSlefAvg[idx];

                                idxErrorFlag[idx] = 0;
                                // 充电
                                if ((CountCurAvg[idx] < cfg.min_balance_i) || (CountCurAvg[idx] > (cfg.max_balance_i))) {
                                    qDebug() << (QString("通道%1 充电均衡[异常],测量电流 %2").arg(idx + 1).arg(CountCurAvg[idx]));
                                    idxErrorFlag[idx] = 1;
                                }
                                // 待测板本身检测 均衡通道为1,均衡电流>3A;
                                if (CheckCurSlefAvg[idx] < cfg.min_balance_i) {
                                    qDebug() << (QString("通道%1 充电均衡自检[异常],自检电流 %2").arg(idx + 1).arg(CheckCurSlefAvg[idx]));
                                    idxErrorFlag[idx] = 1;
                                }

                                if(idxErrorFlag[idx]){
                                    qDebug() << QString("通道%1").arg (idx+1);
                                    qDebug() << "计算电流_40" << CountCurList[idx];
                                    qDebug() << "自检电流_40" << CheckSelfCurList[idx];
                                }else{
                                    qDebug() << (QString("---------通道%1 充电均衡[合格]").arg(idx + 1));
                                }


                                CountCurList[idx].clear();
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
                             .arg(CURR_STR(CountCurAvg[idx]))
                             .arg(CURR_STR(CheckCurSlefAvg[idx]))
                         ,idxErrorFlag[idx]);

                add_report(tr("%1#%2均衡").arg(idx + 1).arg("充电"),
                           CURR_STR(CountCurAvg[idx]),CURR_STR(CheckCurSlefAvg[idx]),idxErrorFlag[idx]);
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

        QList<double> CountCurList;
        QList<double> CheckSelfCurList;

        QList<double> CountCurListTemp;
        QList<double> CheckSelfCurListTemp;

        double CheckCurSlefSum = 0;
        double CountCurSum = 0;

        double CheckCurSlefAvg = 0;
        double CountCurAvg = 0;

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

                CountCurList.clear();
                CheckSelfCurList.clear();

                CheckCurSlefAvg = 0;
                CountCurAvg = 0;

                test_timeout = time(nullptr) + cfg.test.delayBalance;
                is_error = 1;

                set_bal_start(current_addr,MODE_MANU,test_index,charge_mode);

                do {
                    Sleep(50);
                    memset(&test_data, 0, sizeof(test_data));

                    // 读取待测板 模拟量数据
                    read_bmu_all_data(current_addr, test_data);

                    int retryCnt = 5;
                    float fVolt,fCurrent;
                    int batIdx = test_index;
                    while(retryCnt-->0){
                        //读模拟电池电流
                        if((batSim->GetVoltCurrent(batIdx , fVolt, fCurrent))
                            && fabs(fCurrent)>=200.0){
                            break;
                        }
                    }

                    test_current = double(-fCurrent/1000);
                    // msg_send(tr("标准电流：%1为%2").arg(INDX_STR(batIdx)).arg(test_current),MSG_OK);

                    if (fabs(test_data.BalanceIa) > 0.5 && fabs(test_current) > 0.5 && fabs(test_data.BalanceIa) < 5.0 && fabs(test_current) < 5.0) {
                        CountCurList.append(test_current);
                        CheckSelfCurList.append(test_data.BalanceIa);

                        if (CountCurList.count() >= FilterNum) {
                            std::sort(CountCurList.begin(), CountCurList.end());
                            std::sort(CheckSelfCurList.begin(), CheckSelfCurList.end());

                            CountCurListTemp.clear();
                            CheckSelfCurListTemp.clear();

                            CheckCurSlefSum = 0;
                            CountCurSum = 0;

                            for (int i = 0; i < (FilterNum/2); ++i) {
                                CountCurListTemp.append(CountCurList[i + (FilterNum/4)]);
                                CheckSelfCurListTemp.append(CheckSelfCurList[i + (FilterNum/4)]);

                                CountCurSum += CountCurList[i + (FilterNum/4)];
                                CheckCurSlefSum += CheckSelfCurList[i + (FilterNum/4)];
                            }

                            CountCurList.clear();
                            CheckSelfCurList.clear();

                            CheckCurSlefAvg = CheckCurSlefSum / (FilterNum/2);
                            CountCurAvg = CountCurSum / (FilterNum/2);
                        } else {
                            continue;
                        }

                    } else {
                        continue;
                    }

                    qDebug() << " 平均计算电流" << CountCurAvg << "  平均自检电流" << CheckCurSlefAvg;

                    if (1 == charge_mode) {
                        // 放电,上限不超过下限2A
                        if ((CountCurAvg > -cfg.min_balance_i) || (CountCurAvg < -(cfg.max_balance_i))) {
                            qDebug() << (QString("通道%1 放电均衡[异常],测量电流 %2").arg(test_index + 1).arg(CountCurAvg));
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
                        if ((CountCurAvg < cfg.min_balance_i) || (CountCurAvg > (cfg.max_balance_i))) {
                            qDebug() << (QString("通道%1 充电均衡[异常],测量电流 %2").arg(test_index + 1).arg(CountCurAvg));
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
                         .arg(CURR_STR(CountCurAvg))
                         .arg(CURR_STR(CheckCurSlefAvg)),
                     is_error);
            add_report(tr("%1#%2均衡").arg(test_index + 1).arg(((1 == charge_mode) ? tr("放电") : tr("充电"))),
                       CURR_STR(CountCurAvg),CURR_STR(CheckCurSlefAvg),is_error);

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
        if(cfg.chkNoFireTest)
        {
            emit done(T_IO_CHK, false);
        }

        memset(&test_data, 0, sizeof(test_data));
        read_bmu_all_data(current_addr, test_data);
        init_status = (test_data.Status >> 2) & 0x3;

        uint8_t target_status = (~init_status) & 0x3;
        qDebug() << tr("init_status %1 test_data.Status %2 target_status %3").arg(init_status, 2, 16).arg(test_data.Status, 4, 16).arg(target_status, 2, 16);
        // qDebug() << "目标状态：" << QString::number(target_status, 16);
        const int wait = cfg.test.delayAct;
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
            Sleep(100);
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

                int retryCnt = 0;
                while(retryCnt++ < 20)
                {
                    Pro0_set_fan_ctrl(current_addr,fanTestPwm[i]);
                    Sleep(500);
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
                                .arg(retryCnt).arg(test_data.u8Fan1Pwm).arg(test_data.u8Fan2Pwm);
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

            int retryCnt = 0;
            QString res[3];
            while(retryCnt++ < 2)
            {
                msg_send(tr("    第%1次发送地址线自测指令").arg(retryCnt));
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

void TestWorker::doFlashOnly(){
    frmSettings::load_config(cfg);
    this->slotFlashOnly();
}


void TestWorker::debug_progress()
{

    emit done(T_IDLE, 0);
}
