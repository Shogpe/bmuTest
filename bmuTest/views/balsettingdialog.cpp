#include "balsettingdialog.h"
#include "qcombobox.h"
#include "qmenu.h"
#include "qmessagebox.h"
#include "ui_balsettingdialog.h"
#include <QDir>
#include <QFile>
#include <QDebug>
#include <QTextStream>
#include <QByteArray>
#include <QList>

balSettingDialog::balSettingDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::balSettingDialog)
{
    ui->setupUi(this);
}

balSettingDialog::balSettingDialog(QString  dir) :
    QDialog(),
    ui(new Ui::balSettingDialog)
{
    ui->setupUi(this);

    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableWidget->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    ui->tableWidget->verticalHeader()->setDefaultSectionSize(30);
    ui->tableWidget->setContextMenuPolicy(Qt::CustomContextMenu);

    QFile csv(dir);
    csvDir = dir;

//    QString runPath = QCoreApplication::applicationDirPath();//获取项目的根路径
//    QString csvDir = runPath + "/Data/";
    if(!csv.open(QIODevice::ReadOnly)){
        qDebug()<<"未找到配置，初始化配置";
        ui->tableWidget->setColumnCount(8);
        ui->tableWidget->setRowCount(0);
    }

    qDebug()<<"导入配置";
    QTextStream cmdList(&csv);
    QList<QByteArray> row = csv.readAll().split('\n');
    QList<QByteArray> item;
    ui->tableWidget->setColumnCount(8);
    qDebug()<<"csv大小"<< row.length() << row.at(0).split(',').length();
    if(row.at(0).split(',').length()==8){
        ui->tableWidget->setRowCount(row.count());
    }else{
        ui->tableWidget->setRowCount(0);
    }

    if(row.count()!=0){
        for (int i = 0; i < row.count(); i++)
        {
            item = row.at(i).split(',');
            for(int j=0;j<item.count();j++){
                QComboBox* cb = new QComboBox;
                if(j%2==0){
                    for(int n = 1;n<=13;n++){
                        cb->addItem(tr("%1").arg(n));
                    }
                    if(QString(item.at(j)).toInt()<=13
                     &&QString(item.at(j)).toInt()>0){
                        cb->setCurrentText(item.at(j));
                    }else{
                        cb->setCurrentText("1");
                    }
                }else{
                    cb->addItem(tr("放电"));
                    cb->addItem(tr("充电"));
                    if(QString(item.at(j)).startsWith("dsg")){
                        cb->setCurrentText("放电");
                    }else if(QString(item.at(j)).startsWith("chg")){
                        cb->setCurrentText("充电");
                    }else{
                        cb->setCurrentText("放电");
                    }
                }
                ui->tableWidget->setCellWidget(i,j,cb);
                cb->setContextMenuPolicy(Qt::CustomContextMenu);
                connect(cb,
                        &QComboBox::customContextMenuRequested,
                        this,
                        &balSettingDialog::on_tableWidget_customContextMenuRequested);
            }
        }
    }

    csv.close();





}


balSettingDialog::~balSettingDialog()
{
    delete ui;
}

void balSettingDialog::on_cancel_clicked()
{
    this->close();
}


void balSettingDialog::on_save_clicked()
{
    QFile csv(csvDir);

    if(!csv.open(QIODevice::WriteOnly)){
        qDebug()<<"未找到配置，初始化配置";
        QMessageBox::information(NULL, "保存", "保存失败", QMessageBox::Yes | QMessageBox::No, QMessageBox::Yes);
        return;
    }

    QTextStream cmdList(&csv);

    for(int i = 0; i < ui->tableWidget->rowCount();i++){
        for(int j = 0; j < ui->tableWidget->columnCount();j++){

            QComboBox* cb = (QComboBox*)ui->tableWidget->cellWidget(i,j);
            if(j%2==0){
                cmdList<< cb->currentText();
            }else{
                if(cb->currentText().startsWith(tr("放电"))){
                    cmdList<< "dsg";
                }
                if(cb->currentText().startsWith(tr("充电"))){
                    cmdList<< "chg";
                }
            }
            if(j<ui->tableWidget->columnCount()-1){
                cmdList<< ",";
            }
        }
        if(i<ui->tableWidget->rowCount()-1){
            cmdList<< "\n";
        }
    }
    csv.close();
}


