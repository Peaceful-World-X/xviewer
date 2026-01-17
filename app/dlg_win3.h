#ifndef DLG_WIN3_H
#define DLG_WIN3_H

#include <QDialog>

namespace Ui {
class Dlg_Win3;
}

class Dlg_Win3 : public QDialog
{
    Q_OBJECT

public:
    explicit Dlg_Win3(QWidget *parent = 0);
    ~Dlg_Win3();

private:
    Ui::Dlg_Win3 *ui;

public:
    void LoadComux();
private slots:
    void on_pBtn_ok_clicked();
};

#endif // DLG_WIN3_H
