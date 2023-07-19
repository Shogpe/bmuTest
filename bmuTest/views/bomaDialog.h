#ifndef BOMADIALOG_H
#define BOMADIALOG_H

#include <QDialog>
#include <QLabel>
namespace Ui {
class bomaDialog;
}
class bomaDialog : public QDialog {
    Q_OBJECT

   public:
    explicit bomaDialog(QWidget* parent = 0);
    ~bomaDialog();

    void setValue(const int current, const int target) {
        this->current_value = current;
        this->target_value = target;
        this->initForm();
    }

   public slots:
    void updateValue(int value,int countdown);

   private:
    Ui::bomaDialog* ui;
    int current_value;
    int target_value;
    void initForm();  //初始化窗体内容
};

#endif  // BOMADIALOG_H
