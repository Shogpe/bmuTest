/********************************************************************************
** Form generated from reading UI file 'frmmain.ui'
**
** Created by: Qt User Interface Compiler version 5.15.10
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMMAIN_H
#define UI_FRMMAIN_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_QUICreator
{
public:
    QAction *action;
    QAction *action_O;
    QAction *action_S;
    QAction *action_C;
    QAction *action_X;
    QAction *action_C_2;
    QAction *action_V;
    QAction *actionGouj;
    QAction *action_T;
    QAction *action_A;
    QAction *actUpgrade;
    QWidget *centralwidget;

    void setupUi(QMainWindow *QUICreator)
    {
        if (QUICreator->objectName().isEmpty())
            QUICreator->setObjectName(QString::fromUtf8("QUICreator"));
        QUICreator->resize(826, 548);
        QUICreator->setMinimumSize(QSize(400, 100));
        action = new QAction(QUICreator);
        action->setObjectName(QString::fromUtf8("action"));
        action_O = new QAction(QUICreator);
        action_O->setObjectName(QString::fromUtf8("action_O"));
        action_S = new QAction(QUICreator);
        action_S->setObjectName(QString::fromUtf8("action_S"));
        action_C = new QAction(QUICreator);
        action_C->setObjectName(QString::fromUtf8("action_C"));
        action_X = new QAction(QUICreator);
        action_X->setObjectName(QString::fromUtf8("action_X"));
        action_C_2 = new QAction(QUICreator);
        action_C_2->setObjectName(QString::fromUtf8("action_C_2"));
        action_V = new QAction(QUICreator);
        action_V->setObjectName(QString::fromUtf8("action_V"));
        actionGouj = new QAction(QUICreator);
        actionGouj->setObjectName(QString::fromUtf8("actionGouj"));
        action_T = new QAction(QUICreator);
        action_T->setObjectName(QString::fromUtf8("action_T"));
        action_A = new QAction(QUICreator);
        action_A->setObjectName(QString::fromUtf8("action_A"));
        actUpgrade = new QAction(QUICreator);
        actUpgrade->setObjectName(QString::fromUtf8("actUpgrade"));
        centralwidget = new QWidget(QUICreator);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        centralwidget->setAutoFillBackground(false);
        QUICreator->setCentralWidget(centralwidget);

        retranslateUi(QUICreator);

        QMetaObject::connectSlotsByName(QUICreator);
    } // setupUi

    void retranslateUi(QMainWindow *QUICreator)
    {
        QUICreator->setWindowTitle(QCoreApplication::translate("QUICreator", "MainWindow", nullptr));
        action->setText(QCoreApplication::translate("QUICreator", "\346\226\260\345\273\272\346\226\207\344\273\266(&N)", nullptr));
        action_O->setText(QCoreApplication::translate("QUICreator", "\346\211\223\345\274\200\346\226\207\344\273\266(&O)", nullptr));
        action_S->setText(QCoreApplication::translate("QUICreator", "\344\277\235\345\255\230\346\226\207\344\273\266(&S) ", nullptr));
        action_C->setText(QCoreApplication::translate("QUICreator", "\345\205\263\351\227\255\351\200\200\345\207\272(&C)", nullptr));
        action_X->setText(QCoreApplication::translate("QUICreator", "\345\211\252\345\210\207(&X) ", nullptr));
        action_C_2->setText(QCoreApplication::translate("QUICreator", "\345\244\215\345\210\266(&C)", nullptr));
        action_V->setText(QCoreApplication::translate("QUICreator", "\347\262\230\350\264\264(&V)", nullptr));
        actionGouj->setText(QCoreApplication::translate("QUICreator", "\346\236\204\345\273\272\351\241\271\347\233\256(&B)", nullptr));
        action_T->setText(QCoreApplication::translate("QUICreator", "\345\270\256\345\212\251\346\226\207\346\241\243(&T)", nullptr));
        action_A->setText(QCoreApplication::translate("QUICreator", "\345\205\263\344\272\216(&A)", nullptr));
        actUpgrade->setText(QCoreApplication::translate("QUICreator", "\347\250\213\345\272\217\345\215\207\347\272\247(&U)", nullptr));
#if QT_CONFIG(tooltip)
        actUpgrade->setToolTip(QCoreApplication::translate("QUICreator", "\347\250\213\345\272\217\345\215\207\347\272\247(U)", nullptr));
#endif // QT_CONFIG(tooltip)
    } // retranslateUi

};

namespace Ui {
    class QUICreator: public Ui_QUICreator {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMMAIN_H
