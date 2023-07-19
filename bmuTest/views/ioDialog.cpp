#include "ioDialog.h"
#include "iconhelper.h"
#include "myhelper.h"
#include "ui_ioDialog.h"
ioDialog::ioDialog(QWidget *parent) : QDialog(parent), ui(new Ui::ioDialog) {
    ui->setupUi(this);
    this->setWindowTitle("IO测试");
    //设置窗体标题栏隐藏
    //    this->setWindowFlags(Qt::FramelessWindowHint | Qt::WindowSystemMenuHint | Qt::WindowMinimizeButtonHint);
    this->setWindowFlags(Qt::WindowCloseButtonHint);
    this->setObjectName("ioDialog");

    this->initForm();

    //    myHelper::moveFormToCenter(this);
}

ioDialog::~ioDialog() { delete ui; }

void ioDialog::initForm() {
    ui->info->setText(QString("当前状态：%1 ==> 目标状态：%2").arg(this->current_value).arg(this->target_value));
}

void ioDialog::updateValue(int value,int countdown) {
    this->current_value = value;
    ui->info->setText(QString("当前状态：%1 ==> 目标状态：%2").arg(this->current_value).arg(this->target_value));
    this->setWindowTitle(QString("IO测试,还有%1秒").arg(countdown));
}
