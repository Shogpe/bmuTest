#ifndef UPDATE_DIALOG_H
#define UPDATE_DIALOG_H

#include <QDialog>
#include <QElapsedTimer>
#include <QTimer>
namespace Ui {
class UpdateDialog;
}

class UpdateDialog : public QDialog {
    Q_OBJECT
    enum MACHINE_STATE {
        M_BOOTLOADR = 0,
        M_TRIGER,
        M_INFO1,
        M_INFO2,
        M_DATA,
        M_EXIT,
    };

   public:
    explicit UpdateDialog(QWidget* parent = nullptr);
    ~UpdateDialog();

   private slots:
    void on_transmitBrowse_clicked();
    void on_transmitButton_clicked();
    void transmitProgress(int progress);
    void timerUpdate();

   signals:
    void msg_send(int proto, const QByteArray b);

   private:
    Ui::UpdateDialog* ui;
    bool transmitButtonStatus;
    int state;
    int loop_time;
    QTimer* timer;
    QElapsedTimer timecost;
    QByteArray m_filedata;
    uint32_t m_version;
    uint32_t m_crc32;
    uint32_t m_crc32_send;
    uint32_t m_filelen;
    uint32_t m_fileoffset;
    int loadfile(QString fileName);
};

#endif  // UPDATE_DIALOG_H
