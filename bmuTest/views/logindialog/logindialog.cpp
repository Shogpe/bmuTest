#include "logindialog.h"
#include "myhelper.h"
#include "ui_logindialog.h"

logindialog::logindialog(QWidget *parent) : QDialog(parent), ui(new Ui::logindialog) {
    ui->setupUi(this);
    setWindowFlags(Qt::WindowCloseButtonHint);
    //在构造函数里将密码框的显示设置为黑点，不可见
    QString user = QSettings("config.ini", QSettings::IniFormat).value("test/user").toString();
    ui->lineEdit_uname->setText(user);
}

logindialog::~logindialog() { delete ui; }

void logindialog::on_pushButton_login_clicked() {
    if (ui->lineEdit_uname->text() == "") {
        myHelper::ShowMessageBoxError(tr("用户名或密码不能为空!"));
        ui->lineEdit_uname->setFocus();
        return;
    }
    QSettings("config.ini", QSettings::IniFormat).setValue("test/user", ui->lineEdit_uname->text());
    accept();
}

void logindialog::on_pushButton_exit_clicked() { close(); }
