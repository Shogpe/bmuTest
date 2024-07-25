#include "bmuTest.h"
#include <QDebug>
#include <QMenu>
#include <QMetaType>
#include <QSettings>
#include "can_protocol.h"
#include "frmsettings.h"
#include "maskwidget.h"
#include "myhelper.h"
#include "ui_bmuTest.h"
#include "FirmwareManager.h"

bmuTest::bmuTest(QWidget* parent) : QWidget(parent), ui(new Ui::bmuTest) {
    ui->setupUi(this);

    // 隐藏部分功能
    ui->pb_debug->hide();

    // 填充选择数据
    ui->logWindow->setReadOnly(true);
    connect(ui->btnStart, &QPushButton::clicked, this, &bmuTest::btn_clicked);
    connect(ui->btnSetting, &QPushButton::clicked, this, &bmuTest::btn_clicked);
    connect(ui->btnReadCPUID, &QPushButton::clicked, this, &bmuTest::btn_clicked);
    Init_dv_BMSProtocol();
    m_thread = new QThread();
    m_worker = new TestWorker();
    timer = new QTimer();

    timer->setInterval(1000);
    connect(timer, &QTimer::timeout, this, &bmuTest::timerUpdate);

    m_dlg_boma = new bomaDialog();
    connect(m_dlg_boma, &QDialog::finished, [=](int result) {
        qDebug() << "dlg fi." << result;
        m_worker->stopTest();
    });
    m_dlg_io = new ioDialog();
    connect(m_dlg_io, &QDialog::finished, [=](int result) {
        qDebug() << "dlg fi." << result;
        m_worker->stopTest();
    });

    connect(m_worker, &TestWorker::update_data, this, [=](int mode, int value, int countdown) {
        if (mode == 0) {
            m_dlg_boma->setValue(m_worker->current_boma, (~m_worker->init_boma) & 0x1F);
            m_dlg_boma->show();
        } else if (mode == 1) {
            m_dlg_boma->updateValue(value, countdown);
        } else if (mode == 2) {
            m_dlg_boma->hide();
        } else if (mode == 3) {
            m_dlg_io->setValue(m_worker->current_status, (~m_worker->init_status) & 0x3);
            m_dlg_io->show();
        } else if (mode == 4) {
            m_dlg_io->updateValue(value, countdown);
        } else if (mode == 5) {
            m_dlg_io->hide();
        } else {
            m_dlg_boma->hide();
            m_dlg_io->hide();
        }
    });
    connect(m_worker, &TestWorker::LogMsg, this, &bmuTest::log_to_widget);
    connect(m_worker, &TestWorker::showMsg, this, [](int type, QString msg) {
        Q_UNUSED(type);
        myHelper::ShowMessageBoxError(msg);
    });
    connect(m_thread, &QThread::finished, m_worker, &QObject::deleteLater);
    connect(this, &bmuTest::doTest, m_worker, &TestWorker::doTest);
    connect(this, &bmuTest::doFlashOnly, m_worker, &TestWorker::doFlashOnly);
    connect(m_worker, &TestWorker::done, this, &bmuTest::testDone);
    m_worker->moveToThread(m_thread);
    m_thread->start();
    QTimer::singleShot(1000, this, [=]() {
        MaskWidget::Instance()->setMainWidget(this->topLevelWidget());
        //        MaskWidget::Instance()->setDialogNames(QStringList() << "bomaDialog");
    });
    ui->cbAutoStart->setChecked(QSettings("config.ini", QSettings::IniFormat).value("test/auto", false).toBool());
    ui->cbFlash->setChecked(QSettings("config.ini", QSettings::IniFormat).value("test/Flash", true).toBool());
    connect(ui->cbAutoStart, &QCheckBox::stateChanged, this, &bmuTest::cb_stateChanged);
    connect(ui->cbFlash, &QCheckBox::stateChanged, this, &bmuTest::cb_stateChanged);

    //树形测试
    ui->treeView->setEditTriggers(QAbstractItemView::NoEditTriggers);


    headerList << tr("项目名") << tr("信息");
    m_treeModel = new QStandardItemModel(ui->treeView);  
    m_treeModel->setHorizontalHeaderLabels(headerList);

    QStandardItem* itemProject = new QStandardItem(tr("测试项目"));
    itemProject->setCheckable(true);
    itemProject->setTristate(true);
    itemProject->setCheckState(Qt::Checked);
    itemProject->setIcon(QIcon());

//    ui->treeView->setItemsExpandable(false);
    m_treeModel->appendRow(itemProject);
    m_treeModel->setItem(m_treeModel->indexFromItem(itemProject).row(), 1, new QStandardItem(tr("备注")));
    treeList << tr("模拟量测试")
             << tr("均衡测试")
             << tr("指拨测试")
             << tr("IO测试");

    for (int i = 0; i < treeList.count(); ++i) {
        QStandardItem* itemgroup = new QStandardItem(treeList.at(i));
        itemProject->appendRow(itemgroup);
        itemgroup->setCheckable(true);
        itemgroup->setCheckState(Qt::Checked);
        //        itemProject->setChild(itemgroup->index().row(), 1, new QStandardItem(treeList.at(i).tips));
    }

    connect(m_treeModel, &QStandardItemModel::itemChanged, this, &bmuTest::treeItemChanged);
    ui->treeView->setModel(m_treeModel);
    //    ui->tableBMU->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    ui->treeView->header()->setSectionResizeMode(QHeaderView::ResizeToContents);
    ui->treeView->expandAll();
}

