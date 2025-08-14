#include "frmsettings.h"
#include <QDebug>
#include <QScrollBar>
#include <QSettings>
#include <myHelper.h>
#include "FirmwareManager.h"
#include "ui_frmsettings.h"

frmSettings::frmSettings(QWidget* parent) : QDialog(parent), ui(new Ui::frmSettings) {
    ui->setupUi(this);

    foreach (QGroupBox* box, this->findChildren<QGroupBox*>()) {
        ui->listCategories->addItem(box->title());
        ui->listCategories->item(ui->listCategories->count() - 1)->setData(Qt::UserRole, box->objectName());
    }
    this->setWindowFlags(Qt::WindowCloseButtonHint);
    ui->listCategories->item(0)->setSelected(true);
    connect(ui->scrollSettings->verticalScrollBar(), SIGNAL(valueChanged(int)), this, SLOT(onScrollBarValueChanged(int)));
    if(ui->chkFlashx2->checkState() == Qt::Checked){
        flash_Sel_Item_Show(true);
    }else{
        flash_Sel_Item_Show(false);
    }
    ui->grpBatSim->setEnabled(false);
    ui->chkCaliTest->setEnabled(false);

    if(!REGISTRATION_REQUIRED){
        ui->label_8->setVisible(false);
        ui->pB_BatSimRegister->setVisible(false);

        ui->label_5->setVisible(false);
        ui->ledit_BSLicenseDir->setVisible(false);
        ui->pB_FindBatSimLicense->setVisible(false);
    }
    ui->label_BatNum->setText(tr("已选电池串数：%1  ").arg(ui->bsBatIdx2->value()-ui->bsBatIdx1->value() + 1));


    //过滤滚轮
    foreach(QComboBox *obj, this->findChildren<QComboBox*>())
    {
        obj->installEventFilter(this);
    }
    foreach(QSpinBox *obj, this->findChildren<QSpinBox*>())
    {
        obj->installEventFilter(this);
    }
    foreach(QDoubleSpinBox *obj, this->findChildren<QDoubleSpinBox*>())
    {
        obj->installEventFilter(this);
    }

    ui->chkAuto->setVisible(false);
    ui->chkBatSimEn->setCheckState(Qt::Checked);
    // ui->chkBatSimEn->setEnabled(false);
}

