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
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_3;
    QComboBox *cbCPU;
    QHBoxLayout *horizontalLayout_5;
    QLabel *label_4;
    QComboBox *bmuHwVer;
    QHBoxLayout *horizontalLayout_7;
    QLabel *label_6;
    QLineEdit *ledit_binDir;
    QPushButton *pB_FindBinDir;
    QGroupBox *grpPanels;
    QGridLayout *gridLayout_3;
    QCheckBox *chkAuto;
    QCheckBox *chkFlash;
    QCheckBox *chkSaveCpuId;
    QCheckBox *chkSnTip;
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
    QLabel *label_26;
    QDoubleSpinBox *fixRes;
    QGroupBox *cluster;
    QVBoxLayout *verticalLayout_5;
    QGridLayout *gridLayout_2;
    QLabel *label_10;
    QLabel *label_14;
    QSpacerItem *horizontalSpacer_6;
    QLabel *label_11;
    QLabel *label_19;
    QLabel *label_20;
    QSpinBox *n_cell;
    QSpinBox *t_cell;
    QDoubleSpinBox *min_u_cluster;
    QDoubleSpinBox *diff_u_cluster;
    QDoubleSpinBox *max_u_cluster;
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
    QVBoxLayout *verticalLayout_9;
    QGridLayout *gridLayout_7;
    QLabel *label_21;
    QLabel *label_28;
    QDoubleSpinBox *min_balance_i;
    QSpacerItem *horizontalSpacer_10;
    QSpinBox *set_balance_i;
    QLabel *label_29;
    QDoubleSpinBox *max_balance_i;
    QLabel *label_30;
    QSpinBox *cnt_balance;
    QHBoxLayout *horizontalLayout;
    QPushButton *cmdDefaults;
    QSpacerItem *horizontalSpacer;
    QPushButton *cmdOK;
    QPushButton *cmdCancel;

    void setupUi(QDialog *frmSettings)
    {
        if (frmSettings->objectName().isEmpty())
            frmSettings->setObjectName(QString::fromUtf8("frmSettings"));
        frmSettings->resize(580, 452);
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
        scrollAreaWidgetContents->setGeometry(QRect(0, -104, 426, 721));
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

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        label_3 = new QLabel(grpConnection);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        horizontalLayout_4->addWidget(label_3);

        cbCPU = new QComboBox(grpConnection);
        cbCPU->addItem(QString());
        cbCPU->addItem(QString());
        cbCPU->setObjectName(QString::fromUtf8("cbCPU"));
        cbCPU->setEditable(true);

        horizontalLayout_4->addWidget(cbCPU);

        horizontalLayout_4->setStretch(1, 1);

        verticalLayout->addLayout(horizontalLayout_4);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        label_4 = new QLabel(grpConnection);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        horizontalLayout_5->addWidget(label_4);

        bmuHwVer = new QComboBox(grpConnection);
        bmuHwVer->addItem(QString());
        bmuHwVer->addItem(QString());
        bmuHwVer->setObjectName(QString::fromUtf8("bmuHwVer"));
        bmuHwVer->setEditable(true);

        horizontalLayout_5->addWidget(bmuHwVer);

        horizontalLayout_5->setStretch(1, 1);

        verticalLayout->addLayout(horizontalLayout_5);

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


        verticalLayout_4->addWidget(grpConnection);

        grpPanels = new QGroupBox(scrollAreaWidgetContents);
        grpPanels->setObjectName(QString::fromUtf8("grpPanels"));
        gridLayout_3 = new QGridLayout(grpPanels);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        chkAuto = new QCheckBox(grpPanels);
        chkAuto->setObjectName(QString::fromUtf8("chkAuto"));
        chkAuto->setEnabled(false);

        gridLayout_3->addWidget(chkAuto, 0, 0, 1, 1);

        chkFlash = new QCheckBox(grpPanels);
        chkFlash->setObjectName(QString::fromUtf8("chkFlash"));

        gridLayout_3->addWidget(chkFlash, 0, 1, 1, 1);

        chkSaveCpuId = new QCheckBox(grpPanels);
        chkSaveCpuId->setObjectName(QString::fromUtf8("chkSaveCpuId"));

        gridLayout_3->addWidget(chkSaveCpuId, 3, 0, 1, 1);

        chkSnTip = new QCheckBox(grpPanels);
        chkSnTip->setObjectName(QString::fromUtf8("chkSnTip"));

        gridLayout_3->addWidget(chkSnTip, 1, 0, 1, 1);


        verticalLayout_4->addWidget(grpPanels);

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
        delayBalance->setMaximum(99999);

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

        label_26 = new QLabel(cluster_2);
        label_26->setObjectName(QString::fromUtf8("label_26"));

        gridLayout_4->addWidget(label_26, 1, 3, 1, 1);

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

        label_14 = new QLabel(cluster);
        label_14->setObjectName(QString::fromUtf8("label_14"));

        gridLayout_2->addWidget(label_14, 1, 3, 1, 1);

        horizontalSpacer_6 = new QSpacerItem(6, 20, QSizePolicy::Fixed, QSizePolicy::Minimum);

        gridLayout_2->addItem(horizontalSpacer_6, 0, 2, 1, 1);

        label_11 = new QLabel(cluster);
        label_11->setObjectName(QString::fromUtf8("label_11"));

        gridLayout_2->addWidget(label_11, 0, 0, 1, 1);

        label_19 = new QLabel(cluster);
        label_19->setObjectName(QString::fromUtf8("label_19"));

        gridLayout_2->addWidget(label_19, 2, 0, 1, 1);

        label_20 = new QLabel(cluster);
        label_20->setObjectName(QString::fromUtf8("label_20"));

        gridLayout_2->addWidget(label_20, 2, 3, 1, 1);

        n_cell = new QSpinBox(cluster);
        n_cell->setObjectName(QString::fromUtf8("n_cell"));
        n_cell->setFont(font);
        n_cell->setAlignment(Qt::AlignCenter);
        n_cell->setButtonSymbols(QAbstractSpinBox::NoButtons);
        n_cell->setMaximum(99999);

        gridLayout_2->addWidget(n_cell, 2, 1, 1, 1);

        t_cell = new QSpinBox(cluster);
        t_cell->setObjectName(QString::fromUtf8("t_cell"));
        t_cell->setFont(font);
        t_cell->setAlignment(Qt::AlignCenter);
        t_cell->setButtonSymbols(QAbstractSpinBox::NoButtons);
        t_cell->setMaximum(99999);

        gridLayout_2->addWidget(t_cell, 2, 4, 1, 1);

        min_u_cluster = new QDoubleSpinBox(cluster);
        min_u_cluster->setObjectName(QString::fromUtf8("min_u_cluster"));
        min_u_cluster->setFont(font);
        min_u_cluster->setAlignment(Qt::AlignCenter);
        min_u_cluster->setButtonSymbols(QAbstractSpinBox::NoButtons);

        gridLayout_2->addWidget(min_u_cluster, 1, 1, 1, 1);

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

        gridLayout_2->addWidget(max_u_cluster, 0, 1, 1, 1);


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
        verticalLayout_9 = new QVBoxLayout(cluster_4);
        verticalLayout_9->setObjectName(QString::fromUtf8("verticalLayout_9"));
        gridLayout_7 = new QGridLayout();
        gridLayout_7->setObjectName(QString::fromUtf8("gridLayout_7"));
        label_21 = new QLabel(cluster_4);
        label_21->setObjectName(QString::fromUtf8("label_21"));

        gridLayout_7->addWidget(label_21, 0, 3, 1, 1);

        label_28 = new QLabel(cluster_4);
        label_28->setObjectName(QString::fromUtf8("label_28"));

        gridLayout_7->addWidget(label_28, 0, 0, 1, 1);

        min_balance_i = new QDoubleSpinBox(cluster_4);
        min_balance_i->setObjectName(QString::fromUtf8("min_balance_i"));
        min_balance_i->setFont(font);
        min_balance_i->setAlignment(Qt::AlignCenter);
        min_balance_i->setButtonSymbols(QAbstractSpinBox::NoButtons);

        gridLayout_7->addWidget(min_balance_i, 0, 4, 1, 1);

        horizontalSpacer_10 = new QSpacerItem(6, 20, QSizePolicy::Fixed, QSizePolicy::Minimum);

        gridLayout_7->addItem(horizontalSpacer_10, 0, 2, 1, 1);

        set_balance_i = new QSpinBox(cluster_4);
        set_balance_i->setObjectName(QString::fromUtf8("set_balance_i"));
        set_balance_i->setFont(font);
        set_balance_i->setAlignment(Qt::AlignCenter);
        set_balance_i->setButtonSymbols(QAbstractSpinBox::NoButtons);
        set_balance_i->setMinimum(1);

        gridLayout_7->addWidget(set_balance_i, 0, 1, 1, 1);

        label_29 = new QLabel(cluster_4);
        label_29->setObjectName(QString::fromUtf8("label_29"));

        gridLayout_7->addWidget(label_29, 1, 3, 1, 1);

        max_balance_i = new QDoubleSpinBox(cluster_4);
        max_balance_i->setObjectName(QString::fromUtf8("max_balance_i"));
        max_balance_i->setFont(font);
        max_balance_i->setAlignment(Qt::AlignCenter);
        max_balance_i->setButtonSymbols(QAbstractSpinBox::NoButtons);

        gridLayout_7->addWidget(max_balance_i, 1, 4, 1, 1);

        label_30 = new QLabel(cluster_4);
        label_30->setObjectName(QString::fromUtf8("label_30"));

        gridLayout_7->addWidget(label_30, 1, 0, 1, 1);

        cnt_balance = new QSpinBox(cluster_4);
        cnt_balance->setObjectName(QString::fromUtf8("cnt_balance"));
        cnt_balance->setFont(font);
        cnt_balance->setAlignment(Qt::AlignCenter);
        cnt_balance->setButtonSymbols(QAbstractSpinBox::NoButtons);
        cnt_balance->setMinimum(1);

        gridLayout_7->addWidget(cnt_balance, 1, 1, 1, 1);


        verticalLayout_9->addLayout(gridLayout_7);


        verticalLayout_4->addWidget(cluster_4);

        scrollSettings->setWidget(scrollAreaWidgetContents);

        horizontalLayout_2->addWidget(scrollSettings);

        horizontalLayout_2->setStretch(0, 2);
        horizontalLayout_2->setStretch(1, 8);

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

        QWidget::setTabOrder(listCategories, scrollSettings);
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
        label_3->setText(QCoreApplication::translate("frmSettings", "BMU\345\236\213\345\217\267", nullptr));
        cbCPU->setItemText(0, QCoreApplication::translate("frmSettings", "STM32F103RC", nullptr));
        cbCPU->setItemText(1, QCoreApplication::translate("frmSettings", "GD32F103C8", nullptr));

        label_4->setText(QCoreApplication::translate("frmSettings", "\347\241\254\344\275\223\347\211\210\346\234\254", nullptr));
        bmuHwVer->setItemText(0, QCoreApplication::translate("frmSettings", "BMU3.0", nullptr));
        bmuHwVer->setItemText(1, QCoreApplication::translate("frmSettings", "BMU4.0", nullptr));

        label_6->setText(QCoreApplication::translate("frmSettings", "\345\233\272\344\273\266\350\267\257\345\276\204", nullptr));
        pB_FindBinDir->setText(QCoreApplication::translate("frmSettings", "\346\265\217\350\247\210", nullptr));
        grpPanels->setTitle(QCoreApplication::translate("frmSettings", "\345\212\237\350\203\275", nullptr));
        chkAuto->setText(QCoreApplication::translate("frmSettings", "\350\207\252\345\212\250\346\265\213\350\257\225", nullptr));
        chkFlash->setText(QCoreApplication::translate("frmSettings", "\350\207\252\345\212\250\347\203\247\345\275\225", nullptr));
        chkSaveCpuId->setText(QCoreApplication::translate("frmSettings", "\344\277\235\345\255\230CPU\345\272\217\345\210\227\345\217\267", nullptr));
        chkSnTip->setText(QCoreApplication::translate("frmSettings", "\345\272\217\345\210\227\345\217\267\346\217\220\347\244\272", nullptr));
        cluster_2->setTitle(QCoreApplication::translate("frmSettings", "\346\265\213\350\257\225\345\217\202\346\225\260", nullptr));
        label_24->setText(QCoreApplication::translate("frmSettings", "\347\203\247\345\275\225\345\273\266\350\277\237(s)", nullptr));
        label_22->setText(QCoreApplication::translate("frmSettings", "\346\223\215\344\275\234\347\255\211\345\276\205(s)", nullptr));
        label_25->setText(QCoreApplication::translate("frmSettings", "\345\235\207\350\241\241\350\266\205\346\227\266(s)", nullptr));
        label_26->setText(QCoreApplication::translate("frmSettings", "\345\206\205\351\230\273(m\316\251)", nullptr));
        cluster->setTitle(QCoreApplication::translate("frmSettings", "PACK\345\217\202\346\225\260", nullptr));
        label_10->setText(QCoreApplication::translate("frmSettings", "\347\224\265\345\216\213\344\270\213\351\231\220(V)", nullptr));
        label_14->setText(QCoreApplication::translate("frmSettings", "\350\257\257\345\267\256\351\231\220\345\200\274(V)", nullptr));
        label_11->setText(QCoreApplication::translate("frmSettings", "\347\224\265\345\216\213\344\270\212\351\231\220(V)", nullptr));
        label_19->setText(QCoreApplication::translate("frmSettings", "\345\215\225\344\275\223\346\225\260\351\207\217", nullptr));
        label_20->setText(QCoreApplication::translate("frmSettings", "\346\270\251\345\272\246\346\225\260\351\207\217", nullptr));
        grpGRBL_3->setTitle(QCoreApplication::translate("frmSettings", "\345\215\225\344\275\223\345\217\202\346\225\260", nullptr));
        label_12->setText(QCoreApplication::translate("frmSettings", "\347\224\265\345\216\213\344\270\212\351\231\220(V)", nullptr));
        label_13->setText(QCoreApplication::translate("frmSettings", "\347\224\265\345\216\213\344\270\213\351\231\220(V)", nullptr));
        label_16->setText(QCoreApplication::translate("frmSettings", "\346\270\251\345\272\246\344\270\212\351\231\220(\342\204\203)", nullptr));
        label_17->setText(QCoreApplication::translate("frmSettings", "\346\270\251\345\272\246\344\270\213\351\231\220(\342\204\203)", nullptr));
        label_18->setText(QCoreApplication::translate("frmSettings", "\350\257\257\345\267\256\351\231\220\345\200\274(\342\204\203)", nullptr));
        label_15->setText(QCoreApplication::translate("frmSettings", "\350\257\257\345\267\256\351\231\220\345\200\274(V)", nullptr));
        cluster_4->setTitle(QCoreApplication::translate("frmSettings", "\345\235\207\350\241\241\345\217\202\346\225\260", nullptr));
        label_21->setText(QCoreApplication::translate("frmSettings", "\345\235\207\350\241\241\347\224\265\346\265\201\344\270\213\351\231\220(A)", nullptr));
        label_28->setText(QCoreApplication::translate("frmSettings", "\345\235\207\350\241\241\347\224\265\346\265\201\350\256\276\345\256\232(A)", nullptr));
        label_29->setText(QCoreApplication::translate("frmSettings", "\345\235\207\350\241\241\347\224\265\346\265\201\344\270\212\351\231\220(A)", nullptr));
        label_30->setText(QCoreApplication::translate("frmSettings", "\345\235\207\350\241\241\345\260\235\350\257\225\346\254\241\346\225\260", nullptr));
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
