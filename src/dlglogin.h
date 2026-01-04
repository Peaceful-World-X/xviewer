#ifndef DLGLOGIN_H
#define DLGLOGIN_H

#include <QDialog>

namespace Ui {
class DlgLogin;
}

class DlgLogin : public QDialog
{
    Q_OBJECT

public:
    explicit DlgLogin(QWidget *parent = 0);
    ~DlgLogin();
    int CheckUser(QString name, QString passwords);

signals:
    void sin_Operate(QString oprater, QString sdev, QString host, QString log1, QString log2, QString tTime, int nWriteFlag);
private slots:
    void on_pBtn_login_clicked();

private:
    Ui::DlgLogin *ui;

    int m_ncount = 0;
};

#endif // DLGLOGIN_H