frmSettings::~frmSettings() { delete ui; }
int frmSettings::load_config(Setting& cfg) {
    QSettings* settings = new QSettings("config.ini", QSettings::IniFormat);
    cfg.type = settings->value("type", "0").toInt();

    cfg.can.type = settings->value("can/type", "USBCANII").toString();
    cfg.can.baudrate = settings->value("can/baudrate", "500K").toString();
    cfg.test.user = settings->value("test/user", "test").toString();
    cfg.test.type = settings->value("test/type", "STM32F103RC").toString();
    cfg.test.type2 = settings->value("test/type2", "STM32G030F6").toString();
    cfg.test.bmuHwVer = settings->value("test/bmuHwVer", "BMU3.0").toString();
    cfg.test.snTips = settings->value("test/SnTip", true).toBool();
    cfg.test.autoStart = settings->value("test/auto", false).toBool();
    cfg.test.saveCpuId = settings->value("test/SaveCpuId", false).toBool();
    cfg.test.autoFlash = settings->value("test/Flash", false).toBool();
    cfg.test.flashx2 = settings->value("test/flashx2", false).toBool();
    cfg.test.batSimEn = settings->value("test/batSimEn",false).toBool();
    cfg.test.calibration = settings->value("test/calibration",false).toBool();
    cfg.test.delayFlash = settings->value("test/delayFlash", 10).toInt();
    cfg.test.delayAct = settings->value("test/delayAct", 10).toInt();
    cfg.test.delayBalance = settings->value("test/delayBalance", 10).toInt();
    cfg.test.resFixValue = settings->value("test/fixRValue", 48.5).toDouble();
    cfg.test.fbFanEn = settings->value("test/fbFanEn",false).toBool();

    cfg.max_u_cluster = settings->value("cluster/max_u", "200").toDouble();
    cfg.min_u_cluster = settings->value("cluster/min_u", "0").toDouble();
    cfg.diff_u_cluster = settings->value("cluster/diff_u", "1").toDouble();
    cfg.max_u_cell = settings->value("cell/max_u", "5").toDouble();
    cfg.min_u_cell = settings->value("cell/min_u", "2.5").toDouble();
    cfg.diff_u_cell = settings->value("cell/diff_u", "0.01").toDouble();
    cfg.max_t_cell = settings->value("cell/max_t", "50").toDouble();
    cfg.min_t_cell = settings->value("cell/min_t", "-40").toDouble();
    cfg.diff_t_cell = settings->value("cell/diff_t", "2").toDouble();
    cfg.min_balance_i = settings->value("cell/min_balance_i", "2").toDouble();
    cfg.max_balance_i = settings->value("cell/max_balance_i", "4").toDouble();
    cfg.set_balance_i = settings->value("cell/set_balance_i", "3").toDouble();
    cfg.cnt_balance = settings->value("cell/cnt_balance", "1").toInt();
    cfg.binDir = settings->value("binFileDir", "Data/firmware.bin").toString();
    cfg.binDir2 = settings->value("binFileDir2", "Data/firmware.bin").toString();

    cfg.bSBaudrate = settings->value("batSim/bSBaudrate","19200").toString();
    cfg.bSLicenseDir = settings->value("batSim/bSLicenseDir", "lib/simulator/License.txt").toString();
    cfg.bsCellVoltSet = settings->value("batSim/bsCellVolt","3.3").toDouble();
    cfg.bsCellCurrSet = settings->value("batSim/bsCellCurr","3.0").toDouble();
    cfg.bsResSet = settings->value("batSim/bsResSet","10.0").toDouble();
    cfg.bsTempSet = settings->value("batSim/bsTempSet","25.0").toDouble();
    cfg.bsResIdx1Set = settings->value("batSim/bsResIdx1Set", "65").toInt();
    cfg.bsResIdx2Set = settings->value("batSim/bsResIdx2Set", "96").toInt();
    cfg.bsBatIdx1Set = settings->value("batSim/bsBatIdx1Set", "1").toInt();
    cfg.bsBatIdx2Set = settings->value("batSim/bsBatIdx2Set", "16").toInt();
    cfg.bsResChk = settings->value("batSim/bsResChk", "true").toBool();

    cfg.jlinkSn1 = settings->value("jlink/jlinkSn1", "0").toString();
    cfg.jlinkSn2 = settings->value("jlink/jlinkSn2", "0").toString();

    cfg.spSPChk = settings->value("sPow/spSPChk","false").toBool();
    cfg.spSrcZero = settings->value("sPow/spSrcZero","143.0").toDouble();
    cfg.spSrcMax = settings->value("sPow/spSrcMax","500.0").toDouble();
    cfg.spSrcMin = settings->value("sPow/spSrcMin","0.0").toDouble();
    cfg.spBatMax = settings->value("sPow/spBatMax","500.0").toDouble();
    cfg.spBatMin = settings->value("sPow/spBatMin","0.0").toDouble();
    cfg.spBatSlp = settings->value("sPow/spBatSlp","2.0").toDouble();

    cfg.spCaliDiff = settings->value("spCaliDiff","10.0").toDouble();

    cfg.chkRandomBal = settings->value("chkRandomBal","true").toBool();

    cfg.chkNoFireTest = settings->value("chkNoFireTest","false").toBool();

    cfg.chkBalFastTest = settings->value("chkBalFastTest","false").toBool();

    settings->deleteLater();
    return 0;
}

