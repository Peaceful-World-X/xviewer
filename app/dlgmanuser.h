#ifndef DLGMANUSER_H
#define DLGMANUSER_H

#include <QDialog>
#include <QTableView>

namespace Ui {
class DlgManUser;
}

class DlgManUser : public QDialog
{
    Q_OBJECT

public:
    explicit DlgManUser(QWidget *parent = 0);
    ~DlgManUser();

    void loadCfg();
signals:
    void sin_Operate(QString oprater, QString sdev, QString host, QString log1, QString log2, QString tTime, int nWriteFlag);

private:
    Ui::DlgManUser *ui;

public:

    void initView(QTableView *pView);
    void loadUser();
    bool newUser();
    bool deleteUser();
    bool changepassword();
private slots:
    void on_pBt_add_clicked();
    void on_pBt_delete_clicked();
    void on_pBt_ok_clicked();
    void on_tView1_doubleClicked(const QModelIndex &index);
    void on_tView1_clicked(const QModelIndex &index);
    void on_pBt_cleartbl_clicked();
    void on_pBt_changpwd_clicked();
    void on_pBt_right_clicked();
};

#endif // DLGMANUSER_H