bmuTest::~bmuTest() {
    qDebug()<<"~bmuTest entry";
    if (timer->isActive()) timer->stop();
    m_thread->quit();
    m_thread->wait();

    delete ui;
    qDebug()<<"~bmuTest leave";
}

void bmuTest::treeItemChanged(QStandardItem* item) {
    if (item == nullptr) return;
    if (item->isCheckable()) {
        //如果条目是存在复选框的，那么就进行下面的操作
        Qt::CheckState state = item->checkState();  //获取当前的选择状态
        if (item->isTristate()) {
            //如果条目是三态的，说明可以对子目录进行全选和全不选的设置
            if (state != Qt::PartiallyChecked) {
                //当前是选中状态，需要对其子项目进行全选
                treeItem_checkAllChild(item, state == Qt::Checked ? true : false);
            }
        } else {
            //说明是两态的，两态会对父级的三态有影响
            //判断兄弟节点的情况
            treeItem_CheckChildChanged(item);
        }
    }
}
///
/// \brief 递归设置所有的子项目为全选或全不选状态
/// \param item 当前项目
/// \param check true时为全选，false时全不选
///
void bmuTest::treeItem_checkAllChild(QStandardItem* item, bool check) {
    if (item == nullptr) return;
    int rowCount = item->rowCount();
    for (int i = 0; i < rowCount; ++i) {
        QStandardItem* childItems = item->child(i);
        treeItem_checkAllChild_recursion(childItems, check);
    }
    if (item->isCheckable()) item->setCheckState(check ? Qt::Checked : Qt::Unchecked);
}

void bmuTest::treeItem_checkAllChild_recursion(QStandardItem* item, bool check) {
    if (item == nullptr) return;
    int rowCount = item->rowCount();
    for (int i = 0; i < rowCount; ++i) {
        QStandardItem* childItems = item->child(i);
        treeItem_checkAllChild_recursion(childItems, check);
    }
    if (item->isCheckable()) item->setCheckState(check ? Qt::Checked : Qt::Unchecked);
}
Qt::CheckState bmuTest::checkSibling(QStandardItem* item) {
    //先通过父节点获取兄弟节点
    QStandardItem* parent = item->parent();
    if (nullptr == parent) return item->checkState();
    int brotherCount = parent->rowCount();
    int checkedCount(0), unCheckedCount(0);
    Qt::CheckState state;
    for (int i = 0; i < brotherCount; ++i) {
        QStandardItem* siblingItem = parent->child(i);
        state = siblingItem->checkState();
        if (Qt::PartiallyChecked == state)
            return Qt::PartiallyChecked;
        else if (Qt::Unchecked == state)
            ++unCheckedCount;
        else
            ++checkedCount;
        if (checkedCount > 0 && unCheckedCount > 0) return Qt::PartiallyChecked;
    }
    if (unCheckedCount > 0) return Qt::Unchecked;
    return Qt::Checked;
}
///
/// \brief 根据子节点的改变，更改父节点的选择情况
/// \param item
///
void bmuTest::treeItem_CheckChildChanged(QStandardItem* item) {
    if (nullptr == item) return;
    Qt::CheckState siblingState = checkSibling(item);
    QStandardItem* parentItem = item->parent();
    if (nullptr == parentItem) return;
    if (Qt::PartiallyChecked == siblingState) {
        if (parentItem->isCheckable() && parentItem->isTristate()) parentItem->setCheckState(Qt::PartiallyChecked);
    } else if (Qt::Checked == siblingState) {
        if (parentItem->isCheckable()) parentItem->setCheckState(Qt::Checked);
    } else {
        if (parentItem->isCheckable()) parentItem->setCheckState(Qt::Unchecked);
    }
    treeItem_CheckChildChanged(parentItem);
}
Qt::CheckState bmuTest::findTreeItemState(QString name) {
    QList<QStandardItem*> itemList = m_treeModel->findItems(name, Qt::MatchExactly | Qt::MatchRecursive);
    if (itemList.count() > 0) {
        return itemList.at(0)->checkState();
    }
    return Qt::Unchecked;
}