int frmSettings::save_config() {
    QSettings* settings = new QSettings("config.ini", QSettings::IniFormat);
    settings->setValue("type", "bmuTest");
    settings->setValue("version", "1.0");
    settings->setValue("can/type", ui->cbCAN->currentText());
    settings->setValue("can/baudrate", ui->cbBaud->currentText());
    settings->setValue("test/SnTip", ui->chkSnTip->isChecked());
    settings->setValue("test/Flash", ui->chkFlash->isChecked());
    settings->setValue("test/flashx2", ui->chkFlashx2->isChecked());

    settings->setValue("test/SaveCpuId", ui->chkSaveCpuId->isChecked());
    settings->setValue("test/auto", ui->chkAuto->isChecked());
    settings->setValue("test/batSimEn",ui->chkBatSimEn->isChecked());
    settings->setValue("test/calibration",ui->chkCaliTest->isChecked());
    settings->setValue("test/type", ui->cbCPU->currentText());
    settings->setValue("test/type2", ui->cbCPU2->currentText());
    settings->setValue("test/fbFanEn",ui->chkFbFan->isChecked());

    settings->setValue("test/delayFlash", ui->delayFlash->value());
    settings->setValue("test/delayAct", ui->delayAct->value());
    settings->setValue("test/delayBalance", ui->delayBalance->value());   
    settings->setValue("test/bmuHwVer", ui->bmuHwVer->currentText());
    settings->setValue("test/fixRValue", ui->fixRes->value());

    //参数
    settings->setValue("cluster/max_u", ui->max_u_cluster->value());
    settings->setValue("cluster/min_u", ui->min_u_cluster->value());
    settings->setValue("cluster/diff_u", ui->diff_u_cluster->value());
    settings->setValue("cell/max_u", ui->max_u_cell->value());
    settings->setValue("cell/min_u", ui->min_u_cell->value());
    settings->setValue("cell/diff_u", ui->diff_u_cell->value());
    settings->setValue("cell/max_t", ui->max_t_cell->value());
    settings->setValue("cell/min_t", ui->min_t_cell->value());
    settings->setValue("cell/diff_t", ui->diff_t_cell->value());
    settings->setValue("cell/min_balance_i", ui->min_balance_i->value());
    settings->setValue("cell/max_balance_i", ui->max_balance_i->value());
    settings->setValue("cell/set_balance_i", ui->set_balance_i->value());
    settings->setValue("cell/cnt_balance", ui->cnt_balance->value());
    settings->setValue("binFileDir",ui->ledit_binDir->text());
    settings->setValue("binFileDir2",ui->ledit_binDir2->text());

    settings->setValue("batSim/bSBaudrate",ui->cbBSBD->currentText());
    settings->setValue("batSim/bSLicenseDir",ui->ledit_BSLicenseDir->text());
    settings->setValue("batSim/bsCellVolt",ui->bsCellVolt->value());
    settings->setValue("batSim/bsCellCurr",ui->bsCellCurr->value());
    settings->setValue("batSim/bsResSet",ui->bsRes->value());
    settings->setValue("batSim/bsTempSet",ui->bsTemp->value());
    settings->setValue("batSim/bsResIdx1Set", ui->bsResIdx1->value());
    settings->setValue("batSim/bsResIdx2Set", ui->bsResIdx2->value());
    settings->setValue("batSim/bsBatIdx1Set", ui->bsBatIdx1->value());
    settings->setValue("batSim/bsBatIdx2Set", ui->bsBatIdx2->value());
    settings->setValue("batSim/bsResChk", ui->chkResBox->isChecked());

    settings->setValue("jlink/jlinkSn1",ui->ledit_jlinkSn1->text());
    settings->setValue("jlink/jlinkSn2",ui->ledit_jlinkSn2->text());

    settings->setValue("sPow/spSPChk",ui->chkStaticPowEn->isChecked());
    settings->setValue("sPow/spSrcZero",ui->staticPowSrcZero->value());
    settings->setValue("sPow/spSrcMax",ui->staticPowSrcMax->value());
    settings->setValue("sPow/spSrcMin",ui->staticPowSrcMin->value());
    settings->setValue("sPow/spBatMax",ui->staticPowBatMax->value());
    settings->setValue("sPow/spBatMin",ui->staticPowBatMin->value());
    settings->setValue("sPow/spBatSlp",ui->staticPowSleep->value());

    settings->setValue("spCaliDiff",ui->spCaliDiff->value());

    settings->setValue("chkRandomBal",ui->chkRandomBal->isChecked());

    settings->setValue("chkNoFireTest",ui->chkNoFireTest->isChecked());

    settings->setValue("chkBalFastTest",ui->chkBalFastTest->isChecked());

    settings->deleteLater();    
    return 0;
}
int frmSettings::load_ui() {
    ui->cbCAN->setCurrentText(config.can.type);
    ui->cbBaud->setCurrentText(config.can.baudrate);
    ui->cbCPU->setCurrentText(config.test.type);
    ui->cbCPU2->setCurrentText(config.test.type2);
    ui->bmuHwVer->setCurrentText(config.test.bmuHwVer);

    ui->chkAuto->setChecked(config.test.autoStart);
    ui->chkSnTip->setChecked(config.test.snTips);
    ui->chkSaveCpuId->setChecked(config.test.saveCpuId);
    ui->chkFlash->setChecked(config.test.autoFlash);
    ui->chkFlashx2->setChecked(config.test.flashx2);
    ui->chkBatSimEn->setChecked(config.test.batSimEn);
    ui->chkCaliTest->setChecked(config.test.calibration);
    ui->chkFbFan->setChecked(config.test.fbFanEn);

    ui->delayFlash->setValue(config.test.delayFlash);
    ui->delayAct->setValue(config.test.delayAct);
    ui->delayBalance->setValue(config.test.delayBalance);
    ui->ledit_binDir->setText(config.binDir);
    ui->ledit_binDir2->setText(config.binDir2);
    ui->fixRes->setValue(config.test.resFixValue);

    ui->cbBSBD->setCurrentText(config.bSBaudrate);
    ui->ledit_BSLicenseDir->setText(config.bSLicenseDir);

    //参数
    ui->max_u_cluster->setValue(config.max_u_cluster);
    ui->min_u_cluster->setValue(config.min_u_cluster);
    ui->diff_u_cluster->setValue(config.diff_u_cluster);
    ui->max_u_cell->setValue(config.max_u_cell);
    ui->min_u_cell->setValue(config.min_u_cell);
    ui->diff_u_cell->setValue(config.diff_u_cell);
    ui->max_t_cell->setValue(config.max_t_cell);
    ui->min_t_cell->setValue(config.min_t_cell);
    ui->diff_t_cell->setValue(config.diff_t_cell);
    ui->min_balance_i->setValue(config.min_balance_i);
    ui->max_balance_i->setValue(config.max_balance_i);
    ui->set_balance_i->setValue(config.set_balance_i);
    ui->cnt_balance->setValue(config.cnt_balance);
    ui->bsCellVolt->setValue(config.bsCellVoltSet);
    ui->bsCellCurr->setValue(config.bsCellCurrSet);
    ui->bsRes->setValue(config.bsResSet);
    ui->bsTemp->setValue(config.bsTempSet);
    ui->bsResIdx1->setValue(config.bsResIdx1Set);
    ui->bsResIdx2->setValue(config.bsResIdx2Set);
    ui->bsBatIdx1->setValue(config.bsBatIdx1Set);
    ui->bsBatIdx2->setValue(config.bsBatIdx2Set);
    ui->chkResBox->setChecked(config.bsResChk);

    ui->ledit_jlinkSn1->setText(config.jlinkSn1);
    ui->ledit_jlinkSn2->setText(config.jlinkSn2);

    ui->chkStaticPowEn->setChecked(config.spSPChk);
    ui->staticPowSrcZero->setValue(config.spSrcZero);
    ui->staticPowSrcMax->setValue(config.spSrcMax);
    ui->staticPowSrcMin->setValue(config.spSrcMin);
    ui->staticPowBatMax->setValue(config.spBatMax);
    ui->staticPowBatMin->setValue(config.spBatMin);
    ui->staticPowSleep->setValue(config.spBatSlp);

    ui->spCaliDiff->setValue(config.spCaliDiff);

    ui->chkRandomBal->setChecked(config.chkRandomBal);

    ui->chkNoFireTest->setChecked(config.chkNoFireTest);

    ui->chkBalFastTest->setChecked(config.chkBalFastTest);

    return 0;
}

