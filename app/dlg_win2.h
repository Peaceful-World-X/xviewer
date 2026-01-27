#ifndef DLG_WIN2_H
#define DLG_WIN2_H

#include <QDialog>

namespace Ui {
class Dlg_Win2;
}

class Dlg_Win2 : public QDialog
{
    Q_OBJECT

public:
    explicit Dlg_Win2(QWidget *parent = 0);
    ~Dlg_Win2();

    void UseComux(QString str1);
    void autoSelectACDC();  // 自动选择ACDC
private slots:
    void on_pBtn_Login_clicked();

    void on_pBtn_ACDC_clicked();

    void on_pBtn_DCDC_clicked();

    void on_pBtn_DCAC_clicked();

    void on_pBtn_AUXX_clicked();

private:
    Ui::Dlg_Win2 *ui;
};

#endif // DLG_WIN2_H