void bmuTest::btn_clicked() {
    QPushButton* btn = (QPushButton*)sender();
    qDebug() << btn->objectName();
    timer->stop();
    if (btn->objectName() == "btnStart") {
        Qt::CheckState chk_state = findTreeItemState(tr("测试项目"));
        if (chk_state == Qt::PartiallyChecked) {                       
            if (myHelper::ShowMessageBoxQuesion(tr("未完整测试，是否继续？")) != QDialog::Accepted) {               
                return;
            }
        } else if (chk_state == Qt::Unchecked) {
            myHelper::ShowMessageBoxError(tr("未选择测试项目，取消!"));
            return;
        }

        if(findTreeItemState(treeList.at(0)) == Qt::Checked
         ||findTreeItemState(treeList.at(1)) == Qt::Checked){
            m_worker->batSimRequire = true;
        }else{
            m_worker->batSimRequire = false;
        }
        this->isStop = false;
        this->isAborted = false;
        ui->logWindow->clear();
        ui->Result->setText(tr("测试中..."));
        ui->Result->setStyleSheet("");
        btn->setObjectName("btnStop");
        btn->setText(tr("停止测试"));
        m_worker->setSN(ui->serial_no->text());
        state = TestWorker::T_INIT;
        emit m_worker->startTest();
        emit doTest(state);
    } else if (btn->objectName() == "btnStop") {
        btn->setObjectName("btnStart");
        btn->setText(tr("开始测试"));
        emit m_worker->stopTest();
        this->isAborted = true;
    } else if (btn->objectName() == "btnSetting") {
        frmSettings* set = new frmSettings();
        set->exec();
        set->deleteLater();
    } else if (btn->objectName() == "btnReadCPUID") {
        QString hdw = QSettings("config.ini", QSettings::IniFormat).value("test/bmuHwVer", "BMU3.0").toString();
        bool flashx2 = QSettings("config.ini", QSettings::IniFormat).value("test/flashx2", false).toBool();
        if(hdw.startsWith("BMU-KB52SA")&&flashx2){
            //读两个
            QString device = QSettings("config.ini", QSettings::IniFormat).value("test/type", "GD32F303VC").toString();
            QString device2 = QSettings("config.ini", QSettings::IniFormat).value("test/type2", "STM32G030F6").toString();

            QString sn = QSettings("config.ini", QSettings::IniFormat).value("jlink/jlinkSn1", "0").toString();
            QString sn2 = QSettings("config.ini", QSettings::IniFormat).value("jlink/jlinkSn2", "0").toString();

            QByteArray cpuids;
            log_to_widget(QString("读取cpu ID..."), 0);
            FirmwareManager::instance().ReadUUID(device, cpuids, sn);
            if (cpuids.length() == 0) {
                log_to_widget("读上板cpu ID失败.", 1);
            } else {
                log_to_widget(QString("上板 Cpu Id:%1").arg(QString(cpuids.toHex())), 0);
            }

            cpuids.clear();
            FirmwareManager::instance().ReadUUID(device2, cpuids, sn2);
            if (cpuids.length() == 0) {
                log_to_widget("读底板cpu ID失败.", 1);
            } else {
                log_to_widget(QString("底板 Cpu Id:%1").arg(QString(cpuids.toHex())), 0);
            }
        }else{
            //读一个
            QString device = QSettings("config.ini", QSettings::IniFormat).value("test/type", "STM32F103RC").toString();
            QByteArray cpuids;
            FirmwareManager::instance().ReadUUID(device, cpuids);
            if (cpuids.length() == 0) {
                log_to_widget("read cpu id failed.", 1);
            } else {
                log_to_widget(QString("Cpu Id:%1").arg(QString(cpuids.toHex())), 0);
            }
        }

    }
    qDebug() << btn->objectName();
}