void balSettingDialog::on_tableWidget_customContextMenuRequested(const QPoint &pos)
{
    Q_UNUSED(pos);
    QMenu *menu = new QMenu;
    QAction *insertRowU = menu->addAction(tr("在上方插入一行新命令"));
    QAction *insertRowD = menu->addAction(tr("在下方插入一行新命令"));
    QAction *addRow = menu->addAction(tr("新增一行命令"));
    QAction *deletRow = menu->addAction(tr("删除该行命令"));
    QAction *deletAll = menu->addAction(tr("删除所有命令"));

    connect(insertRowU, &QAction::triggered, [=](){
        int rowTemp = ui->tableWidget->currentRow();
        ui->tableWidget->insertRow(rowTemp);

        for(int j = 0; j < ui->tableWidget->columnCount(); j++){
            QComboBox* cb = new QComboBox;
            if(j%2==0){
                for(int n = 1;n<=13;n++){
                    cb->addItem(tr("%1").arg(n));
                }
                cb->setCurrentText("1");
            }else{
                cb->addItem(tr("放电"));
                cb->addItem(tr("充电"));
                cb->setCurrentText("放电");
            }
            ui->tableWidget->setCellWidget(rowTemp,j,cb);
            cb->setContextMenuPolicy(Qt::CustomContextMenu);
            connect(cb,
                    &QComboBox::customContextMenuRequested,
                    this,
                    &balSettingDialog::on_tableWidget_customContextMenuRequested);
        }

    });

    connect(insertRowD, &QAction::triggered, [=](){
        int rowTemp = ui->tableWidget->currentRow()+1;
        ui->tableWidget->insertRow(rowTemp);

        for(int j = 0; j < ui->tableWidget->columnCount(); j++){
            QComboBox* cb = new QComboBox;
            if(j%2==0){
                for(int n = 1;n<=13;n++){
                    cb->addItem(tr("%1").arg(n));
                }
                cb->setCurrentText("1");
            }else{
                cb->addItem(tr("放电"));
                cb->addItem(tr("充电"));
                cb->setCurrentText("放电");
            }
            ui->tableWidget->setCellWidget(rowTemp,j,cb);
            cb->setContextMenuPolicy(Qt::CustomContextMenu);
            connect(cb,
                    &QComboBox::customContextMenuRequested,
                    this,
                    &balSettingDialog::on_tableWidget_customContextMenuRequested);
        }

    });
    connect(addRow, &QAction::triggered, [=](){
        ui->tableWidget->insertRow(ui->tableWidget->rowCount());
        for(int j = 0; j < ui->tableWidget->columnCount(); j++){
            QComboBox* cb = new QComboBox;
            if(j%2==0){
                for(int n = 1;n<=13;n++){
                    cb->addItem(tr("%1").arg(n));
                }
                cb->setCurrentText("1");
            }else{
                cb->addItem(tr("放电"));
                cb->addItem(tr("充电"));
                cb->setCurrentText("放电");
            }
            ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,j,cb);
            cb->setContextMenuPolicy(Qt::CustomContextMenu);
            connect(cb,
                    &QComboBox::customContextMenuRequested,
                    this,
                    &balSettingDialog::on_tableWidget_customContextMenuRequested);
        }
    });

    connect(deletRow, &QAction::triggered, [=](){
        ui->tableWidget->removeRow(ui->tableWidget->currentRow());
    });

    connect(deletAll, &QAction::triggered, [=](){
        while(ui->tableWidget->rowCount()>0){
            ui->tableWidget->removeRow(0);
        }
    });

    menu->exec(QCursor::pos());
}


QList<QByteArray>* balSettingDialog::loadBalCmdLis(QString dir){
    QList<QByteArray>* list = new QList<QByteArray>;

    QFile csv(dir);

    if(!csv.open(QIODevice::ReadOnly)){
        return list;
    }

    QTextStream cmdList(&csv);
    QList<QByteArray> row = csv.readAll().split('\n');
    QList<QByteArray> item;

    if(row.count()!=0){
        for (int i = 0; i < row.count(); i++)
        {
            QByteArray data;
            item = row.at(i).split(',');
            for(int j=0;j<item.count();j++){
                if(j%2==0){
                    if(QString(item.at(j)).toInt()<=13
                     &&QString(item.at(j)).toInt()>0){
                        data[j] = item.at(j).toInt()-1;
                    }else{
                        data[j] = 0;
                    }
                }else{
                    if(QString(item.at(j)).startsWith("dsg")){
                        data[j] = 1;
                    }else if(QString(item.at(j)).startsWith("chg")){
                        data[j] = 2;
                    }else{
                        data[j] = 1;
                    }
                }
            }
            list->append(data);
        }
    }

    csv.close();
    return list;

}

