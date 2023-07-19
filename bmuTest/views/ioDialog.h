#ifndef IODIALOG_H
#define IODIALOG_H

#include <QDialog>
#include <QLabel>
namespace Ui {
class ioDialog;
}
class ioDialog : public QDialog {
    Q_OBJECT

   public:
    explicit ioDialog(QWidget* parent = 0);
    ~ioDialog();

    void setValue(const int current, const int target) {
        this->current_value = current;
        this->target_value = target;
        this->initForm();
    }

   public slots:
    void updateValue(int value,int countdown);

   private:
    Ui::ioDialog* ui;
    int current_value;
    int target_value;
    void initForm();  //初始化窗体内容
};

#endif  // IODIALOG_H