void bmuTest::log_to_widget(QString text, int error) {
    QColor cur_text_color = ui->logWindow->textColor();
    if (error) {
        ui->logWindow->setTextColor(Qt::red);
    }else{
        ui->logWindow->setTextColor(Qt::black);
    }
    ui->logWindow->append(text);
    ui->logWindow->setTextColor(cur_text_color);
}
void bmuTest::testDone(int state, int error) {
    qDebug() << state;
    switch (state) {
        case TestWorker::T_INIT: {
            if (error) {
                log_to_widget(tr("初始化失败，放弃测试！"), error);
                this->isAborted = true;
                break;
            }
            state = TestWorker::T_FLASH;

            m_worker->slotFlash();
        } break;
        case TestWorker::T_FLASH: {
            if (error) {
                log_to_widget(tr("烧录失败，放弃测试！"), error);
                this->isAborted = true;
                break;
            }
            state = TestWorker::T_COM_CHK;
            //            m_worker->slotEnvCheck();
            emit doTest(state);
        } break;
        case TestWorker::T_COM_CHK: {
            if (error) {
                log_to_widget(tr("通信检测失败,取消测试！"), error);
                this->isAborted = true;
                break;
            }
            ui->labelVersion->setText(m_worker->current_ver);
            if (findTreeItemState(treeList.at(0)) == Qt::Checked) {
                state = TestWorker::T_AI_CHK;
                emit doTest(state);
                // m_worker->slotAIcheck();

            } else {
                testDone(TestWorker::T_AI_CHK, 1);
            }
        } break;
        case TestWorker::T_AI_CHK: {
            if (findTreeItemState(treeList.at(1)) == Qt::Checked) {
                state = TestWorker::T_BALANCE_CHK;
                // m_worker->slotBALANCE_CHK();
                emit doTest(state);
            } else {
                testDone(TestWorker::T_BALANCE_CHK, 1);
            }
        } break;
        case TestWorker::T_BALANCE_CHK: {
            if (findTreeItemState(treeList.at(2)) == Qt::Checked) {
                //            m_worker->slotBOMA_CHK();
                state = TestWorker::T_BOMA_CHK;
                emit doTest(state);
                qDebug("打开窗口");
            } else {
                testDone(TestWorker::T_BOMA_CHK, 1);
            }
        } break;
        case TestWorker::T_BOMA_CHK: {
            if (findTreeItemState(treeList.at(3)) == Qt::Checked) {
                //            m_worker->slotIO_CHK();
                state = TestWorker::T_IO_CHK;
                emit doTest(state);
            } else {
                testDone(TestWorker::T_IO_CHK, 1);
            }
        } break;
        case TestWorker::T_IO_CHK: {
            m_worker->slotExit((findTreeItemState(tr("测试项目")) != Qt::Checked));
            state = TestWorker::T_EXIT;
        } break;
        case TestWorker::T_FLASHONLY:{
            if (error) {
                log_to_widget(tr("烧录失败，放弃测试！"), error);

            }else{
                log_to_widget(tr("烧录成功！"), error);
            }
            state = TestWorker::T_EXIT;
            break;
        } break;
        case TestWorker::T_EXIT: {
            if (error == 0) {
                ui->Result->setText(tr("测试通过"));
                ui->Result->setStyleSheet("background-color:green;");
            } else {
                ui->Result->setText(tr("测试失败"));
                ui->Result->setStyleSheet("background-color:red;");
            }
            ui->btnStart->setObjectName("btnStart");
            ui->btnStart->setText(tr("开始测试"));
            state = TestWorker::T_EXIT;
        }
        default: {
            qDebug() << "over" << error;
            log_to_widget(tr("测试结束"));
        } break;
    };
    //    mMutex.lock();
    if (this->isAborted) {
        this->isAborted = false;
        qDebug() << "Aborted";
        state = TestWorker::T_IDLE;
        m_worker->slotExit(1);
        ui->btnStart->setObjectName("btnStart");
        ui->btnStart->setText(tr("开始测试"));
    }
    //    mMutex.unlock();
    uiUpdate();
}
void bmuTest::timerUpdate() {}