int frmSettings::exec() {
    // Store settings to undo
    load_config(this->config);
    load_ui();
    return QDialog::exec();
}

void frmSettings::on_listCategories_currentRowChanged(int currentRow) {
    // Scroll to selected groupbox
    QGroupBox* box = this->findChild<QGroupBox*>(ui->listCategories->item(currentRow)->data(Qt::UserRole).toString());
    if (box) {
        ui->scrollSettings->ensureWidgetVisible(box);
    }
}

void frmSettings::onScrollBarValueChanged(int value) {
    Q_UNUSED(value)

    // Search for first full visible groupbox
    for (int i = 0; i < ui->listCategories->count(); i++) {
        QGroupBox* box = this->findChild<QGroupBox*>(ui->listCategories->item(i)->data(Qt::UserRole).toString());
        if (box) {
            if (!box->visibleRegion().isEmpty() && box->visibleRegion().boundingRect().y() == 0) {
                // Select corresponding item in categories list
                ui->listCategories->setCurrentRow(i);
                return;
            }
        }
    }
}

void frmSettings::on_cmdOK_clicked() {
    if(ui->chkFlash->checkState() == Qt::Checked){
        if(ui->ledit_binDir->text().isEmpty()){
            myHelper::ShowMessageBoxError(tr("固件路径不能为空,请重新配置"),tr("参数异常"));
            return;
        }
    }
    save_config();
    this->accept();
}

