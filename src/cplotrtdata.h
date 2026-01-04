#ifndef CPLOTRTDATA_H
#define CPLOTRTDATA_H

#include <QObject>
#include <QDateTime>
#include "para.h"
//#include "mydefin.h"


class CPlotData : public QObject
{
    Q_OBJECT
public:
    explicit CPlotData(QObject *parent = 0);

signals:

public slots:

public:   
    void start(QDateTime time1);
    void updatetime(QDateTime time1);
    bool state();
    void restart();
    void restart(QDateTime time1,bool state);
    void stop();
    void stop(QDateTime time1);
    QDateTime GetTime1();
    QDateTime GetTime2();
    void reset();
    void ClearHash();
    void PushData(QVariant vx, QVariant vy, int nwave, int npoint);
private:
    QDateTime m_time1; //数据开始时间
    QDateTime m_time2; //数据结束时间
    bool bstate = false;
    PLOT_PARA3* m_pwv;  //存波形配置参数
    QList<PLOT_PARA3*> m_list_pwv;

};

#endif // CPLOTRTDATA_H
