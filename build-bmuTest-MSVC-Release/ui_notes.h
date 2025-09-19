/********************************************************************************
** Form generated from reading UI file 'notes.ui'
**
** Created by: Qt User Interface Compiler version 5.15.10
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_NOTES_H
#define UI_NOTES_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_notes
{
public:
    QVBoxLayout *verticalLayout;
    QTextBrowser *textBrowser;

    void setupUi(QDialog *notes)
    {
        if (notes->objectName().isEmpty())
            notes->setObjectName(QString::fromUtf8("notes"));
        notes->resize(605, 415);
        verticalLayout = new QVBoxLayout(notes);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        textBrowser = new QTextBrowser(notes);
        textBrowser->setObjectName(QString::fromUtf8("textBrowser"));
        textBrowser->setSource(QUrl(QString::fromUtf8("qrc:/release_notes.markdown")));

        verticalLayout->addWidget(textBrowser);


        retranslateUi(notes);

        QMetaObject::connectSlotsByName(notes);
    } // setupUi

    void retranslateUi(QDialog *notes)
    {
        notes->setWindowTitle(QCoreApplication::translate("notes", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class notes: public Ui_notes {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_NOTES_H
