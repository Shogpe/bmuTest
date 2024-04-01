#ifndef BALSETTINGDIALOG_H
#define BALSETTINGDIALOG_H

#include <QList>
#include <QDialog>

namespace Ui {
class balSettingDialog;
}

class balSettingDialog : public QDialog
{
    Q_OBJECT

public:
    explicit balSettingDialog(QWidget *parent = nullptr);
    balSettingDialog(QString dir);
    ~balSettingDialog();

    static QList<QByteArray>* loadBalCmdLis(QString dir);
    QString csvDir;
private slots:
    void on_cancel_clicked();

    void on_save_clicked();

    void on_tableWidget_customContextMenuRequested(const QPoint &pos);

private:
    Ui::balSettingDialog *ui;
};

#endif // BALSETTINGDIALOG_H
