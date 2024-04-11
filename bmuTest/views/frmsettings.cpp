#include "frmsettings.h"
#include <QDebug>
#include <QScrollBar>
#include <QSettings>
#include <myHelper.h>
#include "FirmwareManager.h"
#include "balsettingdialog.h"
#include "ui_frmsettings.h"
#include "balsettingdialog.h"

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

    cfg.n_cell = settings->value("cluster/n_cell", "16").toInt();
    cfg.t_cell = settings->value("cluster/t_cell", "6").toInt();
    cfg.max_u_cluster = settings->value("cluster/max_u", "60").toDouble();
    cfg.min_u_cluster = settings->value("cluster/min_u", "20").toDouble();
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
    cfg.bsResChk = settings->value("batSim/bsResChk", "true").toBool();

    cfg.balSetDir = settings->value("cell/bsResIdx2Set", "Data/bal52config.csv").toString();
    cfg.jlinkSn1 = settings->value("jlink/jlinkSn1", "0").toString();
    cfg.jlinkSn2 = settings->value("jlink/jlinkSn2", "0").toString();

    settings->deleteLater();
    return 0;
}
int frmSettings::save_config(Setting& cfg) {
    QSettings* settings = new QSettings("config.ini", QSettings::IniFormat);
    settings->setValue("type", cfg.type);
    settings->setValue("can/type", cfg.can.type);
    settings->setValue("can/baudrate", cfg.can.baudrate);
    //    settings->setValue("test/SnTip", ui->chkSnTip->isChecked());
    settings->setValue("test/Flash", cfg.test.autoFlash);
    settings->setValue("test/flashx2", cfg.test.flashx2);
    //    settings->setValue("test/SaveCpuId", ui->chkSaveCpuId->isChecked());
    settings->setValue("test/auto", cfg.test.autoStart);
    //    settings->setValue("test/type", ui->cbCPU->currentData().toString());
    settings->setValue("test/batSimEn",cfg.test.batSimEn);
    settings->setValue("test/calibration",cfg.test.calibration);

    settings->setValue("test/delayFlash", cfg.test.delayFlash);
    settings->setValue("test/delayAct", cfg.test.delayAct);
    settings->setValue("test/delayBalance", cfg.test.delayBalance);
    settings->setValue("test/bmuHwVer", cfg.test.bmuHwVer);
    settings->setValue("test/fixRValue", cfg.test.resFixValue);

    settings->setValue("cluster/n_cell", cfg.n_cell);
    settings->setValue("cluster/t_cell", cfg.t_cell);
    settings->setValue("cluster/max_u", cfg.max_u_cluster);
    settings->setValue("cluster/min_u", cfg.min_u_cluster);
    settings->setValue("cluster/diff_u", cfg.diff_u_cluster);
    settings->setValue("cell/max_u", cfg.max_u_cell);
    settings->setValue("cell/min_u", cfg.min_u_cell);
    settings->setValue("cell/diff_u", cfg.diff_u_cell);
    settings->setValue("cell/max_t", cfg.max_t_cell);
    settings->setValue("cell/min_t", cfg.min_t_cell);
    settings->setValue("cell/diff_t", cfg.diff_t_cell);
    settings->setValue("cell/min_balance_i", cfg.min_balance_i);
    settings->setValue("cell/max_balance_i", cfg.max_balance_i);
    settings->setValue("cell/set_balance_i", cfg.set_balance_i);
    settings->setValue("cell/cnt_balance", cfg.cnt_balance);  
    settings->setValue("binFileDir",cfg.binDir);
    settings->setValue("binFileDir2",cfg.binDir2);

    settings->setValue("batSim/bSBaudrate",cfg.bSBaudrate);
    settings->setValue("batSim/bSLicenseDir",cfg.bSLicenseDir);
    settings->setValue("batSim/bsCellVolt",cfg.bsCellVoltSet);
    settings->setValue("batSim/bsCellCurr",cfg.bsCellCurrSet);
    settings->setValue("batSim/bsResSet",cfg.bsResSet);
    settings->setValue("batSim/bsTempSet",cfg.bsTempSet);
    settings->setValue("batSim/bsResIdx1Set", cfg.bsResIdx1Set);
    settings->setValue("batSim/bsResIdx2Set", cfg.bsResIdx2Set);
    settings->setValue("batSim/bsResChk",cfg.bsResChk);

    settings->setValue("cell/bsResIdx2Set", cfg.balSetDir);

    settings->setValue("jlink/jlinkSn1",cfg.jlinkSn1);
    settings->setValue("jlink/jlinkSn2",cfg.jlinkSn2);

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

    settings->setValue("test/delayFlash", ui->delayFlash->value());
    settings->setValue("test/delayAct", ui->delayAct->value());
    settings->setValue("test/delayBalance", ui->delayBalance->value());   
    settings->setValue("test/bmuHwVer", ui->bmuHwVer->currentText());
    settings->setValue("test/fixRValue", ui->fixRes->value());

    //参数
    settings->setValue("cluster/n_cell", ui->n_cell->value());
    settings->setValue("cluster/t_cell", ui->t_cell->value());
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
    settings->setValue("batSim/bsResChk", ui->chkResBox->isChecked());

    settings->setValue("cell/bsResIdx2Set", ui->ledit_BalSetDir->text());

    settings->setValue("jlink/jlinkSn1",ui->ledit_jlinkSn1->text());
    settings->setValue("jlink/jlinkSn2",ui->ledit_jlinkSn2->text());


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

    ui->delayFlash->setValue(config.test.delayFlash);
    ui->delayAct->setValue(config.test.delayAct);
    ui->delayBalance->setValue(config.test.delayBalance);
    ui->ledit_binDir->setText(config.binDir);
    ui->ledit_binDir2->setText(config.binDir2);
    ui->fixRes->setValue(config.test.resFixValue);

    ui->cbBSBD->setCurrentText(config.bSBaudrate);
    ui->ledit_BSLicenseDir->setText(config.bSLicenseDir);

    //参数
    ui->n_cell->setValue(config.n_cell);
    ui->t_cell->setValue(config.t_cell);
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
    ui->chkResBox->setChecked(config.bsResChk);

    ui->ledit_BalSetDir->setText(config.balSetDir);

    ui->ledit_jlinkSn1->setText(config.jlinkSn1);
    ui->ledit_jlinkSn2->setText(config.jlinkSn2);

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
    if(ui->chkBatSimEn->checkState() == Qt::Checked)
    {
        ui->grpBatSim->setEnabled(true);
        ui->chkCaliTest->setEnabled(true);
        qDebug()<<"启用电池模拟器";
    }
    else
    {
        ui->grpBatSim->setEnabled(false);
        ui->chkCaliTest->setEnabled(false);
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


void frmSettings::on_pB_FindBalSet_clicked()
{
    QString runPath = QCoreApplication::applicationDirPath();//获取项目的根路径
    QString setPath = runPath + "/Data/";
    QString binFileDirTemp = QFileDialog::getOpenFileName(this,tr("选择液冷均衡配置"),setPath,"Text Files(bal52config.csv)",nullptr,QFileDialog::DontResolveSymlinks);
    if(!binFileDirTemp.isEmpty())
    {
        ui->ledit_BalSetDir->setText(binFileDirTemp);
    }

    qDebug()<<tr("均衡配置文件文件路径：") << binFileDirTemp;
}

void frmSettings::on_pB_EditBalSet_clicked()
{
    balSettingDialog *d = new balSettingDialog(ui->ledit_BalSetDir->text());
    d->exec();
    d->raise();
    d->deleteLater();
}

void frmSettings::on_bmuHwVer_currentTextChanged(const QString &arg1)
{
    if(arg1.startsWith("BMU-KB52SA")){
        ui->ledit_BalSetDir->setEnabled(true);
        ui->pB_FindBalSet->setEnabled(true);
        ui->pB_EditBalSet->setEnabled(true);
        if(ui->chkFlash->checkState() == Qt::Checked){
            ui->chkFlashx2->setEnabled(true);
        }
    }else{
        ui->ledit_BalSetDir->setEnabled(false);
        ui->pB_FindBalSet->setEnabled(false);
        ui->pB_EditBalSet->setEnabled(false);
        ui->chkFlashx2->setEnabled(false);
        ui->chkFlashx2->setCheckState(Qt::Unchecked);
    }
}





void frmSettings::on_chkFlash_stateChanged(int arg1)
{
    if(ui->chkFlash->checkState() == Qt::Checked){
        ui->chkFlashx2->setEnabled(true);
    }else{
        ui->chkFlashx2->setEnabled(false);
        ui->chkFlashx2->setCheckState(Qt::Unchecked);
    }
}


void frmSettings::on_chkFlashx2_stateChanged(int arg1)
{
    if(ui->chkFlashx2->checkState() == Qt::Checked){
        if(!ui->bmuHwVer->currentText().startsWith("BMU-KB52SA")){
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
    if(jlink->probe_IsConnected){
        jlink->probe_Disconnect();
    }

    tempSn = jlink->probe_GetSerialNumber();
    ui->ledit_jlinkSn1->setText(QString::number(tempSn));
    if(jlink->probe_IsConnected){
        jlink->probe_Disconnect();
    }

    delete jlink;
}


void frmSettings::on_pB_SelJlink2_clicked()
{
    uint32_t tempSn;
    JLink_Driver *jlink = new JLink_Driver;
    if(jlink->probe_IsConnected){
        jlink->probe_Disconnect();
    }
    tempSn = jlink->probe_GetSerialNumber();
    ui->ledit_jlinkSn2->setText(QString::number(tempSn));
    if(jlink->probe_IsConnected){
        jlink->probe_Disconnect();
    }
    delete jlink;
}



