#ifndef BMUTEST_H
#define BMUTEST_H

#include <QDebug>
#include <QMutex>
#include <QStandardItem>
#include <QThread>
#include <QTimer>
#include <QWidget>
#include <frmSaveLog.h>
#include "bmuTestWorker.h"
#include "bomaDialog.h"
#include "frmbalancebox/frmbalancebox.h"
#include "ioDialog.h"
#include "ledindicator/ledindicator.h"
#include <QSerialPortInfo>
#include <QSerialPort>
#include "ctrlpowersource.h"



namespace Ui {
class bmuTest;
}

class bmuTest : public QWidget {
    Q_OBJECT

   public:
    explicit bmuTest(QWidget *parent = nullptr);
    ~bmuTest();
    void uiUpdate();

   private:
    struct treeNode {
        treeNode() {}
        QString name;
        QString tips;
    };
    Ui::bmuTest *ui;
    QMutex mMutex;
    TestWorker *m_worker=nullptr;
    frmSaveLog savelog;
    QThread *m_thread=nullptr;
    QTimer *timer=nullptr;
    bomaDialog *m_dlg_boma;
    QStandardItemModel *m_treeModel;
    QStringList headerList;
    QList<QString> treeList;
    ioDialog *m_dlg_io;
    int state;      // 状态机
    int isStop;     // 退出当前测试
    int isAborted;  // 退出测试状态
                    //中间数据

    QList<QSerialPortInfo> comList;
    CtrlPowerSource* pld;

    void treeItem_checkAllChild(QStandardItem *item, bool check);
    void treeItem_checkAllChild_recursion(QStandardItem *item, bool check);
    void treeItem_CheckChildChanged(QStandardItem *item);
    Qt::CheckState checkSibling(QStandardItem *item);
    Qt::CheckState findTreeItemState(QString name);
   private slots:
    void btn_clicked();
    void timerUpdate();
    void pushButton_clicked();

    void cb_stateChanged(int arg);
    //
    void treeItemChanged(QStandardItem *item);
    void on_pb_debug_clicked();

    void on_serial_no_returnPressed();

    void on_chk_CtrlPower_stateChanged(int arg1);

    void on_pb_searchCom_clicked();

    void on_pb_connectPLD_clicked();

    void on_pb_disconnectPLD_clicked();

    void on_pb_readPldTest_clicked();

    void on_pb_startPld_clicked();

    void on_pb_stopPld_clicked();


public slots:
    void log_to_widget(QString text, int error = 0);
    void testDone(int state, int ok);
    void commPortStat(bool stat);
   signals:
    void doTest(int);
    void doFlashOnly();

    // QObject interface
public:
    bool eventFilter(QObject *watched, QEvent *event) override;
};

#endif  // BMUTEST_H
