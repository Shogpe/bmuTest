// This file is a part of "Candle" application.
// Copyright 2015-2016 Hayrullin Denis Ravilevich

#ifndef FRMSETTINGS_H
#define FRMSETTINGS_H

#include <QDialog>
#include <QListWidgetItem>
#include <QMessageBox>

#define REGISTRATION_REQUIRED 0
namespace Ui {
class frmSettings;
}

class frmSettings : public QDialog {
    Q_OBJECT

   public:
    explicit frmSettings(QWidget *parent = 0);
    ~frmSettings();
    struct Setting {
        struct _can_setting {
            QString type;
            QString baudrate;
        } can;
        struct _test_setting {
            QString user;
            QString type;
            QString type2;
            QString bmuHwVer;
            bool autoStart;
            bool autoFlash;
            bool flashx2;
            bool snTips;
            bool saveCpuId;
            bool batSimEn;
            bool fbFanEn;
            bool calibration;
            int delayFlash;
            int delayAct;
            int delayBalance;
            double resFixValue;
        } test;
        int type;

        double max_u_cluster;
        double min_u_cluster;
        double diff_u_cluster;

        double max_u_cell;
        double min_u_cell;
        double diff_u_cell;

        double max_t_cell;
        double min_t_cell;
        double diff_t_cell;

        double min_balance_i;
        double max_balance_i;
        double set_balance_i;

        int cnt_balance;
		QString binDir;
        QString binDir2;

        QString bSBaudrate;
        QString bSLicenseDir;
        double  bsCellVoltSet;
        double  bsCellCurrSet;
        double  bsResSet;
        double  bsTempSet;
        int     bsResIdx1Set;
        int     bsResIdx2Set;

        int     bsBatIdx1Set;
        int     bsBatIdx2Set;
        bool    bsResChk;

        QString jlinkSn1;
        QString jlinkSn2;

        bool   spSPChk;
        double spSrcZero;
        double spSrcMax;
        double spSrcMin;
        double spBatMax;
        double spBatMin;
        double spBatSlp;

        double spCaliDiff;

        bool chkRandomBal;

        bool chkNoFireTest;

        bool chkBalFastTest;
    };
    int exec();

    static int load_config(Setting &cfg);// 1 给主界面第一次启动读取本地配置文件使用 2 给打开配置界面刷新本地数据到配置UI上使用
    
    int save_config();//点击配置界面的保存按钮使用
    int load_ui();

    void flash_Sel_Item_Show(bool f);
   protected:
   private slots:
    void onScrollBarValueChanged(int value);

    void on_cmdOK_clicked();
    void on_cmdCancel_clicked();
    void on_listCategories_currentRowChanged(int currentRow);

    void on_cmdDefaults_clicked();

    void on_pB_FindBinDir_clicked();

    void on_chkBatSimEn_stateChanged(int arg1);

    void on_pB_FindBatSimLicense_clicked();

    void on_pB_BatSimRegister_clicked();

    void on_bmuHwVer_currentTextChanged(const QString &arg1);

    void on_chkFlash_stateChanged(int arg1);

    void on_chkFlashx2_stateChanged(int arg1);

    void on_pB_FindBinDir2_clicked();

    void on_pB_SelJlink1_clicked();

    void on_pB_SelJlink2_clicked();

    void on_bsBatIdx2_valueChanged(int arg1);

    void on_bsBatIdx1_valueChanged(int arg1);

    void on_bsResIdx1_valueChanged(int arg1);

    void on_bsResIdx2_valueChanged(int arg1);

    void on_chkStaticPowEn_stateChanged(int arg1);


private:
    Ui::frmSettings *ui;
    Setting config;

    bool eventFilter(QObject *obj,QEvent *e);
};

#endif  // FRMSETTINGS_H
