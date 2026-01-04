#ifndef SYSPARA_H
#define SYSPARA_H

#include <QWidget>
#include <QTimer>
#include <QMenu>
#include "para.h"

namespace Ui {
class SysPara;
}

class SysPara : public QWidget
{
    Q_OBJECT

public:
    explicit SysPara(QWidget *parent = 0);
    ~SysPara();

    void initview();
private:
    Ui::SysPara *ui;
public:
    QTimer tm;
    void initTime();

    void DisplayState(int flow, int state);
signals:
    SetParaValue(Conv_PARA *vpara,QString sValue);
    void sin_Operate(QString oprater, QString sdev, QString host, QString log1, QString log2, QString tTime, int nWriteFlag);

public slots:
    void slot_Timer();
    void cMenuRequested(QPoint pos);
    void SysCofig();    
    void RoleChange(bool enable = false);

private slots:
    void on_pBtn_Reset_clicked();
    void on_tBton_A_clicked();
    void on_tBton_B_clicked();
public:
    int m_nFlow=0;
    int m_nState=0;
    void ParaseState();
    void DisplayAlarm(QStringList list1, QStringList list2);

    QMenu* menuView1;
    void init_lable(QFrame *wg);

};

#endif // SYSPARA_H
