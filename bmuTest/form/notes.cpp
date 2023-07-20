#include "notes.h"
#include "ui_notes.h"
notes::notes(QDialog *parent) : QDialog(parent), ui(new Ui::notes), textBrowser(new QTextDocument) {
    ui->setupUi(this);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
    setWindowTitle(tr("软体说明"));
//    textBrowser->loadResource(QTextDocument::HtmlResource,(QUrl("qrc:/release_notes.markdown")));
//    ui->verticalLayout->addWidget(textBrowser);
//    ui->textBrowser->setHtml(textBrowser->toHtml());
}

notes::~notes() {
    textBrowser->deleteLater();
    delete ui;
}
