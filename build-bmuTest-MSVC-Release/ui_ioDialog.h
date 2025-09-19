/********************************************************************************
** Form generated from reading UI file 'ioDialog.ui'
**
** Created by: Qt User Interface Compiler version 5.15.10
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_IODIALOG_H
#define UI_IODIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_ioDialog
{
public:
    QVBoxLayout *verticalLayout_3;
    QHBoxLayout *horizontalLayout_4;
    QLabel *info;

    void setupUi(QDialog *ioDialog)
    {
        if (ioDialog->objectName().isEmpty())
            ioDialog->setObjectName(QString::fromUtf8("ioDialog"));
        ioDialog->resize(444, 180);
        ioDialog->setMinimumSize(QSize(444, 180));
        verticalLayout_3 = new QVBoxLayout(ioDialog);
        verticalLayout_3->setSpacing(6);
        verticalLayout_3->setContentsMargins(11, 11, 11, 11);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setSpacing(6);
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        info = new QLabel(ioDialog);
        info->setObjectName(QString::fromUtf8("info"));

        horizontalLayout_4->addWidget(info);


        verticalLayout_3->addLayout(horizontalLayout_4);


        retranslateUi(ioDialog);

        QMetaObject::connectSlotsByName(ioDialog);
    } // setupUi

    void retranslateUi(QDialog *ioDialog)
    {
        ioDialog->setWindowTitle(QString());
        info->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class ioDialog: public Ui_ioDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_IODIALOG_H