void frmSettings::on_cmdCancel_clicked() { this->reject(); }

void frmSettings::on_cmdDefaults_clicked() {
    if (QMessageBox::warning(this, qApp->applicationDisplayName(), tr("Reset settings to default values?"),
                             QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel) == QMessageBox::Yes){
        QFile file("config.ini");
        if (file.remove()) {
            qDebug() << "File removed successfully";
            load_config(config);
            load_ui();
        } else {
            qDebug() << "Failed to remove file: ";
        }
    }
}

void frmSettings::on_pB_FindBinDir_clicked()
{
    QString runPath = QCoreApplication::applicationDirPath();//获取项目的根路径
    QString binFileDirTemp = QFileDialog::getOpenFileName(this,tr("选择烧录文件"),runPath,"Text Files(*.bin)",nullptr,QFileDialog::DontResolveSymlinks);
    if(!binFileDirTemp.isEmpty())
    {
        ui->ledit_binDir->setText(binFileDirTemp);
    }

    qDebug()<<tr("bin文件路径：") << binFileDirTemp;
}

void frmSettings::on_pB_FindBinDir2_clicked()
{
    QString runPath = QCoreApplication::applicationDirPath();//获取项目的根路径
    QString binFileDirTemp = QFileDialog::getOpenFileName(this,tr("选择烧录文件"),runPath,"Text Files(*.bin)",nullptr,QFileDialog::DontResolveSymlinks);
    if(!binFileDirTemp.isEmpty())
    {
        ui->ledit_binDir2->setText(binFileDirTemp);
    }

    qDebug()<<tr("bin文件路径：") << binFileDirTemp;
}


void frmSettings::on_chkBatSimEn_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    if(ui->chkBatSimEn->checkState() == Qt::Checked)
    {
        ui->grpBatSim->setEnabled(true);
        ui->chkCaliTest->setEnabled(true);
        ui->fixRes->setEnabled(false);
        ui->label_currRes->setVisible(false);
        ui->fixRes->setVisible(false);
        qDebug()<<"启用电池模拟器";
    }
    else
    {
        ui->grpBatSim->setEnabled(false);
        ui->chkCaliTest->setEnabled(false);
        ui->fixRes->setEnabled(true);
        ui->label_currRes->setVisible(true);
        ui->fixRes->setVisible(true);
        qDebug()<<"禁用电池模拟器";
    }
}


void frmSettings::on_pB_FindBatSimLicense_clicked()
{
    QString runPath = QCoreApplication::applicationDirPath();//获取项目的根路径
    QString licensePath = runPath + "/lib/simulator/";
    QString binFileDirTemp = QFileDialog::getOpenFileName(this,tr("选择License"),licensePath,"Text Files(License.txt)",nullptr,QFileDialog::DontResolveSymlinks);
    if(!binFileDirTemp.isEmpty())
    {
        ui->ledit_BSLicenseDir->setText(binFileDirTemp);
    }

    qDebug()<<tr("License文件路径：") << binFileDirTemp;
}


void frmSettings::on_pB_BatSimRegister_clicked()
{
    QString runPath = QCoreApplication::applicationDirPath();//获取项目的根路径
    QString registerExe = runPath + "/lib/simulator/RegisterKeyTool.exe";
    QProcess process(this);
    process.startDetached(registerExe);
}


void frmSettings::on_bmuHwVer_currentTextChanged(const QString &arg1)
{
    if(arg1.startsWith("BMU-KB52SA(液冷)")){
        ui->cluster_52->setVisible(true);
    }else{
        ui->chkFlashx2->setCheckState(Qt::Unchecked);
        ui->chkCaliTest->setCheckState(Qt::Unchecked);
        ui->cluster_52->setVisible(false);
    }
}





