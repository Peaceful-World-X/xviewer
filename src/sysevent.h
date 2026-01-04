#ifndef SYSEVENT_H
#define SYSEVENT_H

#include <QWidget>
#include "para.h"
#include <QProcess>

namespace Ui {
class SysEvent;
}

class SysEvent : public QWidget
{
    Q_OBJECT

public:
    explicit SysEvent(QWidget *parent = 0);
    ~SysEvent();

    void initview1();
    void initview2();

signals:
    void signsEnventCmd(int nStart, int nRecord, int tspan);
    void signsEventSave();
    void sin_Operate(QString oprater, QString sdev, QString host, QString log1, QString log2, QString tTime, int nWriteFlag);
    void logtable();
public slots:
    void on_EventData(QList<EV_D1> list, int nstart, int nrows);  //记录数据
    void on_readoutput();
    void on_readerror();
    void cMenuRequested1(QPoint pos);
    void cMenuRequested2(QPoint pos);
    void EventCofig();
    void EventSave();
    void EventPath();
    void EventLoad();
    void LoadProductid();
    void SavedProductid();
    void DisplayType(int ntype);
    void DisplayFault();
    void DisplayAlarm();
    void DisplayEvent();
    void DisplayNormal();
    void DisplayAll();
    void RoleChange(bool enable = false);

private slots:
    void on_pBtn_ReadEnvent_clicked();
    void on_pBtn_ReadEnventlog_clicked();
    void on_pBtn_ReadOPerationlog_clicked();

    void on_pButton_find_clicked();

    void on_pButton_clear_clicked();

private:
    Ui::SysEvent *ui;
public:
    QList<EVENT_INFO> m_EventDb;
    QList<EVENT_Record> m_EventRecord;
    void updateView();
    EVENT_INFO GetEventInfo(int index);

    QProcess* p = nullptr;
    QMenu* menuView1;
    QMenu* menuView2;
    void readEventxml();
    QIcon iconType[5];
    void LoadIconW();
    void DisplayWin(int ntype);
    void QustLog(QDateTime dt1, QDateTime dt2, int nCount);
    void PermitClearLog(int nclear);
};

#endif // SYSEVENT_H
