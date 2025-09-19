/********************************************************************************
** Form generated from reading UI file 'frmsettings.ui'
**
** Created by: Qt User Interface Compiler version 5.15.10
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMSETTINGS_H
#define UI_FRMSETTINGS_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_frmSettings
{
public:
    QVBoxLayout *verticalLayout_17;
    QHBoxLayout *horizontalLayout_2;
    QListWidget *listCategories;
    QScrollArea *scrollSettings;
    QWidget *scrollAreaWidgetContents;
    QVBoxLayout *verticalLayout_4;
    QGroupBox *grpConnection;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label;
    QComboBox *cbCAN;
    QLabel *label_2;
    QComboBox *cbBaud;
    QHBoxLayout *horizontalLayout_5;
    QLabel *label_4;
    QComboBox *bmuHwVer;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_3;
    QComboBox *cbCPU;
    QHBoxLayout *horizontalLayout_7;
    QLabel *label_6;
    QLineEdit *ledit_binDir;
    QPushButton *pB_FindBinDir;
    QHBoxLayout *hl_cpu_2;
    QLabel *label_cpu2;
    QComboBox *cbCPU2;
    QHBoxLayout *hl_fw_2;
    QLabel *label_fw2;
    QLineEdit *ledit_binDir2;
    QPushButton *pB_FindBinDir2;
    QHBoxLayout *hl_fw_4;
    QLabel *label_bd1;
    QLineEdit *ledit_jlinkSn1;
    QPushButton *pB_SelJlink1;
    QLabel *label_bd2;
    QLineEdit *ledit_jlinkSn2;
    QPushButton *pB_SelJlink2;
    QCheckBox *chkAuto;
    QGroupBox *grpPanels;
    QGridLayout *gridLayout_3;
    QCheckBox *chkBatSimEn;
    QCheckBox *chkSnTip;
    QCheckBox *chkSaveCpuId;
    QCheckBox *chkFlash;
    QCheckBox *chkFbFan;
    QCheckBox *chkStaticPowEn;
    QGroupBox *cluster_52;
    QVBoxLayout *verticalLayout_8;
    QCheckBox *chkRandomBal;
    QCheckBox *chkCaliTest;
    QHBoxLayout *horizontalLayout_10;
    QLabel *label_40;
    QDoubleSpinBox *spCaliDiff;
    QSpacerItem *horizontalSpacer_9;
    QCheckBox *chkFlashx2;
    QCheckBox *chkNoFireTest;
    QCheckBox *chkBalFastTest;
    QGroupBox *cluster_2;
    QVBoxLayout *verticalLayout_6;
    QGridLayout *gridLayout_4;
    QLabel *label_24;
    QLabel *label_22;
    QSpacerItem *horizontalSpacer_7;
    QSpinBox *delayBalance;
    QSpinBox *delayFlash;
    QSpinBox *delayAct;
    QLabel *label_25;
    QLabel *label_currRes;
    QDoubleSpinBox *fixRes;
    QGroupBox *cluster;
    QVBoxLayout *verticalLayout_5;
    QGridLayout *gridLayout_2;
    QLabel *label_10;
    QSpacerItem *horizontalSpacer_6;
    QDoubleSpinBox *diff_u_cluster;
    QDoubleSpinBox *max_u_cluster;
    QLabel *label_14;
    QDoubleSpinBox *min_u_cluster;
    QLabel *label_11;
    QGroupBox *grpGRBL_3;
    QVBoxLayout *verticalLayout_7;
    QGridLayout *gridLayout_5;
    QSpacerItem *horizontalSpacer_8;
    QLabel *label_12;
    QLabel *label_13;
    QLabel *label_16;
    QLabel *label_17;
    QLabel *label_18;
    QLabel *label_15;
    QDoubleSpinBox *diff_u_cell;
    QDoubleSpinBox *diff_t_cell;
    QDoubleSpinBox *max_u_cell;
    QDoubleSpinBox *min_u_cell;
    QDoubleSpinBox *max_t_cell;
    QDoubleSpinBox *min_t_cell;
    QGroupBox *cluster_4;
    QVBoxLayout *verticalLayout_3;
    QGridLayout *gridLayout_7;
    QLabel *label_28;
    QDoubleSpinBox *max_balance_i;
    QDoubleSpinBox *min_balance_i;
    QSpinBox *cnt_balance;
    QLabel *label_30;
    QLabel *label_29;
    QSpinBox *set_balance_i;
    QLabel *label_21;
    QSpacerItem *horizontalSpacer_10;
    QGroupBox *grpBatSim;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout_9;
    QLabel *label_8;
    QPushButton *pB_BatSimRegister;
    QHBoxLayout *horizontalLayout_6;
    QLabel *label_5;
    QLineEdit *ledit_BSLicenseDir;
    QPushButton *pB_FindBatSimLicense;
    QHBoxLayout *horizontalLayout_8;
    QLabel *label_7;
    QComboBox *cbBSBD;
    QSpacerItem *horizontalSpacer_3;
    QCheckBox *chkResBox;
    QLabel *label_23;
    QSpinBox *bsResIdx1;
    QLabel *label_27;
    QSpinBox *bsResIdx2;
    QHBoxLayout *horizontalLayout_11;
    QSpacerItem *horizontalSpacer_4;
    QLabel *label_BatNum;
    QLabel *label_35;
    QSpinBox *bsBatIdx1;
    QLabel *label_36;
    QSpinBox *bsBatIdx2;
    QGridLayout *gridLayout;
    QLabel *label_32;
    QLabel *label_31;
    QDoubleSpinBox *bsRes;
    QDoubleSpinBox *bsTemp;
    QLabel *label_9;
    QSpacerItem *horizontalSpacer_2;
    QDoubleSpinBox *bsCellVolt;
    QLabel *label_33;
    QDoubleSpinBox *bsCellCurr;
    QGroupBox *grpStaticPow;
    QVBoxLayout *verticalLayout_9;
    QGridLayout *gridLayout_6;
    QLabel *label_38;
    QDoubleSpinBox *staticPowSrcMin;
    QLabel *label_37;
    QLabel *label_19;
    QSpacerItem *horizontalSpacer_5;
    QDoubleSpinBox *staticPowBatMin;
    QDoubleSpinBox *staticPowSrcZero;
    QLabel *label_26;
    QLabel *label_20;
    QDoubleSpinBox *staticPowSrcMax;
    QDoubleSpinBox *staticPowBatMax;
    QLabel *label_39;
    QDoubleSpinBox *staticPowSleep;
    QHBoxLayout *horizontalLayout;
    QPushButton *cmdDefaults;
    QSpacerItem *horizontalSpacer;
    QPushButton *cmdOK;
    QPushButton *cmdCancel;

    void setupUi(QDialog *frmSettings)
    {
        if (frmSettings->objectName().isEmpty())
            frmSettings->setObjectName(QString::fromUtf8("frmSettings"));
        frmSettings->resize(639, 456);
        frmSettings->setStyleSheet(QString::fromUtf8("/*QWidget {\n"
"	font-size: 9pt;\n"
"}*/\n"
"\n"
"QSpinBox, QDoubleSpinBox {\n"
"	padding-top: 1px;\n"
"	padding-bottom: 1px;\n"
"}\n"
"\n"
"QGroupBox {\n"
"	border: none;\n"
"	padding-top: 16;\n"
"	font-weight: bold;\n"
"}"));
        frmSettings->setModal(true);
        verticalLayout_17 = new QVBoxLayout(frmSettings);
        verticalLayout_17->setObjectName(QString::fromUtf8("verticalLayout_17"));
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        listCategories = new QListWidget(frmSettings);
        listCategories->setObjectName(QString::fromUtf8("listCategories"));
        listCategories->setStyleSheet(QString::fromUtf8("QListWidget::item {\n"
"	height: 1.75em;\n"
"}"));
        listCategories->setSpacing(1);

        horizontalLayout_2->addWidget(listCategories);

        scrollSettings = new QScrollArea(frmSettings);
        scrollSettings->setObjectName(QString::fromUtf8("scrollSettings"));
        QSizePolicy sizePolicy(QSizePolicy::Minimum, QSizePolicy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(scrollSettings->sizePolicy().hasHeightForWidth());
        scrollSettings->setSizePolicy(sizePolicy);
        scrollSettings->setFrameShape(QFrame::NoFrame);
        scrollSettings->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
        scrollSettings->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        scrollSettings->setWidgetResizable(true);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName(QString::fromUtf8("scrollAreaWidgetContents"));
        scrollAreaWidgetContents->setGeometry(QRect(0, -660, 523, 1337));
        verticalLayout_4 = new QVBoxLayout(scrollAreaWidgetContents);
        verticalLayout_4->setObjectName(QString::fromUtf8("verticalLayout_4"));
        grpConnection = new QGroupBox(scrollAreaWidgetContents);
        grpConnection->setObjectName(QString::fromUtf8("grpConnection"));
        verticalLayout = new QVBoxLayout(grpConnection);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        label = new QLabel(grpConnection);
        label->setObjectName(QString::fromUtf8("label"));

        horizontalLayout_3->addWidget(label);

        cbCAN = new QComboBox(grpConnection);
        cbCAN->addItem(QString());
        cbCAN->setObjectName(QString::fromUtf8("cbCAN"));
        cbCAN->setEditable(true);

        horizontalLayout_3->addWidget(cbCAN);

        label_2 = new QLabel(grpConnection);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        horizontalLayout_3->addWidget(label_2);

        cbBaud = new QComboBox(grpConnection);
        cbBaud->addItem(QString());
        cbBaud->addItem(QString());
        cbBaud->setObjectName(QString::fromUtf8("cbBaud"));
        cbBaud->setEditable(true);

        horizontalLayout_3->addWidget(cbBaud);

        horizontalLayout_3->setStretch(1, 1);
        horizontalLayout_3->setStretch(3, 1);

        verticalLayout->addLayout(horizontalLayout_3);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        label_4 = new QLabel(grpConnection);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        horizontalLayout_5->addWidget(label_4);

        bmuHwVer = new QComboBox(grpConnection);
        bmuHwVer->addItem(QString());
        bmuHwVer->addItem(QString());
        bmuHwVer->addItem(QString());
        bmuHwVer->addItem(QString());
        bmuHwVer->setObjectName(QString::fromUtf8("bmuHwVer"));
        bmuHwVer->setEditable(true);

        horizontalLayout_5->addWidget(bmuHwVer);

        horizontalLayout_5->setStretch(1, 1);

        verticalLayout->addLayout(horizontalLayout_5);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        label_3 = new QLabel(grpConnection);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        horizontalLayout_4->addWidget(label_3);

        cbCPU = new QComboBox(grpConnection);
        cbCPU->addItem(QString());
        cbCPU->addItem(QString());
        cbCPU->addItem(QString());
        cbCPU->addItem(QString());
        cbCPU->setObjectName(QString::fromUtf8("cbCPU"));
        cbCPU->setEditable(true);

        horizontalLayout_4->addWidget(cbCPU);

        horizontalLayout_4->setStretch(1, 1);

        verticalLayout->addLayout(horizontalLayout_4);

        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setObjectName(QString::fromUtf8("horizontalLayout_7"));
        label_6 = new QLabel(grpConnection);
        label_6->setObjectName(QString::fromUtf8("label_6"));

        horizontalLayout_7->addWidget(label_6);

        ledit_binDir = new QLineEdit(grpConnection);
        ledit_binDir->setObjectName(QString::fromUtf8("ledit_binDir"));

        horizontalLayout_7->addWidget(ledit_binDir);

        pB_FindBinDir = new QPushButton(grpConnection);
        pB_FindBinDir->setObjectName(QString::fromUtf8("pB_FindBinDir"));

        horizontalLayout_7->addWidget(pB_FindBinDir);


        verticalLayout->addLayout(horizontalLayout_7);

        hl_cpu_2 = new QHBoxLayout();
        hl_cpu_2->setObjectName(QString::fromUtf8("hl_cpu_2"));
        label_cpu2 = new QLabel(grpConnection);
        label_cpu2->setObjectName(QString::fromUtf8("label_cpu2"));

        hl_cpu_2->addWidget(label_cpu2);

        cbCPU2 = new QComboBox(grpConnection);
        cbCPU2->addItem(QString());
        cbCPU2->setObjectName(QString::fromUtf8("cbCPU2"));
        cbCPU2->setEditable(true);

        hl_cpu_2->addWidget(cbCPU2);

        hl_cpu_2->setStretch(1, 1);

        verticalLayout->addLayout(hl_cpu_2);

        hl_fw_2 = new QHBoxLayout();
        hl_fw_2->setObjectName(QString::fromUtf8("hl_fw_2"));
        label_fw2 = new QLabel(grpConnection);
        label_fw2->setObjectName(QString::fromUtf8("label_fw2"));

        hl_fw_2->addWidget(label_fw2);

        ledit_binDir2 = new QLineEdit(grpConnection);
        ledit_binDir2->setObjectName(QString::fromUtf8("ledit_binDir2"));

        hl_fw_2->addWidget(ledit_binDir2);

        pB_FindBinDir2 = new QPushButton(grpConnection);
        pB_FindBinDir2->setObjectName(QString::fromUtf8("pB_FindBinDir2"));

        hl_fw_2->addWidget(pB_FindBinDir2);


        verticalLayout->addLayout(hl_fw_2);

        hl_fw_4 = new QHBoxLayout();
        hl_fw_4->setObjectName(QString::fromUtf8("hl_fw_4"));
        label_bd1 = new QLabel(grpConnection);
        label_bd1->setObjectName(QString::fromUtf8("label_bd1"));

        hl_fw_4->addWidget(label_bd1);

        ledit_jlinkSn1 = new QLineEdit(grpConnection);
        ledit_jlinkSn1->setObjectName(QString::fromUtf8("ledit_jlinkSn1"));
        ledit_jlinkSn1->setEnabled(false);

        hl_fw_4->addWidget(ledit_jlinkSn1);

        pB_SelJlink1 = new QPushButton(grpConnection);
        pB_SelJlink1->setObjectName(QString::fromUtf8("pB_SelJlink1"));

        hl_fw_4->addWidget(pB_SelJlink1);

        label_bd2 = new QLabel(grpConnection);
        label_bd2->setObjectName(QString::fromUtf8("label_bd2"));

        hl_fw_4->addWidget(label_bd2);

        ledit_jlinkSn2 = new QLineEdit(grpConnection);
        ledit_jlinkSn2->setObjectName(QString::fromUtf8("ledit_jlinkSn2"));
        ledit_jlinkSn2->setEnabled(false);

        hl_fw_4->addWidget(ledit_jlinkSn2);

        pB_SelJlink2 = new QPushButton(grpConnection);
        pB_SelJlink2->setObjectName(QString::fromUtf8("pB_SelJlink2"));

        hl_fw_4->addWidget(pB_SelJlink2);


        verticalLayout->addLayout(hl_fw_4);

        chkAuto = new QCheckBox(grpConnection);
        chkAuto->setObjectName(QString::fromUtf8("chkAuto"));
        chkAuto->setEnabled(false);

        verticalLayout->addWidget(chkAuto);


        verticalLayout_4->addWidget(grpConnection);

        grpPanels = new QGroupBox(scrollAreaWidgetContents);
        grpPanels->setObjectName(QString::fromUtf8("grpPanels"));
        gridLayout_3 = new QGridLayout(grpPanels);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        chkBatSimEn = new QCheckBox(grpPanels);
        chkBatSimEn->setObjectName(QString::fromUtf8("chkBatSimEn"));
        chkBatSimEn->setCheckable(true);
        chkBatSimEn->setChecked(false);

        gridLayout_3->addWidget(chkBatSimEn, 2, 1, 1, 1);

        chkSnTip = new QCheckBox(grpPanels);
        chkSnTip->setObjectName(QString::fromUtf8("chkSnTip"));

        gridLayout_3->addWidget(chkSnTip, 0, 0, 1, 1);

        chkSaveCpuId = new QCheckBox(grpPanels);
        chkSaveCpuId->setObjectName(QString::fromUtf8("chkSaveCpuId"));

        gridLayout_3->addWidget(chkSaveCpuId, 2, 0, 1, 1);

        chkFlash = new QCheckBox(grpPanels);
        chkFlash->setObjectName(QString::fromUtf8("chkFlash"));

        gridLayout_3->addWidget(chkFlash, 0, 1, 1, 1);

        chkFbFan = new QCheckBox(grpPanels);
        chkFbFan->setObjectName(QString::fromUtf8("chkFbFan"));

        gridLayout_3->addWidget(chkFbFan, 3, 0, 1, 1);

        chkStaticPowEn = new QCheckBox(grpPanels);
        chkStaticPowEn->setObjectName(QString::fromUtf8("chkStaticPowEn"));

        gridLayout_3->addWidget(chkStaticPowEn, 3, 1, 1, 1);


        verticalLayout_4->addWidget(grpPanels);

        cluster_52 = new QGroupBox(scrollAreaWidgetContents);
        cluster_52->setObjectName(QString::fromUtf8("cluster_52"));
        verticalLayout_8 = new QVBoxLayout(cluster_52);
        verticalLayout_8->setObjectName(QString::fromUtf8("verticalLayout_8"));
        chkRandomBal = new QCheckBox(cluster_52);
        chkRandomBal->setObjectName(QString::fromUtf8("chkRandomBal"));

        verticalLayout_8->addWidget(chkRandomBal);

        chkCaliTest = new QCheckBox(cluster_52);
        chkCaliTest->setObjectName(QString::fromUtf8("chkCaliTest"));

        verticalLayout_8->addWidget(chkCaliTest);

        horizontalLayout_10 = new QHBoxLayout();
        horizontalLayout_10->setObjectName(QString::fromUtf8("horizontalLayout_10"));
        label_40 = new QLabel(cluster_52);
        label_40->setObjectName(QString::fromUtf8("label_40"));

        horizontalLayout_10->addWidget(label_40);

        spCaliDiff = new QDoubleSpinBox(cluster_52);
        spCaliDiff->setObjectName(QString::fromUtf8("spCaliDiff"));
        spCaliDiff->setButtonSymbols(QAbstractSpinBox::NoButtons);
        spCaliDiff->setDecimals(1);
        spCaliDiff->setValue(10.000000000000000);

        horizontalLayout_10->addWidget(spCaliDiff);

        horizontalSpacer_9 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_10->addItem(horizontalSpacer_9);


        verticalLayout_8->addLayout(horizontalLayout_10);

        chkFlashx2 = new QCheckBox(cluster_52);
        chkFlashx2->setObjectName(QString::fromUtf8("chkFlashx2"));

        verticalLayout_8->addWidget(chkFlashx2);

        chkNoFireTest = new QCheckBox(cluster_52);
        chkNoFireTest->setObjectName(QString::fromUtf8("chkNoFireTest"));
        chkNoFireTest->setChecked(true);

        verticalLayout_8->addWidget(chkNoFireTest);

        chkBalFastTest = new QCheckBox(cluster_52);
        chkBalFastTest->setObjectName(QString::fromUtf8("chkBalFastTest"));

        verticalLayout_8->addWidget(chkBalFastTest);


        verticalLayout_4->addWidget(cluster_52);

        cluster_2 = new QGroupBox(scrollAreaWidgetContents);
        cluster_2->setObjectName(QString::fromUtf8("cluster_2"));
        verticalLayout_6 = new QVBoxLayout(cluster_2);
        verticalLayout_6->setObjectName(QString::fromUtf8("verticalLayout_6"));
        gridLayout_4 = new QGridLayout();
        gridLayout_4->setObjectName(QString::fromUtf8("gridLayout_4"));
        label_24 = new QLabel(cluster_2);
        label_24->setObjectName(QString::fromUtf8("label_24"));

        gridLayout_4->addWidget(label_24, 0, 0, 1, 1);

        label_22 = new QLabel(cluster_2);
        label_22->setObjectName(QString::fromUtf8("label_22"));

        gridLayout_4->addWidget(label_22, 1, 0, 1, 1);

        horizontalSpacer_7 = new QSpacerItem(6, 20, QSizePolicy::Fixed, QSizePolicy::Minimum);

        gridLayout_4->addItem(horizontalSpacer_7, 0, 2, 1, 1);

        delayBalance = new QSpinBox(cluster_2);
        delayBalance->setObjectName(QString::fromUtf8("delayBalance"));
        QFont font;
        font.setPointSize(9);
        delayBalance->setFont(font);
        delayBalance->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
        delayBalance->setButtonSymbols(QAbstractSpinBox::NoButtons);
        delayBalance->setMinimum(5);
        delayBalance->setMaximum(15);

        gridLayout_4->addWidget(delayBalance, 0, 4, 1, 1);

        delayFlash = new QSpinBox(cluster_2);
        delayFlash->setObjectName(QString::fromUtf8("delayFlash"));
        delayFlash->setFont(font);
        delayFlash->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
        delayFlash->setButtonSymbols(QAbstractSpinBox::NoButtons);

        gridLayout_4->addWidget(delayFlash, 0, 1, 1, 1);

        delayAct = new QSpinBox(cluster_2);
        delayAct->setObjectName(QString::fromUtf8("delayAct"));
        delayAct->setFont(font);
        delayAct->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
        delayAct->setButtonSymbols(QAbstractSpinBox::NoButtons);

        gridLayout_4->addWidget(delayAct, 1, 1, 1, 1);

        label_25 = new QLabel(cluster_2);
        label_25->setObjectName(QString::fromUtf8("label_25"));

        gridLayout_4->addWidget(label_25, 0, 3, 1, 1);

        label_currRes = new QLabel(cluster_2);
        label_currRes->setObjectName(QString::fromUtf8("label_currRes"));

        gridLayout_4->addWidget(label_currRes, 1, 3, 1, 1);

        fixRes = new QDoubleSpinBox(cluster_2);
        fixRes->setObjectName(QString::fromUtf8("fixRes"));
        fixRes->setFont(font);
        fixRes->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
        fixRes->setButtonSymbols(QAbstractSpinBox::NoButtons);
        fixRes->setMaximum(1000.000000000000000);
        fixRes->setValue(48.500000000000000);

        gridLayout_4->addWidget(fixRes, 1, 4, 1, 1);


        verticalLayout_6->addLayout(gridLayout_4);


        verticalLayout_4->addWidget(cluster_2);

        cluster = new QGroupBox(scrollAreaWidgetContents);
        cluster->setObjectName(QString::fromUtf8("cluster"));
        verticalLayout_5 = new QVBoxLayout(cluster);
        verticalLayout_5->setObjectName(QString::fromUtf8("verticalLayout_5"));
        gridLayout_2 = new QGridLayout();
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        label_10 = new QLabel(cluster);
        label_10->setObjectName(QString::fromUtf8("label_10"));

        gridLayout_2->addWidget(label_10, 1, 0, 1, 1);

        horizontalSpacer_6 = new QSpacerItem(6, 20, QSizePolicy::Fixed, QSizePolicy::Minimum);

        gridLayout_2->addItem(horizontalSpacer_6, 0, 2, 1, 1);

        diff_u_cluster = new QDoubleSpinBox(cluster);
        diff_u_cluster->setObjectName(QString::fromUtf8("diff_u_cluster"));
        diff_u_cluster->setFont(font);
        diff_u_cluster->setAlignment(Qt::AlignCenter);
        diff_u_cluster->setButtonSymbols(QAbstractSpinBox::NoButtons);

        gridLayout_2->addWidget(diff_u_cluster, 1, 4, 1, 1);

        max_u_cluster = new QDoubleSpinBox(cluster);
        max_u_cluster->setObjectName(QString::fromUtf8("max_u_cluster"));
        max_u_cluster->setFont(font);
        max_u_cluster->setAlignment(Qt::AlignCenter);
        max_u_cluster->setButtonSymbols(QAbstractSpinBox::NoButtons);
        max_u_cluster->setMaximum(300.000000000000000);

        gridLayout_2->addWidget(max_u_cluster, 0, 1, 1, 1);

        label_14 = new QLabel(cluster);
        label_14->setObjectName(QString::fromUtf8("label_14"));

        gridLayout_2->addWidget(label_14, 1, 3, 1, 1);

        min_u_cluster = new QDoubleSpinBox(cluster);
        min_u_cluster->setObjectName(QString::fromUtf8("min_u_cluster"));
        min_u_cluster->setFont(font);
        min_u_cluster->setAlignment(Qt::AlignCenter);
        min_u_cluster->setButtonSymbols(QAbstractSpinBox::NoButtons);

        gridLayout_2->addWidget(min_u_cluster, 1, 1, 1, 1);

        label_11 = new QLabel(cluster);
        label_11->setObjectName(QString::fromUtf8("label_11"));

        gridLayout_2->addWidget(label_11, 0, 0, 1, 1);


        verticalLayout_5->addLayout(gridLayout_2);


        verticalLayout_4->addWidget(cluster);

        grpGRBL_3 = new QGroupBox(scrollAreaWidgetContents);
        grpGRBL_3->setObjectName(QString::fromUtf8("grpGRBL_3"));
        verticalLayout_7 = new QVBoxLayout(grpGRBL_3);
        verticalLayout_7->setObjectName(QString::fromUtf8("verticalLayout_7"));
        gridLayout_5 = new QGridLayout();
        gridLayout_5->setObjectName(QString::fromUtf8("gridLayout_5"));
        horizontalSpacer_8 = new QSpacerItem(6, 20, QSizePolicy::Fixed, QSizePolicy::Minimum);

        gridLayout_5->addItem(horizontalSpacer_8, 0, 2, 1, 1);

        label_12 = new QLabel(grpGRBL_3);
        label_12->setObjectName(QString::fromUtf8("label_12"));

        gridLayout_5->addWidget(label_12, 0, 0, 1, 1);

        label_13 = new QLabel(grpGRBL_3);
        label_13->setObjectName(QString::fromUtf8("label_13"));

        gridLayout_5->addWidget(label_13, 1, 0, 1, 1);

        label_16 = new QLabel(grpGRBL_3);
        label_16->setObjectName(QString::fromUtf8("label_16"));

        gridLayout_5->addWidget(label_16, 2, 0, 1, 1);

        label_17 = new QLabel(grpGRBL_3);
        label_17->setObjectName(QString::fromUtf8("label_17"));

        gridLayout_5->addWidget(label_17, 3, 0, 1, 1);

        label_18 = new QLabel(grpGRBL_3);
        label_18->setObjectName(QString::fromUtf8("label_18"));

        gridLayout_5->addWidget(label_18, 3, 3, 1, 1);

        label_15 = new QLabel(grpGRBL_3);
        label_15->setObjectName(QString::fromUtf8("label_15"));

        gridLayout_5->addWidget(label_15, 1, 3, 1, 1);

        diff_u_cell = new QDoubleSpinBox(grpGRBL_3);
        diff_u_cell->setObjectName(QString::fromUtf8("diff_u_cell"));
        diff_u_cell->setFont(font);
        diff_u_cell->setAlignment(Qt::AlignCenter);
        diff_u_cell->setButtonSymbols(QAbstractSpinBox::NoButtons);
        diff_u_cell->setDecimals(3);

        gridLayout_5->addWidget(diff_u_cell, 1, 4, 1, 1);

        diff_t_cell = new QDoubleSpinBox(grpGRBL_3);
        diff_t_cell->setObjectName(QString::fromUtf8("diff_t_cell"));
        diff_t_cell->setFont(font);
        diff_t_cell->setAlignment(Qt::AlignCenter);
        diff_t_cell->setButtonSymbols(QAbstractSpinBox::NoButtons);

        gridLayout_5->addWidget(diff_t_cell, 3, 4, 1, 1);

        max_u_cell = new QDoubleSpinBox(grpGRBL_3);
        max_u_cell->setObjectName(QString::fromUtf8("max_u_cell"));
        max_u_cell->setFont(font);
        max_u_cell->setAlignment(Qt::AlignCenter);
        max_u_cell->setButtonSymbols(QAbstractSpinBox::NoButtons);

        gridLayout_5->addWidget(max_u_cell, 0, 1, 1, 1);

        min_u_cell = new QDoubleSpinBox(grpGRBL_3);
        min_u_cell->setObjectName(QString::fromUtf8("min_u_cell"));
        min_u_cell->setFont(font);
        min_u_cell->setAlignment(Qt::AlignCenter);
        min_u_cell->setButtonSymbols(QAbstractSpinBox::NoButtons);

        gridLayout_5->addWidget(min_u_cell, 1, 1, 1, 1);

        max_t_cell = new QDoubleSpinBox(grpGRBL_3);
        max_t_cell->setObjectName(QString::fromUtf8("max_t_cell"));
        max_t_cell->setFont(font);
        max_t_cell->setAlignment(Qt::AlignCenter);
        max_t_cell->setButtonSymbols(QAbstractSpinBox::NoButtons);

        gridLayout_5->addWidget(max_t_cell, 2, 1, 1, 1);

        min_t_cell = new QDoubleSpinBox(grpGRBL_3);
        min_t_cell->setObjectName(QString::fromUtf8("min_t_cell"));
        min_t_cell->setFont(font);
        min_t_cell->setAlignment(Qt::AlignCenter);
        min_t_cell->setButtonSymbols(QAbstractSpinBox::NoButtons);

        gridLayout_5->addWidget(min_t_cell, 3, 1, 1, 1);


        verticalLayout_7->addLayout(gridLayout_5);


        verticalLayout_4->addWidget(grpGRBL_3);

        cluster_4 = new QGroupBox(scrollAreaWidgetContents);
        cluster_4->setObjectName(QString::fromUtf8("cluster_4"));
        verticalLayout_3 = new QVBoxLayout(cluster_4);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        gridLayout_7 = new QGridLayout();
        gridLayout_7->setObjectName(QString::fromUtf8("gridLayout_7"));
        label_28 = new QLabel(cluster_4);
        label_28->setObjectName(QString::fromUtf8("label_28"));

        gridLayout_7->addWidget(label_28, 0, 0, 1, 1);

        max_balance_i = new QDoubleSpinBox(cluster_4);
        max_balance_i->setObjectName(QString::fromUtf8("max_balance_i"));
        max_balance_i->setFont(font);
        max_balance_i->setAlignment(Qt::AlignCenter);
        max_balance_i->setButtonSymbols(QAbstractSpinBox::NoButtons);
        max_balance_i->setSingleStep(0.100000000000000);

        gridLayout_7->addWidget(max_balance_i, 1, 4, 1, 1);

        min_balance_i = new QDoubleSpinBox(cluster_4);
        min_balance_i->setObjectName(QString::fromUtf8("min_balance_i"));
        min_balance_i->setFont(font);
        min_balance_i->setAlignment(Qt::AlignCenter);
        min_balance_i->setButtonSymbols(QAbstractSpinBox::NoButtons);
        min_balance_i->setSingleStep(0.100000000000000);

        gridLayout_7->addWidget(min_balance_i, 0, 4, 1, 1);

        cnt_balance = new QSpinBox(cluster_4);
        cnt_balance->setObjectName(QString::fromUtf8("cnt_balance"));
        cnt_balance->setFont(font);
        cnt_balance->setAlignment(Qt::AlignCenter);
        cnt_balance->setButtonSymbols(QAbstractSpinBox::NoButtons);
        cnt_balance->setMinimum(1);

        gridLayout_7->addWidget(cnt_balance, 1, 1, 1, 1);

        label_30 = new QLabel(cluster_4);
        label_30->setObjectName(QString::fromUtf8("label_30"));

        gridLayout_7->addWidget(label_30, 1, 0, 1, 1);

        label_29 = new QLabel(cluster_4);
        label_29->setObjectName(QString::fromUtf8("label_29"));

        gridLayout_7->addWidget(label_29, 1, 3, 1, 1);

        set_balance_i = new QSpinBox(cluster_4);
        set_balance_i->setObjectName(QString::fromUtf8("set_balance_i"));
        set_balance_i->setFont(font);
        set_balance_i->setAlignment(Qt::AlignCenter);
        set_balance_i->setButtonSymbols(QAbstractSpinBox::NoButtons);
        set_balance_i->setMinimum(1);

        gridLayout_7->addWidget(set_balance_i, 0, 1, 1, 1);

        label_21 = new QLabel(cluster_4);
        label_21->setObjectName(QString::fromUtf8("label_21"));

        gridLayout_7->addWidget(label_21, 0, 3, 1, 1);

        horizontalSpacer_10 = new QSpacerItem(6, 20, QSizePolicy::Fixed, QSizePolicy::Minimum);

        gridLayout_7->addItem(horizontalSpacer_10, 0, 2, 1, 1);


        verticalLayout_3->addLayout(gridLayout_7);


        verticalLayout_4->addWidget(cluster_4);

        grpBatSim = new QGroupBox(scrollAreaWidgetContents);
        grpBatSim->setObjectName(QString::fromUtf8("grpBatSim"));
        verticalLayout_2 = new QVBoxLayout(grpBatSim);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        horizontalLayout_9 = new QHBoxLayout();
        horizontalLayout_9->setObjectName(QString::fromUtf8("horizontalLayout_9"));
        label_8 = new QLabel(grpBatSim);
        label_8->setObjectName(QString::fromUtf8("label_8"));

        horizontalLayout_9->addWidget(label_8);

        pB_BatSimRegister = new QPushButton(grpBatSim);
        pB_BatSimRegister->setObjectName(QString::fromUtf8("pB_BatSimRegister"));

        horizontalLayout_9->addWidget(pB_BatSimRegister);


        verticalLayout_2->addLayout(horizontalLayout_9);

        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        label_5 = new QLabel(grpBatSim);
        label_5->setObjectName(QString::fromUtf8("label_5"));

        horizontalLayout_6->addWidget(label_5);

        ledit_BSLicenseDir = new QLineEdit(grpBatSim);
        ledit_BSLicenseDir->setObjectName(QString::fromUtf8("ledit_BSLicenseDir"));

        horizontalLayout_6->addWidget(ledit_BSLicenseDir);

        pB_FindBatSimLicense = new QPushButton(grpBatSim);
        pB_FindBatSimLicense->setObjectName(QString::fromUtf8("pB_FindBatSimLicense"));

        horizontalLayout_6->addWidget(pB_FindBatSimLicense);


        verticalLayout_2->addLayout(horizontalLayout_6);

        horizontalLayout_8 = new QHBoxLayout();
        horizontalLayout_8->setObjectName(QString::fromUtf8("horizontalLayout_8"));
        label_7 = new QLabel(grpBatSim);
        label_7->setObjectName(QString::fromUtf8("label_7"));

        horizontalLayout_8->addWidget(label_7);

        cbBSBD = new QComboBox(grpBatSim);
        cbBSBD->addItem(QString());
        cbBSBD->addItem(QString());
        cbBSBD->addItem(QString());
        cbBSBD->addItem(QString());
        cbBSBD->addItem(QString());
        cbBSBD->setObjectName(QString::fromUtf8("cbBSBD"));

        horizontalLayout_8->addWidget(cbBSBD);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_8->addItem(horizontalSpacer_3);

        chkResBox = new QCheckBox(grpBatSim);
        chkResBox->setObjectName(QString::fromUtf8("chkResBox"));

        horizontalLayout_8->addWidget(chkResBox);

        label_23 = new QLabel(grpBatSim);
        label_23->setObjectName(QString::fromUtf8("label_23"));

        horizontalLayout_8->addWidget(label_23);

        bsResIdx1 = new QSpinBox(grpBatSim);
        bsResIdx1->setObjectName(QString::fromUtf8("bsResIdx1"));
        bsResIdx1->setFont(font);
        bsResIdx1->setAlignment(Qt::AlignCenter);
        bsResIdx1->setButtonSymbols(QAbstractSpinBox::NoButtons);
        bsResIdx1->setMinimum(1);
        bsResIdx1->setValue(65);

        horizontalLayout_8->addWidget(bsResIdx1);

        label_27 = new QLabel(grpBatSim);
        label_27->setObjectName(QString::fromUtf8("label_27"));

        horizontalLayout_8->addWidget(label_27);

        bsResIdx2 = new QSpinBox(grpBatSim);
        bsResIdx2->setObjectName(QString::fromUtf8("bsResIdx2"));
        bsResIdx2->setFont(font);
        bsResIdx2->setAlignment(Qt::AlignCenter);
        bsResIdx2->setButtonSymbols(QAbstractSpinBox::NoButtons);
        bsResIdx2->setMinimum(1);
        bsResIdx2->setValue(96);

        horizontalLayout_8->addWidget(bsResIdx2);


        verticalLayout_2->addLayout(horizontalLayout_8);

        horizontalLayout_11 = new QHBoxLayout();
        horizontalLayout_11->setObjectName(QString::fromUtf8("horizontalLayout_11"));
        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_11->addItem(horizontalSpacer_4);

        label_BatNum = new QLabel(grpBatSim);
        label_BatNum->setObjectName(QString::fromUtf8("label_BatNum"));

        horizontalLayout_11->addWidget(label_BatNum);

        label_35 = new QLabel(grpBatSim);
        label_35->setObjectName(QString::fromUtf8("label_35"));

        horizontalLayout_11->addWidget(label_35);

        bsBatIdx1 = new QSpinBox(grpBatSim);
        bsBatIdx1->setObjectName(QString::fromUtf8("bsBatIdx1"));
        bsBatIdx1->setButtonSymbols(QAbstractSpinBox::NoButtons);
        bsBatIdx1->setMinimum(1);

        horizontalLayout_11->addWidget(bsBatIdx1);

        label_36 = new QLabel(grpBatSim);
        label_36->setObjectName(QString::fromUtf8("label_36"));

        horizontalLayout_11->addWidget(label_36);

        bsBatIdx2 = new QSpinBox(grpBatSim);
        bsBatIdx2->setObjectName(QString::fromUtf8("bsBatIdx2"));
        bsBatIdx2->setButtonSymbols(QAbstractSpinBox::NoButtons);
        bsBatIdx2->setMinimum(1);
        bsBatIdx2->setValue(16);

        horizontalLayout_11->addWidget(bsBatIdx2);


        verticalLayout_2->addLayout(horizontalLayout_11);

        gridLayout = new QGridLayout();
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        label_32 = new QLabel(grpBatSim);
        label_32->setObjectName(QString::fromUtf8("label_32"));

        gridLayout->addWidget(label_32, 0, 3, 1, 1);

        label_31 = new QLabel(grpBatSim);
        label_31->setObjectName(QString::fromUtf8("label_31"));

        gridLayout->addWidget(label_31, 0, 0, 1, 1);

        bsRes = new QDoubleSpinBox(grpBatSim);
        bsRes->setObjectName(QString::fromUtf8("bsRes"));
        bsRes->setFont(font);
        bsRes->setAlignment(Qt::AlignCenter);
        bsRes->setButtonSymbols(QAbstractSpinBox::NoButtons);
        bsRes->setMaximum(100.000000000000000);
        bsRes->setSingleStep(0.100000000000000);
        bsRes->setValue(10.000000000000000);

        gridLayout->addWidget(bsRes, 0, 1, 1, 1);

        bsTemp = new QDoubleSpinBox(grpBatSim);
        bsTemp->setObjectName(QString::fromUtf8("bsTemp"));
        bsTemp->setFont(font);
        bsTemp->setAlignment(Qt::AlignCenter);
        bsTemp->setButtonSymbols(QAbstractSpinBox::NoButtons);
        bsTemp->setSingleStep(0.100000000000000);
        bsTemp->setValue(25.000000000000000);

        gridLayout->addWidget(bsTemp, 0, 4, 1, 1);

        label_9 = new QLabel(grpBatSim);
        label_9->setObjectName(QString::fromUtf8("label_9"));

        gridLayout->addWidget(label_9, 1, 0, 1, 1);

        horizontalSpacer_2 = new QSpacerItem(6, 20, QSizePolicy::Fixed, QSizePolicy::Minimum);

        gridLayout->addItem(horizontalSpacer_2, 0, 2, 1, 1);

        bsCellVolt = new QDoubleSpinBox(grpBatSim);
        bsCellVolt->setObjectName(QString::fromUtf8("bsCellVolt"));
        bsCellVolt->setFont(font);
        bsCellVolt->setAlignment(Qt::AlignCenter);
        bsCellVolt->setButtonSymbols(QAbstractSpinBox::NoButtons);
        bsCellVolt->setMaximum(4.000000000000000);
        bsCellVolt->setSingleStep(0.100000000000000);
        bsCellVolt->setValue(3.300000000000000);

        gridLayout->addWidget(bsCellVolt, 1, 1, 1, 1);

        label_33 = new QLabel(grpBatSim);
        label_33->setObjectName(QString::fromUtf8("label_33"));

        gridLayout->addWidget(label_33, 1, 3, 1, 1);

        bsCellCurr = new QDoubleSpinBox(grpBatSim);
        bsCellCurr->setObjectName(QString::fromUtf8("bsCellCurr"));
        bsCellCurr->setFont(font);
        bsCellCurr->setAlignment(Qt::AlignCenter);
        bsCellCurr->setButtonSymbols(QAbstractSpinBox::NoButtons);
        bsCellCurr->setMaximum(5.000000000000000);
        bsCellCurr->setSingleStep(0.100000000000000);
        bsCellCurr->setValue(3.000000000000000);

        gridLayout->addWidget(bsCellCurr, 1, 4, 1, 1);


        verticalLayout_2->addLayout(gridLayout);


        verticalLayout_4->addWidget(grpBatSim);

        grpStaticPow = new QGroupBox(scrollAreaWidgetContents);
        grpStaticPow->setObjectName(QString::fromUtf8("grpStaticPow"));
        verticalLayout_9 = new QVBoxLayout(grpStaticPow);
        verticalLayout_9->setObjectName(QString::fromUtf8("verticalLayout_9"));
        gridLayout_6 = new QGridLayout();
        gridLayout_6->setObjectName(QString::fromUtf8("gridLayout_6"));
        label_38 = new QLabel(grpStaticPow);
        label_38->setObjectName(QString::fromUtf8("label_38"));

        gridLayout_6->addWidget(label_38, 2, 4, 1, 1);

        staticPowSrcMin = new QDoubleSpinBox(grpStaticPow);
        staticPowSrcMin->setObjectName(QString::fromUtf8("staticPowSrcMin"));
        staticPowSrcMin->setAlignment(Qt::AlignCenter);
        staticPowSrcMin->setButtonSymbols(QAbstractSpinBox::NoButtons);
        staticPowSrcMin->setMaximum(500.000000000000000);

        gridLayout_6->addWidget(staticPowSrcMin, 1, 5, 1, 1);

        label_37 = new QLabel(grpStaticPow);
        label_37->setObjectName(QString::fromUtf8("label_37"));

        gridLayout_6->addWidget(label_37, 2, 0, 1, 1);

        label_19 = new QLabel(grpStaticPow);
        label_19->setObjectName(QString::fromUtf8("label_19"));

        gridLayout_6->addWidget(label_19, 0, 0, 1, 1);

        horizontalSpacer_5 = new QSpacerItem(6, 20, QSizePolicy::Fixed, QSizePolicy::Minimum);

        gridLayout_6->addItem(horizontalSpacer_5, 0, 2, 1, 1);

        staticPowBatMin = new QDoubleSpinBox(grpStaticPow);
        staticPowBatMin->setObjectName(QString::fromUtf8("staticPowBatMin"));
        staticPowBatMin->setAlignment(Qt::AlignCenter);
        staticPowBatMin->setButtonSymbols(QAbstractSpinBox::NoButtons);
        staticPowBatMin->setMaximum(500.000000000000000);

        gridLayout_6->addWidget(staticPowBatMin, 2, 5, 1, 1);

        staticPowSrcZero = new QDoubleSpinBox(grpStaticPow);
        staticPowSrcZero->setObjectName(QString::fromUtf8("staticPowSrcZero"));
        staticPowSrcZero->setAlignment(Qt::AlignCenter);
        staticPowSrcZero->setButtonSymbols(QAbstractSpinBox::NoButtons);
        staticPowSrcZero->setMaximum(500.000000000000000);

        gridLayout_6->addWidget(staticPowSrcZero, 0, 1, 1, 1);

        label_26 = new QLabel(grpStaticPow);
        label_26->setObjectName(QString::fromUtf8("label_26"));

        gridLayout_6->addWidget(label_26, 1, 4, 1, 1);

        label_20 = new QLabel(grpStaticPow);
        label_20->setObjectName(QString::fromUtf8("label_20"));

        gridLayout_6->addWidget(label_20, 1, 0, 1, 1);

        staticPowSrcMax = new QDoubleSpinBox(grpStaticPow);
        staticPowSrcMax->setObjectName(QString::fromUtf8("staticPowSrcMax"));
        staticPowSrcMax->setAlignment(Qt::AlignCenter);
        staticPowSrcMax->setButtonSymbols(QAbstractSpinBox::NoButtons);
        staticPowSrcMax->setMaximum(500.000000000000000);

        gridLayout_6->addWidget(staticPowSrcMax, 1, 1, 1, 1);

        staticPowBatMax = new QDoubleSpinBox(grpStaticPow);
        staticPowBatMax->setObjectName(QString::fromUtf8("staticPowBatMax"));
        staticPowBatMax->setAlignment(Qt::AlignCenter);
        staticPowBatMax->setButtonSymbols(QAbstractSpinBox::NoButtons);
        staticPowBatMax->setMaximum(50.000000000000000);

        gridLayout_6->addWidget(staticPowBatMax, 2, 1, 1, 1);

        label_39 = new QLabel(grpStaticPow);
        label_39->setObjectName(QString::fromUtf8("label_39"));

        gridLayout_6->addWidget(label_39, 0, 4, 1, 1);

        staticPowSleep = new QDoubleSpinBox(grpStaticPow);
        staticPowSleep->setObjectName(QString::fromUtf8("staticPowSleep"));
        staticPowSleep->setAlignment(Qt::AlignCenter);
        staticPowSleep->setButtonSymbols(QAbstractSpinBox::NoButtons);
        staticPowSleep->setMinimum(1.000000000000000);
        staticPowSleep->setMaximum(10.000000000000000);
        staticPowSleep->setValue(3.000000000000000);

        gridLayout_6->addWidget(staticPowSleep, 0, 5, 1, 1);


        verticalLayout_9->addLayout(gridLayout_6);


        verticalLayout_4->addWidget(grpStaticPow);

        scrollSettings->setWidget(scrollAreaWidgetContents);

        horizontalLayout_2->addWidget(scrollSettings);

        horizontalLayout_2->setStretch(0, 1);
        horizontalLayout_2->setStretch(1, 5);

        verticalLayout_17->addLayout(horizontalLayout_2);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        cmdDefaults = new QPushButton(frmSettings);
        cmdDefaults->setObjectName(QString::fromUtf8("cmdDefaults"));
        cmdDefaults->setAutoDefault(false);

        horizontalLayout->addWidget(cmdDefaults);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        cmdOK = new QPushButton(frmSettings);
        cmdOK->setObjectName(QString::fromUtf8("cmdOK"));
        cmdOK->setAutoDefault(false);

        horizontalLayout->addWidget(cmdOK);

        cmdCancel = new QPushButton(frmSettings);
        cmdCancel->setObjectName(QString::fromUtf8("cmdCancel"));
        cmdCancel->setAutoDefault(false);

        horizontalLayout->addWidget(cmdCancel);


        verticalLayout_17->addLayout(horizontalLayout);

        QWidget::setTabOrder(scrollSettings, cbCAN);
        QWidget::setTabOrder(cbCAN, cbBaud);
        QWidget::setTabOrder(cbBaud, cmdDefaults);
        QWidget::setTabOrder(cmdDefaults, cmdOK);
        QWidget::setTabOrder(cmdOK, cmdCancel);

        retranslateUi(frmSettings);

        QMetaObject::connectSlotsByName(frmSettings);
    } // setupUi

    void retranslateUi(QDialog *frmSettings)
    {
        frmSettings->setWindowTitle(QCoreApplication::translate("frmSettings", "Settings", nullptr));
        grpConnection->setTitle(QCoreApplication::translate("frmSettings", "\350\277\236\346\216\245", nullptr));
        label->setText(QCoreApplication::translate("frmSettings", "CAN\345\236\213\345\217\267", nullptr));
        cbCAN->setItemText(0, QCoreApplication::translate("frmSettings", "USBCANII-C", nullptr));

        label_2->setText(QCoreApplication::translate("frmSettings", "\346\263\242\347\211\271\347\216\207", nullptr));
        cbBaud->setItemText(0, QCoreApplication::translate("frmSettings", "125K", nullptr));
        cbBaud->setItemText(1, QCoreApplication::translate("frmSettings", "500K", nullptr));

        cbBaud->setCurrentText(QCoreApplication::translate("frmSettings", "125K", nullptr));
        label_4->setText(QCoreApplication::translate("frmSettings", "\347\241\254\344\275\223\347\211\210\346\234\254", nullptr));
        bmuHwVer->setItemText(0, QCoreApplication::translate("frmSettings", "BMU3.0", nullptr));
        bmuHwVer->setItemText(1, QCoreApplication::translate("frmSettings", "BMU-KB16SA(MOS\347\237\251\351\230\265\344\270\273\345\212\250\345\235\207\350\241\241)", nullptr));
        bmuHwVer->setItemText(2, QCoreApplication::translate("frmSettings", "BMU-KB16SA+(\345\271\266\345\205\205)", nullptr));
        bmuHwVer->setItemText(3, QCoreApplication::translate("frmSettings", "BMU-KB52SA(\346\266\262\345\206\267)", nullptr));

        label_3->setText(QCoreApplication::translate("frmSettings", "BMU\345\236\213\345\217\267", nullptr));
        cbCPU->setItemText(0, QCoreApplication::translate("frmSettings", "STM32F103RC", nullptr));
        cbCPU->setItemText(1, QCoreApplication::translate("frmSettings", "STM32G030F6", nullptr));
        cbCPU->setItemText(2, QCoreApplication::translate("frmSettings", "GD32F103C8", nullptr));
        cbCPU->setItemText(3, QCoreApplication::translate("frmSettings", "GD32F303VC", nullptr));

        label_6->setText(QCoreApplication::translate("frmSettings", "\345\233\272\344\273\266\350\267\257\345\276\204", nullptr));
        pB_FindBinDir->setText(QCoreApplication::translate("frmSettings", "\346\265\217\350\247\210", nullptr));
        label_cpu2->setText(QCoreApplication::translate("frmSettings", "\346\266\262\345\206\267\345\272\225\346\235\277\345\236\213\345\217\267", nullptr));
        cbCPU2->setItemText(0, QCoreApplication::translate("frmSettings", "STM32G030F6", nullptr));

        label_fw2->setText(QCoreApplication::translate("frmSettings", "\346\266\262\345\206\267\345\272\225\346\235\277\345\233\272\344\273\266\350\267\257\345\276\204", nullptr));
        pB_FindBinDir2->setText(QCoreApplication::translate("frmSettings", "\346\265\217\350\247\210", nullptr));
        label_bd1->setText(QCoreApplication::translate("frmSettings", "\344\270\212\346\235\277\347\203\247\345\275\225jlink", nullptr));
        pB_SelJlink1->setText(QCoreApplication::translate("frmSettings", "\351\200\211\346\213\251", nullptr));
        label_bd2->setText(QCoreApplication::translate("frmSettings", "\344\270\213\346\235\277\347\203\247\345\275\225jlink", nullptr));
        pB_SelJlink2->setText(QCoreApplication::translate("frmSettings", "\351\200\211\346\213\251", nullptr));
        chkAuto->setText(QCoreApplication::translate("frmSettings", "\350\207\252\345\212\250\346\265\213\350\257\225", nullptr));
        grpPanels->setTitle(QCoreApplication::translate("frmSettings", "\345\212\237\350\203\275", nullptr));
        chkBatSimEn->setText(QCoreApplication::translate("frmSettings", "\345\220\257\347\224\250\347\224\265\346\261\240\346\250\241\346\213\237\345\231\250", nullptr));
        chkSnTip->setText(QCoreApplication::translate("frmSettings", "\345\272\217\345\210\227\345\217\267\346\217\220\347\244\272", nullptr));
        chkSaveCpuId->setText(QCoreApplication::translate("frmSettings", "\344\277\235\345\255\230CPU\345\272\217\345\210\227\345\217\267", nullptr));
        chkFlash->setText(QCoreApplication::translate("frmSettings", "\350\207\252\345\212\250\347\203\247\345\275\225", nullptr));
        chkFbFan->setText(QCoreApplication::translate("frmSettings", "F00\347\211\271\346\234\211 \345\217\215\351\246\210\350\260\203\351\200\237\351\243\216\346\234\272\345\222\214\345\234\260\345\235\200\347\272\277\350\207\252\346\265\213", nullptr));
        chkStaticPowEn->setText(QCoreApplication::translate("frmSettings", "\345\220\257\347\224\250\351\235\231\346\200\201\345\212\237\350\200\227\346\265\213\350\257\225", nullptr));
        cluster_52->setTitle(QCoreApplication::translate("frmSettings", "\346\266\262\345\206\267\347\211\271\346\256\212\350\256\276\347\275\256", nullptr));
        chkRandomBal->setText(QCoreApplication::translate("frmSettings", "\351\200\232\351\201\223\345\235\207\350\241\241\351\241\272\345\272\217\351\232\217\346\234\272", nullptr));
        chkCaliTest->setText(QCoreApplication::translate("frmSettings", "\345\220\257\347\224\250\346\266\262\345\206\267\346\240\241\345\207\206\345\222\214\345\214\272\351\227\264\347\224\265\345\216\213\346\265\213\350\257\225", nullptr));
        label_40->setText(QCoreApplication::translate("frmSettings", "\345\205\201\350\256\270\346\240\241\345\207\206\347\232\204\347\224\265\345\216\213\345\267\256\345\200\274\346\234\200\345\244\247\350\214\203\345\233\264", nullptr));
        spCaliDiff->setSuffix(QCoreApplication::translate("frmSettings", "mV", nullptr));
        chkFlashx2->setText(QCoreApplication::translate("frmSettings", "\346\266\262\345\206\267\344\270\212\344\270\213\346\235\277\345\220\214\346\227\266\347\203\247\345\275\225", nullptr));
        chkNoFireTest->setText(QCoreApplication::translate("frmSettings", "\344\270\215\350\277\233\350\241\214\345\271\262\346\216\245\347\202\271\346\265\213\350\257\225", nullptr));
        chkBalFastTest->setText(QCoreApplication::translate("frmSettings", "\345\235\207\350\241\241\345\277\253\351\200\237\346\265\213\350\257\225(\345\213\276\351\200\211\346\227\266\357\274\214\351\207\207\346\240\267\347\202\271\350\276\203\345\260\221\357\274\214\346\265\213\350\257\225\351\200\237\345\272\246\350\276\203\345\277\253\357\274\233\344\270\215\345\213\276\351\200\211\346\227\266\357\274\214\345\235\207\350\241\241\347\224\265\346\265\201\346\233\264\345\207\206\347\241\256\357\274\211", nullptr));
        cluster_2->setTitle(QCoreApplication::translate("frmSettings", "\346\265\213\350\257\225\345\217\202\346\225\260", nullptr));
        label_24->setText(QCoreApplication::translate("frmSettings", "\347\203\247\345\275\225\345\273\266\350\277\237(s)", nullptr));
        label_22->setText(QCoreApplication::translate("frmSettings", "\346\223\215\344\275\234\347\255\211\345\276\205(s)", nullptr));
        label_25->setText(QCoreApplication::translate("frmSettings", "\345\235\207\350\241\241\350\266\205\346\227\266(s)", nullptr));
        label_currRes->setText(QCoreApplication::translate("frmSettings", "\347\224\265\346\265\201\350\256\241\347\256\227\351\230\273\345\200\274(m\316\251)", nullptr));
        cluster->setTitle(QCoreApplication::translate("frmSettings", "PACK\345\217\202\346\225\260", nullptr));
        label_10->setText(QCoreApplication::translate("frmSettings", "\346\200\273\345\216\213\344\270\213\351\231\220(V)", nullptr));
        label_14->setText(QCoreApplication::translate("frmSettings", "\350\257\257\345\267\256\351\231\220\345\200\274(V)", nullptr));
        label_11->setText(QCoreApplication::translate("frmSettings", "\346\200\273\345\216\213\344\270\212\351\231\220(V)", nullptr));
        grpGRBL_3->setTitle(QCoreApplication::translate("frmSettings", "\345\215\225\344\275\223\345\217\202\346\225\260", nullptr));
        label_12->setText(QCoreApplication::translate("frmSettings", "\347\224\265\345\216\213\344\270\212\351\231\220(V)", nullptr));
        label_13->setText(QCoreApplication::translate("frmSettings", "\347\224\265\345\216\213\344\270\213\351\231\220(V)", nullptr));
        label_16->setText(QCoreApplication::translate("frmSettings", "\346\270\251\345\272\246\344\270\212\351\231\220(\342\204\203)", nullptr));
        label_17->setText(QCoreApplication::translate("frmSettings", "\346\270\251\345\272\246\344\270\213\351\231\220(\342\204\203)", nullptr));
        label_18->setText(QCoreApplication::translate("frmSettings", "\350\257\257\345\267\256\351\231\220\345\200\274(\342\204\203)", nullptr));
        label_15->setText(QCoreApplication::translate("frmSettings", "\350\257\257\345\267\256\351\231\220\345\200\274(V)", nullptr));
        cluster_4->setTitle(QCoreApplication::translate("frmSettings", "\345\235\207\350\241\241\345\217\202\346\225\260", nullptr));
        label_28->setText(QCoreApplication::translate("frmSettings", "\345\235\207\350\241\241\347\224\265\346\265\201\350\256\276\345\256\232(A)", nullptr));
        label_30->setText(QCoreApplication::translate("frmSettings", "\345\235\207\350\241\241\345\260\235\350\257\225\346\254\241\346\225\260", nullptr));
        label_29->setText(QCoreApplication::translate("frmSettings", "\345\235\207\350\241\241\347\224\265\346\265\201\344\270\212\351\231\220(A)", nullptr));
        label_21->setText(QCoreApplication::translate("frmSettings", "\345\235\207\350\241\241\347\224\265\346\265\201\344\270\213\351\231\220(A)", nullptr));
        grpBatSim->setTitle(QCoreApplication::translate("frmSettings", "\347\224\265\346\261\240\346\250\241\346\213\237\345\231\250", nullptr));
        label_8->setText(QCoreApplication::translate("frmSettings", "\345\246\202\346\236\234\350\257\245\347\224\265\350\204\221\350\277\230\346\234\252\346\263\250\345\206\214\347\224\265\346\261\240\346\250\241\346\213\237\345\231\250\357\274\214\350\257\267\350\201\224\347\263\273\347\221\236\350\203\275\345\224\256\345\220\216\350\216\267\345\217\226\346\263\250\345\206\214\347\240\201", nullptr));
        pB_BatSimRegister->setText(QCoreApplication::translate("frmSettings", "\346\263\250\345\206\214", nullptr));
        label_5->setText(QCoreApplication::translate("frmSettings", "\346\250\241\346\213\237\345\231\250License\350\267\257\345\276\204", nullptr));
        pB_FindBatSimLicense->setText(QCoreApplication::translate("frmSettings", "\346\265\217\350\247\210", nullptr));
        label_7->setText(QCoreApplication::translate("frmSettings", "\344\270\262\345\217\243\346\263\242\347\211\271\347\216\207", nullptr));
        cbBSBD->setItemText(0, QCoreApplication::translate("frmSettings", "9600", nullptr));
        cbBSBD->setItemText(1, QCoreApplication::translate("frmSettings", "19200", nullptr));
        cbBSBD->setItemText(2, QCoreApplication::translate("frmSettings", "38400", nullptr));
        cbBSBD->setItemText(3, QCoreApplication::translate("frmSettings", "57600", nullptr));
        cbBSBD->setItemText(4, QCoreApplication::translate("frmSettings", "115200", nullptr));

        cbBSBD->setCurrentText(QCoreApplication::translate("frmSettings", "9600", nullptr));
        chkResBox->setText(QCoreApplication::translate("frmSettings", "\345\220\257\347\224\250\347\224\265\351\230\273\347\256\261", nullptr));
        label_23->setText(QCoreApplication::translate("frmSettings", "\347\224\265\351\230\273\347\256\261\345\217\267\357\274\232", nullptr));
        label_27->setText(QCoreApplication::translate("frmSettings", "\350\207\263", nullptr));
        label_BatNum->setText(QCoreApplication::translate("frmSettings", "<<<!!!\350\257\267\347\241\256\344\277\235\350\277\236\346\216\245\347\232\204\347\224\265\346\261\240\347\256\261\345\272\217\345\217\267\350\277\236\347\273\255!!!>>>\345\267\262\351\200\211\347\224\265\346\261\240\346\225\260\357\274\232", nullptr));
        label_35->setText(QCoreApplication::translate("frmSettings", "\347\224\265\346\261\240\347\256\261\345\217\267\357\274\232", nullptr));
        label_36->setText(QCoreApplication::translate("frmSettings", "\350\207\263", nullptr));
        label_32->setText(QCoreApplication::translate("frmSettings", "\351\230\273\345\200\274\345\217\202\350\200\203\346\270\251\345\272\246(\342\204\203)", nullptr));
        label_31->setText(QCoreApplication::translate("frmSettings", "\347\224\265\351\230\273\347\256\261\351\230\273\345\200\274(K\316\251)", nullptr));
        label_9->setText(QCoreApplication::translate("frmSettings", "\346\250\241\346\213\237\347\224\265\346\261\240\347\224\265\345\216\213(V)", nullptr));
        label_33->setText(QCoreApplication::translate("frmSettings", "\346\250\241\346\213\237\347\224\265\346\261\240\347\224\265\346\265\201\344\270\212\351\231\220(A)", nullptr));
        grpStaticPow->setTitle(QCoreApplication::translate("frmSettings", "\351\235\231\346\200\201\345\212\237\350\200\227\346\265\213\350\257\225\345\217\202\346\225\260", nullptr));
        label_38->setText(QCoreApplication::translate("frmSettings", "AFE\351\235\231\346\200\201\345\212\237\350\200\227\344\270\213\351\231\220", nullptr));
        staticPowSrcMin->setSuffix(QCoreApplication::translate("frmSettings", "mA", nullptr));
        label_37->setText(QCoreApplication::translate("frmSettings", "AFE\351\235\231\346\200\201\345\212\237\350\200\227\344\270\212\351\231\220", nullptr));
        label_19->setText(QCoreApplication::translate("frmSettings", "\345\267\245\350\243\205\345\212\237\350\200\227", nullptr));
        staticPowBatMin->setSuffix(QCoreApplication::translate("frmSettings", "mA", nullptr));
        staticPowSrcZero->setSuffix(QCoreApplication::translate("frmSettings", "mA", nullptr));
        label_26->setText(QCoreApplication::translate("frmSettings", "BMU\351\235\231\346\200\201\345\212\237\350\200\227\344\270\213\351\231\220", nullptr));
        label_20->setText(QCoreApplication::translate("frmSettings", "BMU\351\235\231\346\200\201\345\212\237\350\200\227\344\270\212\351\231\220", nullptr));
        staticPowSrcMax->setSuffix(QCoreApplication::translate("frmSettings", "mA", nullptr));
        staticPowBatMax->setSuffix(QCoreApplication::translate("frmSettings", "mA", nullptr));
        label_39->setText(QCoreApplication::translate("frmSettings", "AFE\344\274\221\347\234\240\345\212\237\350\200\227\344\270\212\351\231\220", nullptr));
        staticPowSleep->setSuffix(QCoreApplication::translate("frmSettings", "mA", nullptr));
        cmdDefaults->setText(QCoreApplication::translate("frmSettings", "\346\201\242\345\244\215\351\273\230\350\256\244", nullptr));
        cmdOK->setText(QCoreApplication::translate("frmSettings", "\344\277\235\345\255\230", nullptr));
        cmdCancel->setText(QCoreApplication::translate("frmSettings", "\345\217\226\346\266\210", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmSettings: public Ui_frmSettings {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMSETTINGS_H
