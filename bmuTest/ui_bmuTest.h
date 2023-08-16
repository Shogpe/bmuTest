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
    QCheckBox *cbFlash;
    QSpacerItem *horizontalSpacer;
    QLineEdit *le_ResFix;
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
    QVBoxLayout *verticalLayout_3;
    QTextEdit *logWindow;

    void setupUi(QWidget *bmuTest)
    {
        if (bmuTest->objectName().isEmpty())
            bmuTest->setObjectName(QString::fromUtf8("bmuTest"));
        bmuTest->resize(776, 669);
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

        cbFlash = new QCheckBox(bmuTest);
        cbFlash->setObjectName(QString::fromUtf8("cbFlash"));

        horizontalLayout->addWidget(cbFlash);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        le_ResFix = new QLineEdit(bmuTest);
        le_ResFix->setObjectName(QString::fromUtf8("le_ResFix"));

        horizontalLayout->addWidget(le_ResFix);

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
        cbFlash->setText(QCoreApplication::translate("bmuTest", "\347\203\247\345\275\225", nullptr));
        le_ResFix->setText(QCoreApplication::translate("bmuTest", "40", nullptr));
        btnReadCPUID->setText(QCoreApplication::translate("bmuTest", "\350\257\273\345\217\226CPUID", nullptr));
        btnSetting->setText(QCoreApplication::translate("bmuTest", "\350\256\276\347\275\256", nullptr));
        btnStart->setText(QCoreApplication::translate("bmuTest", "\345\274\200\345\247\213\346\265\213\350\257\225", nullptr));
        label_2->setText(QCoreApplication::translate("bmuTest", "\347\211\210\346\234\254\345\217\267: ", nullptr));
        labelVersion->setText(QString());
        Result->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class bmuTest: public Ui_bmuTest {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_BMUTEST_H
