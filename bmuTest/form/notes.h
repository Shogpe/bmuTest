#ifndef NOTES_H
#define NOTES_H

#include <QDialog>
#include <QTextDocument>
namespace Ui {
class notes;
}

class notes : public QDialog {
    Q_OBJECT

   public:
    explicit notes(QDialog *parent = nullptr);
    ~notes();

   private:
    Ui::notes *ui;
    QTextDocument* textBrowser;
};

#endif  // NOTES_H
