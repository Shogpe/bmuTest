/********************************************************************************
** Form generated from reading UI file 'bmuTest.ui'
**
** Created by: Qt User Interface Compiler version 5.15.10
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_BMUTEST_H
#define UI_BMUTEST_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QTreeView>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_bmuTest
{
public:
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QLineEdit *serial_no;
    QCheckBox *cbAutoStart;
    QPushButton *pb_debug;
    QSpacerItem *horizontalSpacer;
    QPushButton *btnFlashOnly;
    QPushButton *btnReadCPUID;
    QPushButton *btnSetting;
    QHBoxLayout *horizontalLayout_2;
    QVBoxLayout *verticalLayout_2;
    QPushButton *btnStart;
    QHBoxLayout *horizontalLayout_6;
    QLabel *label_2;
    QLabel *labelVersion;
    QHBoxLayout *horizontalLayout_5;
    QLabel *Result;
    QSpacerItem *horizontalSpacer_2;
    QTreeView *treeView;
    QCheckBox *chk_CtrlPower;
    QGroupBox *gp_CtrlPower;
    QVBoxLayout *verticalLayout_4;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_3;
    QComboBox *cb_com;
    QPushButton *pb_searchCom;
    QHBoxLayout *horizontalLayout_7;
    QLabel *label_5;
    QComboBox *cb_PldIdx;
    QLabel *lb_portStat;
    QHBoxLayout *horizontalLayout_4;
    QPushButton *pb_connectPLD;
    QPushButton *pb_disconnectPLD;
    QPushButton *pb_readPldTest;
    QPushButton *pb_startPld;
    QPushButton *pb_stopPld;
    QHBoxLayout *horizontalLayout_9;
    QDoubleSpinBox *sp_pldVolt;
    QDoubleSpinBox *sp_pldCurr;
    QVBoxLayout *verticalLayout_3;
    QTextEdit *logWindow;

    void setupUi(QWidget *bmuTest)
    {
        if (bmuTest->objectName().isEmpty())
            bmuTest->setObjectName(QString::fromUtf8("bmuTest"));
        bmuTest->resize(776, 733);
        verticalLayout = new QVBoxLayout(bmuTest);
        verticalLayout->setSpacing(5);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(5, 5, 5, 5);
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        label = new QLabel(bmuTest);
        label->setObjectName(QString::fromUtf8("label"));

        horizontalLayout->addWidget(label);

        serial_no = new QLineEdit(bmuTest);
        serial_no->setObjectName(QString::fromUtf8("serial_no"));

        horizontalLayout->addWidget(serial_no);

        cbAutoStart = new QCheckBox(bmuTest);
        cbAutoStart->setObjectName(QString::fromUtf8("cbAutoStart"));

        horizontalLayout->addWidget(cbAutoStart);

        pb_debug = new QPushButton(bmuTest);
        pb_debug->setObjectName(QString::fromUtf8("pb_debug"));

        horizontalLayout->addWidget(pb_debug);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        btnFlashOnly = new QPushButton(bmuTest);
        btnFlashOnly->setObjectName(QString::fromUtf8("btnFlashOnly"));

        horizontalLayout->addWidget(btnFlashOnly);

        btnReadCPUID = new QPushButton(bmuTest);
        btnReadCPUID->setObjectName(QString::fromUtf8("btnReadCPUID"));
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(btnReadCPUID->sizePolicy().hasHeightForWidth());
        btnReadCPUID->setSizePolicy(sizePolicy);
        btnReadCPUID->setFocusPolicy(Qt::NoFocus);

        horizontalLayout->addWidget(btnReadCPUID);

        btnSetting = new QPushButton(bmuTest);
        btnSetting->setObjectName(QString::fromUtf8("btnSetting"));
        sizePolicy.setHeightForWidth(btnSetting->sizePolicy().hasHeightForWidth());
        btnSetting->setSizePolicy(sizePolicy);
        btnSetting->setFocusPolicy(Qt::NoFocus);

        horizontalLayout->addWidget(btnSetting);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        btnStart = new QPushButton(bmuTest);
        btnStart->setObjectName(QString::fromUtf8("btnStart"));
        QFont font;
        font.setPointSize(24);
        btnStart->setFont(font);

        verticalLayout_2->addWidget(btnStart);

        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        horizontalLayout_6->setContentsMargins(-1, 0, -1, -1);
        label_2 = new QLabel(bmuTest);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        horizontalLayout_6->addWidget(label_2);

        labelVersion = new QLabel(bmuTest);
        labelVersion->setObjectName(QString::fromUtf8("labelVersion"));

        horizontalLayout_6->addWidget(labelVersion);

        horizontalLayout_6->setStretch(0, 2);
        horizontalLayout_6->setStretch(1, 8);

        verticalLayout_2->addLayout(horizontalLayout_6);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        horizontalLayout_5->setContentsMargins(-1, 0, -1, -1);
        Result = new QLabel(bmuTest);
        Result->setObjectName(QString::fromUtf8("Result"));
        QFont font1;
        font1.setPointSize(36);
        Result->setFont(font1);

        horizontalLayout_5->addWidget(Result);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_2);


        verticalLayout_2->addLayout(horizontalLayout_5);

        treeView = new QTreeView(bmuTest);
        treeView->setObjectName(QString::fromUtf8("treeView"));

        verticalLayout_2->addWidget(treeView);

        chk_CtrlPower = new QCheckBox(bmuTest);
        chk_CtrlPower->setObjectName(QString::fromUtf8("chk_CtrlPower"));

        verticalLayout_2->addWidget(chk_CtrlPower);

        gp_CtrlPower = new QGroupBox(bmuTest);
        gp_CtrlPower->setObjectName(QString::fromUtf8("gp_CtrlPower"));
        verticalLayout_4 = new QVBoxLayout(gp_CtrlPower);
        verticalLayout_4->setObjectName(QString::fromUtf8("verticalLayout_4"));
        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        label_3 = new QLabel(gp_CtrlPower);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        horizontalLayout_3->addWidget(label_3);

        cb_com = new QComboBox(gp_CtrlPower);
        cb_com->setObjectName(QString::fromUtf8("cb_com"));

        horizontalLayout_3->addWidget(cb_com);

        pb_searchCom = new QPushButton(gp_CtrlPower);
        pb_searchCom->setObjectName(QString::fromUtf8("pb_searchCom"));

        horizontalLayout_3->addWidget(pb_searchCom);


        verticalLayout_4->addLayout(horizontalLayout_3);

        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setObjectName(QString::fromUtf8("horizontalLayout_7"));
        label_5 = new QLabel(gp_CtrlPower);
        label_5->setObjectName(QString::fromUtf8("label_5"));

        horizontalLayout_7->addWidget(label_5);

        cb_PldIdx = new QComboBox(gp_CtrlPower);
        cb_PldIdx->addItem(QString());
        cb_PldIdx->setObjectName(QString::fromUtf8("cb_PldIdx"));

        horizontalLayout_7->addWidget(cb_PldIdx);

        lb_portStat = new QLabel(gp_CtrlPower);
        lb_portStat->setObjectName(QString::fromUtf8("lb_portStat"));

        horizontalLayout_7->addWidget(lb_portStat);


        verticalLayout_4->addLayout(horizontalLayout_7);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        pb_connectPLD = new QPushButton(gp_CtrlPower);
        pb_connectPLD->setObjectName(QString::fromUtf8("pb_connectPLD"));
        pb_connectPLD->setMaximumSize(QSize(40, 16777215));

        horizontalLayout_4->addWidget(pb_connectPLD);

        pb_disconnectPLD = new QPushButton(gp_CtrlPower);
        pb_disconnectPLD->setObjectName(QString::fromUtf8("pb_disconnectPLD"));
        pb_disconnectPLD->setMaximumSize(QSize(40, 16777215));

        horizontalLayout_4->addWidget(pb_disconnectPLD);

        pb_readPldTest = new QPushButton(gp_CtrlPower);
        pb_readPldTest->setObjectName(QString::fromUtf8("pb_readPldTest"));
        pb_readPldTest->setMaximumSize(QSize(40, 16777215));

        horizontalLayout_4->addWidget(pb_readPldTest);

        pb_startPld = new QPushButton(gp_CtrlPower);
        pb_startPld->setObjectName(QString::fromUtf8("pb_startPld"));
        pb_startPld->setMaximumSize(QSize(40, 16777215));

        horizontalLayout_4->addWidget(pb_startPld);

        pb_stopPld = new QPushButton(gp_CtrlPower);
        pb_stopPld->setObjectName(QString::fromUtf8("pb_stopPld"));
        pb_stopPld->setMaximumSize(QSize(40, 16777215));

        horizontalLayout_4->addWidget(pb_stopPld);


        verticalLayout_4->addLayout(horizontalLayout_4);

        horizontalLayout_9 = new QHBoxLayout();
        horizontalLayout_9->setObjectName(QString::fromUtf8("horizontalLayout_9"));
        sp_pldVolt = new QDoubleSpinBox(gp_CtrlPower);
        sp_pldVolt->setObjectName(QString::fromUtf8("sp_pldVolt"));
        sp_pldVolt->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_pldVolt->setDecimals(3);
        sp_pldVolt->setMaximum(60.000000000000000);
        sp_pldVolt->setSingleStep(0.100000000000000);
        sp_pldVolt->setValue(24.000000000000000);

        horizontalLayout_9->addWidget(sp_pldVolt);

        sp_pldCurr = new QDoubleSpinBox(gp_CtrlPower);
        sp_pldCurr->setObjectName(QString::fromUtf8("sp_pldCurr"));
        sp_pldCurr->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_pldCurr->setDecimals(3);
        sp_pldCurr->setMaximum(10.000000000000000);
        sp_pldCurr->setSingleStep(0.100000000000000);
        sp_pldCurr->setValue(3.000000000000000);

        horizontalLayout_9->addWidget(sp_pldCurr);


        verticalLayout_4->addLayout(horizontalLayout_9);


        verticalLayout_2->addWidget(gp_CtrlPower);


        horizontalLayout_2->addLayout(verticalLayout_2);

        verticalLayout_3 = new QVBoxLayout();
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        logWindow = new QTextEdit(bmuTest);
        logWindow->setObjectName(QString::fromUtf8("logWindow"));
        logWindow->setMaximumSize(QSize(16777210, 16777215));

        verticalLayout_3->addWidget(logWindow);


        horizontalLayout_2->addLayout(verticalLayout_3);

        horizontalLayout_2->setStretch(0, 3);
        horizontalLayout_2->setStretch(1, 7);

        verticalLayout->addLayout(horizontalLayout_2);


        retranslateUi(bmuTest);

        QMetaObject::connectSlotsByName(bmuTest);
    } // setupUi

    void retranslateUi(QWidget *bmuTest)
    {
        bmuTest->setWindowTitle(QCoreApplication::translate("bmuTest", "Form", nullptr));
        label->setText(QCoreApplication::translate("bmuTest", "\346\235\241\347\240\201", nullptr));
        serial_no->setText(QString());
        cbAutoStart->setText(QCoreApplication::translate("bmuTest", "\350\207\252\345\212\250\345\274\200\345\247\213\346\265\213\350\257\225", nullptr));
        pb_debug->setText(QCoreApplication::translate("bmuTest", "\350\260\203\350\257\225", nullptr));
        btnFlashOnly->setText(QCoreApplication::translate("bmuTest", "\347\203\247\345\275\225", nullptr));
        btnReadCPUID->setText(QCoreApplication::translate("bmuTest", "\350\257\273\345\217\226CPUID", nullptr));
        btnSetting->setText(QCoreApplication::translate("bmuTest", "\350\256\276\347\275\256", nullptr));
        btnStart->setText(QCoreApplication::translate("bmuTest", "\345\274\200\345\247\213\346\265\213\350\257\225", nullptr));
        label_2->setText(QCoreApplication::translate("bmuTest", "\347\211\210\346\234\254\345\217\267: ", nullptr));
        labelVersion->setText(QString());
        Result->setText(QString());
        chk_CtrlPower->setText(QCoreApplication::translate("bmuTest", "\345\220\257\347\224\250\347\250\213\346\216\247\347\224\265\345\216\213\346\272\220(\346\265\213\350\257\225\350\277\207\347\250\213\344\270\255\344\270\215\345\217\257\344\273\245\346\223\215\344\275\234)", nullptr));
        gp_CtrlPower->setTitle(QCoreApplication::translate("bmuTest", "\347\250\213\346\216\247\347\224\265\345\216\213\346\272\220\351\205\215\347\275\256(\344\273\205\346\201\222\345\216\213\346\250\241\345\274\217\357\274\211", nullptr));
        label_3->setText(QCoreApplication::translate("bmuTest", "\347\250\213\346\216\247\346\272\220COM\357\274\232", nullptr));
        pb_searchCom->setText(QCoreApplication::translate("bmuTest", "\346\220\234\345\257\273com", nullptr));
        label_5->setText(QCoreApplication::translate("bmuTest", "\350\256\276\345\244\207\347\261\273\345\236\213\357\274\232", nullptr));
        cb_PldIdx->setItemText(0, QCoreApplication::translate("bmuTest", "IT6922A", nullptr));

        lb_portStat->setText(QCoreApplication::translate("bmuTest", "\346\234\252\350\277\236\346\216\245", nullptr));
        pb_connectPLD->setText(QCoreApplication::translate("bmuTest", "\350\277\236\346\216\245", nullptr));
        pb_disconnectPLD->setText(QCoreApplication::translate("bmuTest", "\346\226\255\345\274\200", nullptr));
        pb_readPldTest->setText(QCoreApplication::translate("bmuTest", "\350\257\273\345\217\226", nullptr));
        pb_startPld->setText(QCoreApplication::translate("bmuTest", "\345\220\257\345\212\250", nullptr));
        pb_stopPld->setText(QCoreApplication::translate("bmuTest", "\345\205\263\351\227\255", nullptr));
        sp_pldVolt->setPrefix(QCoreApplication::translate("bmuTest", "\347\224\265\345\216\213:", nullptr));
        sp_pldVolt->setSuffix(QCoreApplication::translate("bmuTest", "V", nullptr));
        sp_pldCurr->setPrefix(QCoreApplication::translate("bmuTest", "\347\224\265\346\265\201:", nullptr));
        sp_pldCurr->setSuffix(QCoreApplication::translate("bmuTest", "A", nullptr));
    } // retranslateUi

};

namespace Ui {
    class bmuTest: public Ui_bmuTest {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_BMUTEST_H
