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

   public slots:
    void log_to_widget(QString text, int error = 0);
    void testDone(int state, int ok);
   signals:
    void doTest(int);
    void doFlashOnly();

    // QObject interface
public:
    bool eventFilter(QObject *watched, QEvent *event) override;
};

#endif  // BMUTEST_H
