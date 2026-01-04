#include "cplotrtdata.h"

CPlotData::CPlotData(QObject *parent) : QObject(parent)
{
     m_time1 = QDateTime::currentDateTime() ;
     m_time2   = m_time1;
     m_pwv = new PLOT_PARA3();
}

void CPlotData::start(QDateTime time1)
{
    m_time1 = time1;
    ClearHash();
    bstate  = true;
}

void CPlotData::reset()
{
    restart();
    bstate = false;
}

void CPlotData::ClearHash()
{
    for(int i=0;i<MAX_WAVE_NUM;i++)
    {
        m_pwv->Plot[i].x.clear();
        m_pwv->Plot[i].n.clear();
        m_pwv->Plot[i].y.clear();
    }

    PLOT_PARA3* prar;
    for(int i=0;i<m_list_pwv.count();i++)
    {
        prar = m_list_pwv.at(i);
        delete prar;
        prar = nullptr;
    }
    m_list_pwv.clear();
}

void CPlotData::restart()
{
    m_time1 = QDateTime::currentDateTime();
    bstate = true;
    ClearHash();
}

void CPlotData::restart(QDateTime time1, bool state)
{
    m_time1 = time1;
    bstate = state;
}

void CPlotData::stop(QDateTime time1)
{
    m_time2 = time1;
    bstate = false;
}

void CPlotData::PushData(QVariant vx, QVariant vy, int nwave, int npoint)
{
    QVector<float> D1 = vx.value< QVector<float> >();
    QVector<float> D2 = vy.value< QVector<float> >();

    ///获取已经读存在波形数量
    long nx = m_pwv->Plot[0].n.count();  //波形缓冲池中记录数量
    ///计算实时曲线时间
    if(m_list_pwv.count() ==0)
    {
        if(nx==0)
        {
            m_time1 = QDateTime::currentDateTime();
            m_time1 = m_time1.addMSecs(-1 * npoint);
            m_time2 = m_time1;
        }
    }
    ///刷新最后的时间
    m_time2 = m_time2.addMSecs(npoint);
    ///添加记录到波形缓冲区
    double fx;
    double fy;
    for(int i=0;i<npoint;i++)
    {

        fx = D1.at(i);        
        for(int j=0;j<nwave;j++)
        {
            fy = D2.at(i*nwave+j);
            m_pwv->Plot[j].n.push_back(nx);
            m_pwv->Plot[j].x.push_back(fx);
            m_pwv->Plot[j].y.push_back(fy);
        }
        nx++;
        if(nx >= MAX_WAVE_HASH_NUM)
        {
            m_list_pwv.push_back(m_pwv);
            m_pwv = new PLOT_PARA3();
            nx = 0;
        }
    }
    if(m_list_pwv.count() > 100)
    {
        m_time1.addMSecs(m_list_pwv.at(0)->Plot[0].n.count());
        m_list_pwv.pop_front();
    }
    D1.clear();
    D2.clear();
}

QDateTime CPlotData::GetTime2()
{
   return m_time2;
}

QDateTime CPlotData::GetTime1()
{
    return m_time1;
}

void CPlotData::stop()
{
    m_time2 = QDateTime::currentDateTime();
    bstate = false;
}

bool CPlotData::state()
{
    return bstate;
}

void CPlotData::updatetime(QDateTime time1)
{
   m_time2 = time1;
}


