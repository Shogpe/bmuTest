/********************************************************************************
** Form generated from reading UI file 'logindialog.ui'
**
** Created by: Qt User Interface Compiler version 5.15.10
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LOGINDIALOG_H
#define UI_LOGINDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_logindialog
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *label;
    QVBoxLayout *verticalLayout_2;
    QLabel *label_2;
    QLineEdit *lineEdit_uname;
    QHBoxLayout *horizontalLayout_3;
    QSpacerItem *horizontalSpacer;
    QPushButton *pushButton_login;
    QPushButton *pushButton_exit;
    QSpacerItem *horizontalSpacer_2;

    void setupUi(QDialog *logindialog)
    {
        if (logindialog->objectName().isEmpty())
            logindialog->setObjectName(QString::fromUtf8("logindialog"));
        logindialog->resize(400, 216);
        logindialog->setMaximumSize(QSize(400, 300));
        logindialog->setSizeGripEnabled(false);
        verticalLayout = new QVBoxLayout(logindialog);
        verticalLayout->setSpacing(20);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(-1, -1, -1, 20);
        label = new QLabel(logindialog);
        label->setObjectName(QString::fromUtf8("label"));
        label->setMinimumSize(QSize(381, 31));
        QFont font;
        font.setPointSize(12);
        font.setBold(true);
        label->setFont(font);
        label->setAlignment(Qt::AlignCenter);

        verticalLayout->addWidget(label);

        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setSpacing(20);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(20, -1, 20, 20);
        label_2 = new QLabel(logindialog);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        QFont font1;
        font1.setPointSize(10);
        label_2->setFont(font1);

        verticalLayout_2->addWidget(label_2, 0, Qt::AlignHCenter);

        lineEdit_uname = new QLineEdit(logindialog);
        lineEdit_uname->setObjectName(QString::fromUtf8("lineEdit_uname"));
        lineEdit_uname->setFont(font1);

        verticalLayout_2->addWidget(lineEdit_uname);

        verticalLayout_2->setStretch(0, 7);
        verticalLayout_2->setStretch(1, 2);

        verticalLayout->addLayout(verticalLayout_2);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Preferred, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer);

        pushButton_login = new QPushButton(logindialog);
        pushButton_login->setObjectName(QString::fromUtf8("pushButton_login"));
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(pushButton_login->sizePolicy().hasHeightForWidth());
        pushButton_login->setSizePolicy(sizePolicy);

        horizontalLayout_3->addWidget(pushButton_login);

        pushButton_exit = new QPushButton(logindialog);
        pushButton_exit->setObjectName(QString::fromUtf8("pushButton_exit"));
        sizePolicy.setHeightForWidth(pushButton_exit->sizePolicy().hasHeightForWidth());
        pushButton_exit->setSizePolicy(sizePolicy);

        horizontalLayout_3->addWidget(pushButton_exit);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Preferred, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_2);


        verticalLayout->addLayout(horizontalLayout_3);

        verticalLayout->setStretch(0, 4);
        verticalLayout->setStretch(1, 2);
        verticalLayout->setStretch(2, 2);

        retranslateUi(logindialog);

        QMetaObject::connectSlotsByName(logindialog);
    } // setupUi

    void retranslateUi(QDialog *logindialog)
    {
        logindialog->setWindowTitle(QCoreApplication::translate("logindialog", "\347\263\273\347\273\237\347\231\273\345\275\225", nullptr));
        label->setText(QCoreApplication::translate("logindialog", "\347\263\273\347\273\237\347\231\273\345\275\225", nullptr));
        label_2->setText(QCoreApplication::translate("logindialog", "\350\257\267\350\276\223\345\205\245\346\265\213\350\257\225\345\247\223\345\220\215", nullptr));
        lineEdit_uname->setText(QString());
        pushButton_login->setText(QCoreApplication::translate("logindialog", "\347\231\273\345\275\225", nullptr));
        pushButton_exit->setText(QCoreApplication::translate("logindialog", "\351\200\200\345\207\272", nullptr));
    } // retranslateUi

};

namespace Ui {
    class logindialog: public Ui_logindialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LOGINDIALOG_H