void frmSettings::on_chkFlash_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    if(ui->chkFlash->checkState() == Qt::Checked){
        ui->chkFlashx2->setEnabled(true);
    }else{
        ui->chkFlashx2->setEnabled(false);
        ui->chkFlashx2->setCheckState(Qt::Unchecked);
    }
}


void frmSettings::on_chkFlashx2_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    if(ui->chkFlashx2->checkState() == Qt::Checked){
        if(!ui->bmuHwVer->currentText().startsWith("BMU-KB52SA(液冷)")){
            ui->chkFlashx2->setCheckState(Qt::Unchecked);
        }
    }

    if(ui->chkFlashx2->checkState() == Qt::Checked){
        flash_Sel_Item_Show(true);
    }else{
        flash_Sel_Item_Show(false);
    }
}


void frmSettings::flash_Sel_Item_Show(bool f){
    if(f){
        ui->label_cpu2->show();
        ui->cbCPU2->show();

        ui->label_fw2->show();
        ui->ledit_binDir2->show();
        ui->pB_FindBinDir2->show();

        ui->label_bd1->show();
        ui->ledit_jlinkSn1->show();
        ui->pB_SelJlink1->show();

        ui->label_bd2->show();
        ui->ledit_jlinkSn2->show();
        ui->pB_SelJlink2->show();

    }else{
        ui->label_cpu2->hide();
        ui->cbCPU2->hide();

        ui->label_fw2->hide();
        ui->ledit_binDir2->hide();
        ui->pB_FindBinDir2->hide();
        ui->label_bd1->hide();
        ui->ledit_jlinkSn1->hide();
        ui->pB_SelJlink1->hide();

        ui->label_bd2->hide();
        ui->ledit_jlinkSn2->hide();
        ui->pB_SelJlink2->hide();

    }
}


void frmSettings::on_pB_SelJlink1_clicked()
{
    uint32_t tempSn;
    JLink_Driver *jlink = new JLink_Driver;

    jlink->probe_Disconnect();
    tempSn = jlink->probe_GetSerialNumber();
    ui->ledit_jlinkSn1->setText(QString::number(tempSn));
    jlink->probe_Disconnect();
    delete jlink;
}


void frmSettings::on_pB_SelJlink2_clicked()
{
    uint32_t tempSn;
    JLink_Driver *jlink = new JLink_Driver;

    jlink->probe_Disconnect();
    tempSn = jlink->probe_GetSerialNumber();
    ui->ledit_jlinkSn2->setText(QString::number(tempSn));
    jlink->probe_Disconnect();
    delete jlink;
}




void frmSettings::on_bsBatIdx2_valueChanged(int arg1)
{
    ui->bsBatIdx1->setMaximum(ui->bsBatIdx2->value());
    ui->label_BatNum->setText(tr("已选电池串数：%1  ").arg(ui->bsBatIdx2->value()-ui->bsBatIdx1->value() + 1));
}


void frmSettings::on_bsBatIdx1_valueChanged(int arg1)
{
    ui->bsBatIdx2->setMinimum(ui->bsBatIdx1->value());
    ui->label_BatNum->setText(tr("已选电池串数：%1  ").arg(ui->bsBatIdx2->value()-ui->bsBatIdx1->value() + 1));
}

void frmSettings::on_bsResIdx2_valueChanged(int arg1)
{
    ui->bsResIdx1->setMaximum(ui->bsResIdx2->value());
}

void frmSettings::on_bsResIdx1_valueChanged(int arg1)
{
    ui->bsResIdx2->setMinimum(ui->bsResIdx1->value());
}




bool frmSettings::eventFilter(QObject *obj,QEvent *e)
{
    if(obj->inherits("QDoubleSpinBox")||obj->inherits("QSpinBox")||obj->inherits("QComboBox"))
    {
        if(e->type() == QEvent::Wheel)
        return true;
    }
    return QWidget::eventFilter(obj, e);
}

void frmSettings::on_chkStaticPowEn_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    if(ui->chkStaticPowEn->checkState() == Qt::Checked){
        ui->grpStaticPow->setEnabled(true);
    }else{
        ui->grpStaticPow->setEnabled(false);
    }
}