void bmuTest::uiUpdate() {
    this->update();
    //    BMU_DATA_T* pBmuData = &bmu_data;
    //    ui->Udc->setValue(pBmuData->Udc);
    //    QList<QDoubleSpinBox*> UList;
    //    UList << ui->Ucell_1 << ui->Ucell_2 << ui->Ucell_3 << ui->Ucell_4 << ui->Ucell_5 << ui->Ucell_6 << ui->Ucell_7 << ui->Ucell_8 << ui->Ucell_9 <<
    //    ui->Ucell_10
    //          << ui->Ucell_11 << ui->Ucell_12 << ui->Ucell_13 << ui->Ucell_14 << ui->Ucell_15 << ui->Ucell_16;
    //    for (int i = 0; i < UList.size(); i++) {
    //        UList.at(i)->setValue(pBmuData->Ucell[i]);
    //        QString prefix = "";
    //        if ((pBmuData->Ubreak >> i) & 0x01) {
    //            prefix = "(断线)";
    //        } else if ((pBmuData->BalanceStatus >> i) & 0x01) {
    //            prefix = "(均衡)";
    //        }
    //        UList.at(i)->setPrefix(QString("电压%1%2: ").arg(i + 1).arg(prefix));
    //    }
    //    QList<QDoubleSpinBox*> TList;
    //    TList << ui->Tcell_1 << ui->Tcell_2 << ui->Tcell_3 << ui->Tcell_4 << ui->Tcell_5 << ui->Tcell_6 << ui->Tcell_7 << ui->Tcell_8;
    //    for (int i = 0; i < TList.size(); i++) {
    //        TList.at(i)->setValue(pBmuData->Tcell[i]);
    //        TList.at(i)->setPrefix(QString("温度%1: ").arg(i + 1));
    //    }
    //    ui->Tpole_1->setValue(pBmuData->Tpole[0]);
    //    ui->Tpole_2->setValue(pBmuData->Tpole[1]);
    //    ui->Trise->setValue(pBmuData->Trise);
    //    ui->Trise->setPrefix(QString("最大温升(%1): ").arg(pBmuData->TriseID));
    //    ui->BalSet->setText(GetBalanceValue((pBmuData->BalanceMode << 8) | pBmuData->BalanceIset));
    //    ui->BalU24->setText(QString("均衡电压: %1 V").arg(pBmuData->Balance24));
    //    ui->BalNchg->setValue(pBmuData->BalanceNchg);
    //    ui->BalNdischg->setValue(pBmuData->BalanceNdischg);
    //    ui->BalIa->setText(QString("均衡电流: %1 A").arg(pBmuData->BalanceIa));
    //    ui->BalErr->setText("均衡故障: " + GetBalanceStatus(pBmuData->BalanceErr));

    //    QList<QDoubleSpinBox*> EchgList;
    //    EchgList << ui->Echg_1 << ui->Echg_2 << ui->Echg_3 << ui->Echg_4 << ui->Echg_5 << ui->Echg_6 << ui->Echg_7 << ui->Echg_8 << ui->Echg_9 <<
    //    ui->Echg_10
    //             << ui->Echg_11 << ui->Echg_12 << ui->Echg_13 << ui->Echg_14 << ui->Echg_15 << ui->Echg_16;
    //    for (int i = 0; i < EchgList.size(); i++) {
    //        EchgList.at(i)->setValue(pBmuData->Echg[i]);
    //        EchgList.at(i)->setPrefix(QString("电池%1: ").arg(i + 1));
    //    }
    //    QList<QDoubleSpinBox*> EdischgList;
    //    EdischgList << ui->Edischg_1 << ui->Edischg_2 << ui->Edischg_3 << ui->Edischg_4 << ui->Edischg_5 << ui->Edischg_6 << ui->Edischg_7 <<
    //    ui->Edischg_8
    //                << ui->Edischg_9 << ui->Edischg_10 << ui->Edischg_11 << ui->Edischg_12 << ui->Edischg_13 << ui->Edischg_14 << ui->Edischg_15 <<
    //                ui->Edischg_16;
    //    for (int i = 0; i < EdischgList.size(); i++) {
    //        EdischgList.at(i)->setValue(pBmuData->Edischg[i]);
    //        EdischgList.at(i)->setPrefix(QString("电池%1: ").arg(i + 1));
    //    }

    //    ui->hardVer->setText(QString("硬件：A%1").arg(pBmuData->HardVer));
    //    ui->softVer->setText(QString("软件：%1").arg(myHelper::IntegerToHexString(pBmuData->SoftVer)));
}

void bmuTest::pushButton_clicked() {}

void bmuTest::cb_stateChanged(int arg) {
    QComboBox* cb = (QComboBox*)sender();
    if (cb->objectName() == "cbAutoStart") {
        QSettings("config.ini", QSettings::IniFormat).setValue("test/auto", arg);
    } else if (cb->objectName() == "cbFlash") {
        QSettings("config.ini", QSettings::IniFormat).setValue("test/Flash", arg);
    }
}

void bmuTest::on_pb_debug_clicked()
{
    savelog.show();
}


void bmuTest::on_btnFlashOnly_clicked()
{
    emit doFlashOnly();
}



