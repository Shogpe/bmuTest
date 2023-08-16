/********************************************************************************
** Form generated from reading UI file 'bomaDialog.ui'
**
** Created by: Qt User Interface Compiler version 5.15.10
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_BOMADIALOG_H
#define UI_BOMADIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_bomaDialog
{
public:
    QVBoxLayout *verticalLayout_3;
    QHBoxLayout *horizontalLayout_4;
    QLabel *info;

    void setupUi(QDialog *bomaDialog)
    {
        if (bomaDialog->objectName().isEmpty())
            bomaDialog->setObjectName(QString::fromUtf8("bomaDialog"));
        bomaDialog->resize(444, 180);
        bomaDialog->setMinimumSize(QSize(444, 180));
        verticalLayout_3 = new QVBoxLayout(bomaDialog);
        verticalLayout_3->setSpacing(6);
        verticalLayout_3->setContentsMargins(11, 11, 11, 11);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setSpacing(6);
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        info = new QLabel(bomaDialog);
        info->setObjectName(QString::fromUtf8("info"));

        horizontalLayout_4->addWidget(info);


        verticalLayout_3->addLayout(horizontalLayout_4);


        retranslateUi(bomaDialog);

        QMetaObject::connectSlotsByName(bomaDialog);
    } // setupUi

    void retranslateUi(QDialog *bomaDialog)
    {
        bomaDialog->setWindowTitle(QCoreApplication::translate("bomaDialog", "\347\250\213\345\272\217\345\215\207\347\272\247", nullptr));
        info->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class bomaDialog: public Ui_bomaDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_BOMADIALOG_H
