#ifndef SYSDEBUG_H
#define SYSDEBUG_H

#include <QWidget>
#include <QTimer>
#include <QMenu>
#include "para.h"

namespace Ui {
class SysDebug;
}

class SysDebug : public QWidget
{
    Q_OBJECT

public:
    explicit SysDebug(QWidget *parent = 0);
    ~SysDebug();

    void initview();
private:
    Ui::SysDebug *ui;

public:
    QTimer tm;
    void initTime();
    void DisplayState(int flow, int state);
    int nStep=0;
signals:
    void SetParaValue(Conv_PARA *vpara,QString sValue);
    void sin_Operate(QString oprater, QString sdev, QString host, QString log1, QString log2, QString tTime, int nWriteFlag);
    void signal_turnPage(int current_page);
public slots:
    void slot_Timer();
    void cMenuRequested(QPoint pos);
    void SysCofig();
    void DisPlayPage(int nPage);    
    void RoleChange(bool enable = false);
    void resizeEvent(QResizeEvent *re);
    void on_update_lock();
    bool check_unlock_state(int index);
    void Update_ButtonState(QPushButton *button, int index, bool bstate);
    void update_state(Conv_Para_Sys *para1, int index, QPushButton *button, QLabel *lable);
public:
    int m_nFlow=0;
    int m_nState=0;
    void ParaseState();
    void DisplayAlarm(QStringList list1, QStringList list2);

    QMenu* menuView1;

    void CmdExec();
    QString GetCmdInfo(int nstep);
    void ChangeViewWidth();
    void on_update_state();
    bool Get_State(Conv_Para_Sys *para, bool &bValue);
    bool Get_ParaSetValue(Conv_Para_Sys *para, int &nValue, bool bValue);

    int  m_nSetPara[6] = {0};
    bool m_bSate[6]    = {false};
    bool m_bwriteSate[6]    = {false};
    int  m_nlock[6] = {100};
    void on_writeSwitch(int ncfgtag, int nSwitch, QPushButton *button);
private slots:
    void on_cmb_Ctrl_currentIndexChanged(int index);
    void on_tBton_A_clicked();
    void on_tBton_B_clicked();
    void on_pBtn_Reset_clicked();
    void on_pBtn_Prev_clicked();
    void on_pBtn_next_clicked();
    void on_pBtn_end_clicked();
    void on_pBtn_cancel_clicked();
    void on_cmb_Run_clicked();
    void on_cmb_Stop_clicked();
    void on_pBtn_Operate1_clicked();
    void on_pBtn_Operate2_clicked();
    void on_pBtn_Operate3_clicked();
    void on_pBtn_Operate4_clicked();
    void on_pBtn_Operate5_clicked();
    void on_pBtn_Operate6_clicked();
};

#endif // SYSDEBUG_H
