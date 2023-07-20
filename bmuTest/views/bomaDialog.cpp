#include "bomaDialog.h"
#include "iconhelper.h"
#include "myhelper.h"
#include "ui_bomaDialog.h"
bomaDialog::bomaDialog(QWidget *parent) : QDialog(parent), ui(new Ui::bomaDialog) {
    ui->setupUi(this);
    this->setWindowTitle(tr("指拨测试"));
    //设置窗体标题栏隐藏
    //    this->setWindowFlags(Qt::FramelessWindowHint | Qt::WindowSystemMenuHint | Qt::WindowMinimizeButtonHint);
    this->setWindowFlags(Qt::WindowCloseButtonHint);
    this->setObjectName("bomaDialog");

    this->initForm();

    //    myHelper::moveFormToCenter(this);
}

bomaDialog::~bomaDialog() { delete ui; }

void bomaDialog::initForm() {
    ui->info->setText(tr("当前指拨：%1 ==> 目标指拨：%2").arg(this->current_value).arg(this->target_value));
}

void bomaDialog::updateValue(int value,int countdown) {
    this->current_value = value;
    ui->info->setText(tr("当前指拨：%1 ==> 目标指拨：%2").arg(this->current_value).arg(this->target_value));
    this->setWindowTitle(tr("指拨测试,还有%1秒").arg(countdown));
}
