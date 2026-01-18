#include "ttiansockets.h"
#include "waveplot.h"
#include "sysevent.h"
#include "globalpara.h"

#include <QMetaType>
#include <QVariant>

//Q_DECLARE_METATYPE(QVector<float>)

#define TCP_COUNT 1

#define II_WAVE_NULL  0   //无波形
#define II_WAVE_SET   1   //波形设置
#define II_WAVE_READ  2  //读波形
#define II_WAVE_STOP  3   //停止波形
#define II_WAVE_NEW   4   //波形返回消息


#define II_FAULTWAVE_STAT   5   //故障波形状态
#define II_SYSPARA          6   //读监视参数
#define II_ENCENT           7   //读取故障记录
#define II_PARAWRITE_STA    8   //读写参数值

#define II_FAULTWAVE_CNT   10   //故障波形读的次数

#define FAULTWAVE_STEP_0   0    //读状态
#define FAULTWAVE_STEP_1   1    //读数据包
#define FAULTWAVE_STEP_2   2    //中间状态
#define FAULTWAVE_STEP_3   3    //结束状态

#define MAX_WRITE_CNT 3   //参数写次数

#define ACK_TIME_CMD   150
#define ACK_TIME_WAVE  250
//#define ACK_WAVE_POINT 350
#define ACK_WAVE_POINT 5000
#define ACK_ENVENT_POINT 5000
#define ACK_FAULTTIME_CMD   1000
#define ACK_EVENTTTIME_CMD   300

#define TIME_CMD_SPAN   300
#define EVENT_READ_NUM  200

#define READ_WAVE_FIRST  1

//读取故障波形一个波形最大点数
#define FAULTWAVE_PACKET_MAX    200
#define FAULTWAVE_PACKET_ALLSTEP   5

#define MAX_FAULWAVE_NUM 1000
#define MAX_FAULTWAVE_PLOT 50

extern PLOT_PARA m_plotpara[MAX_WAVE_NUM];
extern PLOT_PARA* m_pWave[MAX_WAVE_NUM];  //存波形配置参数
extern QList<W_POINT*> wpt[12];
extern WavePlot  *g_wave_widget;
extern SysEvent  *g_event_widget;
extern QList<SYS_CONVX*> g_convx;
extern FW_POINT faultpoint;

extern QList<FW_POINT*> m_FaultWaveList;
extern QList<Conv_PARA*> g_sysSpy;
extern QList<CONVX*> g_sysPacketConvx;
extern USER_PARA* g_sysuser;

TTianSockets::TTianSockets(QObject *parent) : QObject(parent)
{

    /*

    QThread * th;
    th = new QThread(this);
    th->start();
    for (int i = 0; i < TCP_COUNT ; ++i)
    {
        TcpSocket * tmp = new TcpSocket;
        connect(this,&TTianSockets::connectsocket,tmp,&TcpSocket::cth);
        connect(this,&TTianSockets::sent,tmp,&TcpSocket::sent);
        connect(tmp,&TcpSocket::sentdata,this,&TTianSockets::sentstring);
        connect(tmp,&TcpSocket::senterro,this,&TTianSockets::sentstring);
        connect(this,&TTianSockets::disconnectsoc,tmp,&TcpSocket::disconnectFromHost);


        if (i %20 == 0)
        {
            th = new QThread(this);
            th->start();
        }
        tmp->moveToThread(th);
    }
    */

    m_thread = new QThread(this);
    m_thread->start();
    m_socket = new TcpSocket;
    //tcp 连接
     connect(m_socket,&TcpSocket::connected,this,&TTianSockets::slot_connected);
    //tcp 断开
    connect(m_socket,&TcpSocket::disconnected,this,&TTianSockets::slot_disconnected);
    //连接断开2（强制断开 + abort，避免残留状态）
    connect(this,&TTianSockets::disconnectsoc,this,[&](){
        if(m_socket)
        {
            m_socket->abort();
            m_socket->disconnectFromHost();
        }
    });
    //返回信息
    connect(m_socket,&TcpSocket::senterro,this,&TTianSockets::senterro);


    connect(this,&TTianSockets::connectsocket,m_socket,&TcpSocket::cth);
    //读数命令包 03
    connect(this,&TTianSockets::send,m_socket,&TcpSocket::send);
    //写数命令包 06
    connect(this,&TTianSockets::write1,m_socket,&TcpSocket::write1);
    //设置波形 50
    connect(this,&TTianSockets::waveset2,m_socket,&TcpSocket::waveset2);
    //读波形  51
    connect(this,&TTianSockets::waveread2,m_socket,&TcpSocket::waveread2);
    //停止波形
    connect(this,&TTianSockets::wavestop,m_socket,&TcpSocket::wavestop);
    //请求客户端命令包
    connect(m_socket,&TcpSocket::qusetdata,this,&TTianSockets::qusetdata);
    //客户端返回命令包
    connect(m_socket,&TcpSocket::receivedata,this,&TTianSockets::receivedata);
    connect(m_socket,&TcpSocket::receivedata2,this,&TTianSockets::receivedata2);

    connect(this,&TTianSockets::sig_WaveData,g_wave_widget,&WavePlot::slot_WaveData);
    connect(this,&TTianSockets::sig_EventData,g_event_widget,&SysEvent::on_EventData);
    //故障波形 60
    connect(this,&TTianSockets::faultwavestate,m_socket,&TcpSocket::faultwavestate);
    //事件读取
    connect(this,&TTianSockets::enventread,m_socket,&TcpSocket::enventread);
    //事件保存
    connect(this,&TTianSockets::EventSave,g_event_widget,&SysEvent::EventSave);

    m_socket->moveToThread(m_thread);

    //自动读取线程
    connect(&tm,&QTimer::timeout,this,&TTianSockets::sent);
    tm.start(300);
    m_tTimeSysPara = QTime::currentTime();
}


void TTianSockets::receivedata(const QString &str)
{
    emit sentstring("C->S: "+str);
}

void TTianSockets::qusetdata(const QString &str)
{
    emit sentstring(str);
}

bool TTianSockets::analyses06(const QByteArray &barr,int len,int cmd )
{
    //判断是不是06码
    if(m_convx_w.count())
    {
        CONVX_W* pw = m_convx_w.at(0);
        if(pw->nMBAP ==  nlastMBAP) //判断是不是该数据包
        {
            if(cmd == 0x06)
            {
              emit sentstring(QString(pw->para->VName + "写入成功!"));
              m_convx_w.pop_front();
              return true;
            }
            else if (cmd == 0x86)
            {

                if(pw->nCNT >= MAX_WRITE_CNT)
                {
                    emit sentstring(QString(pw->para->VName + "第%1次写入失败!放弃写入.").arg(pw->nCNT));
                    m_convx_w.pop_front();
                    m_convx_rw.pop_back();
                }
                else
                {
                    emit sentstring(QString(pw->para->VName + "第%1次写入失败!").arg(pw->nCNT));
                }
              return true;
            }

        }
        if(pw->nCNT> MAX_WRITE_CNT)
        {
            emit sentstring(QString(pw->para->VName + "写入失败!放弃写入.").arg(pw->nCNT));
            m_convx_w.pop_front();
            m_convx_rw.pop_back();
        }
    }
    return false;

}

bool TTianSockets::analyses03Watch(const QByteArray &barr, int len , CONVX *pconvx)
{
    if(!m_pSysPara)
        return false;

    int n=0;
    int nMax =  pconvx->listPara.count();
    int n1;
    int n2;
    int n3;
    int offset1 = 9;
    bool ok;
    shht vt;
    int nbit;
    double fv;
    int offsetcmd = 7;
    int ncmd = barr[offsetcmd];

    if(len<10)
        return false;

    while(n<nMax)
    {
        Conv_PARA* pPara = pconvx->listPara.at(n);
        if(n==0)
            n1 = pPara->nReg.toInt(&ok,16);
        n2 = pPara->nReg.toInt(&ok,16);
        n3 = n2- n1;
        n3 *= 2;

        if(len < (offset1 + n3 +1) )
            break;
        if(offset1+ n3 + 1 >= barr.length())
            break;

        vt.char_v[0]=barr[offset1+ n3 + 1];
        vt.char_v[1]=barr[offset1+ n3];


        nbit = pPara->Bit.toInt();
        nbit *= (-1);
        switch (pPara->VType.toInt())
        {
        case 0:  //开关量
            pPara->nValue=vt.short_v;
            pPara->sValue = QString().sprintf("%04X",vt.unshort_v);
            pPara->fValue = pPara->nValue;
            break;
        case 1: //整形
            pPara->nValue = vt.short_v;
            pPara->sValue = QString().sprintf("%d",vt.short_v);
            pPara->fValue = pPara->nValue;
            break;
        case 2: //浮点型
            fv = vt.short_v;
            fv *= qPow(10,nbit);
            pPara->fValue = fv;
            if( abs(nbit)==1)
                pPara->sValue = QString().sprintf("%0.1f",fv);
            else if( abs(nbit)==3)
                pPara->sValue = QString().sprintf("%0.3f",fv);
            else if( abs(nbit)==4)
                pPara->sValue = QString().sprintf("%0.4f",fv);
            else
                pPara->sValue = QString().sprintf("%0.2f",fv);

            break;
        default:
            pPara->fValue = 0.00f;
            break;
        }
        n++;
    }
    return false;
}

bool TTianSockets::analyses03WriteSta(const QByteArray &barr,int len )
{
    if(m_convx_rw.count() < 1)
        return false;

    CONVX_W* pw = m_convx_rw.at(0);
    int offset1 = 9;
    shht vt;
    int nbit;
    double fv;
    int offsetcmd = 7;
    int ncmd = barr[offsetcmd];

    if(len<10)
        return false;

    Conv_PARA* pPara = pw->para;
    vt.char_v[0]=barr[offset1 + 1];
    vt.char_v[1]=barr[offset1 ];
    nbit = pPara->Bit.toInt();
    nbit *= (-1);
    switch (pPara->VType.toInt())
    {
    case 0:  //开关量
        pPara->nValue=vt.short_v;
        pPara->sValue = QString().sprintf("%04X",vt.unshort_v);
        pPara->fValue = pPara->nValue;
        break;
    case 1: //整形
        pPara->nValue = vt.short_v;
        pPara->sValue = QString().sprintf("%d",vt.short_v);
        pPara->fValue = pPara->nValue;
        break;
    case 2: //浮点型
        fv = vt.short_v;
        fv *= qPow(10,nbit);
        pPara->fValue = fv;
        if( abs(nbit)==1)
            pPara->sValue = QString().sprintf("%0.1f",fv);
        else if( abs(nbit)==3)
            pPara->sValue = QString().sprintf("%0.3f",fv);
        else if( abs(nbit)==4)
            pPara->sValue = QString().sprintf("%0.4f",fv);
        else
            pPara->sValue = QString().sprintf("%0.2f",fv);

        break;
    default:
        pPara->fValue = 0.00f;
        break;
    }
    pw->nSta =0;
    emit sentstring(QString("读取成功。被写参数[%1]  [%2]").arg(pPara->sUUID).arg(pPara->VName));
    m_convx_rw.pop_front();
    return true;
}

bool TTianSockets::analyses03(const QByteArray &barr,int len )
{

    int n=0;
    int nMax =  m_pConvX->listPara.count();
    int n1;
    int n2;
    int n3;
    int offset1 = 9;
    bool ok;
    shht vt;
    int nbit;
    double fv;
    int offsetcmd = 7;
    int ncmd = barr[offsetcmd];

    if(len<10)
        return false;

    while(n<nMax)
    {
        Conv_PARA* pPara = m_pConvX->listPara.at(n);
        if(n==0)
            n1 = pPara->nReg.toInt(&ok,16);
        n2 = pPara->nReg.toInt(&ok,16);
        n3 = n2- n1;
        n3 *= 2;

        if(len < (offset1 + n3 +1) )
            break;
        if(offset1+ n3 + 1 >= barr.length())
            break;

        vt.char_v[0]=barr[offset1+ n3 + 1];
        vt.char_v[1]=barr[offset1+ n3];


        nbit = pPara->Bit.toInt();
        nbit *= (-1);
        switch (pPara->VType.toInt())
        {
        case 0:  //开关量
            pPara->nValue=vt.short_v;
            pPara->sValue = QString().sprintf("%04X",vt.unshort_v);
            pPara->fValue = pPara->nValue;
            break;
        case 1: //整形
            pPara->nValue = vt.short_v;
            pPara->sValue = QString().sprintf("%d",vt.short_v);
            pPara->fValue = pPara->nValue;
            break;
        case 2: //浮点型
            fv = vt.short_v;
            fv *= qPow(10,nbit);
            pPara->fValue = fv;
            if( abs(nbit)==1)
                pPara->sValue = QString().sprintf("%0.1f",fv);
            else if( abs(nbit)==3)
                pPara->sValue = QString().sprintf("%0.3f",fv);
            else if( abs(nbit)==4)
                pPara->sValue = QString().sprintf("%0.4f",fv);
            else
                pPara->sValue = QString().sprintf("%0.2f",fv);

            break;
        default:
            pPara->fValue = 0.00f;
            break;
        }

        n++;
    }

    return false;
}



void TTianSockets::receivedata2(const QString &str, const QByteArray &barr,int xMBAP)
{
    emit sentstring("S->C: "+str);
    m_ReadCNT = 0;

    if(xMBAP!=nlastMBAP)
    {
        emit sentstring(QString("send=%1 receive=%2 同步码码错误,抛弃处理").arg(nlastMBAP).arg(xMBAP));
        return ;
    }
    //解析数据
    if(!m_pConvX)
        return;
    //数据长度
    int nLen=barr.length();
    if(nLen<7)
        return ;
    int offsetcmd = 7;
    unsigned int ncmd = (0x00FF & barr[offsetcmd]);
    //命令码判断
    if(ncmd == 0x50) //波形命令
    {
        return ;
    }
    else if(ncmd == 0x51) //波形数据
    {
        analysesWave(barr,nLen);
        return ;
    }
    else if(ncmd == 0x60) //故障波形数据
    {
        analysesFaultWave(barr,nLen);
        return ;
    }
    else if(ncmd == 0x74) //读事件记录
    {
        analysesEnvent(barr,nLen);
        return ;
    }
    else if(ncmd == 0x52) //停止波形命令
    {
        return ;
    }
    else if(ncmd == 0x06||ncmd == 0x86) //写命令 06
    {
        analyses06(barr,nLen,ncmd);
        return ;
    }
    else if(ncmd == 0x03) //读命令 06
    {

        if(nLen<10)
            return;
        if(nWriteParaSta == II_PARAWRITE_STA)  //写完数据后读写的状态值
        {
            mutex.lock();
            analyses03WriteSta(barr,nLen);
            nWriteParaSta = 0;
            mutex.unlock();
        }
        else if(nSysPara == II_SYSPARA)
        {
            mutex.lock();
            analyses03Watch(barr,nLen,m_pSysPara);
            emit sentstring(QString("监视表：rec=%1 ").arg(m_pSysPara->listPara.at(0)->sUUID));
            m_pSysPara = nullptr;
            nSysPacket++;
            if(nSysPacket>= g_sysPacketConvx.count())
            {
                //当前被读数据包号 大于包数 认为数已经读结束。
                nSysPara = 0;
                nSysPacket = 0;
                m_tTimeSysPara = QTime::currentTime();
            }
            mutex.unlock();
        }
        else
            analyses03(barr,nLen);
        return ;
    }

}




TTianSockets::~TTianSockets()
{
    tm.stop();
    emit disconnectsoc();
    if (m_socket)
    {
        m_socket->abort();
        m_socket->disconnectFromHost();
        m_socket->deleteLater();
        m_socket = nullptr;
    }
    if (m_thread)
    {
        m_thread->quit();
        m_thread->wait(2000);
        m_thread->deleteLater();
        m_thread = nullptr;
    }
}

bool TTianSockets::ReadWatchCmd()
{
    if(g_sysSpy.count()>0)
    {
        int tlen = m_tTimeSysPara.secsTo(QTime::currentTime());
        bool bflag = false;
        if(tlen> 5)
        {
            mutex.lock();

            nSysPara = II_SYSPARA;

            if(m_pSysPara)
            {
                //死锁设计    m_pSysPara 在读完成后置nullptr 反之认为没有读取失败处理 直到所有系统包数据读完
                nSysPacket++;
            }
            if(nSysPacket>= g_sysPacketConvx.count())
            {
                //当前被读数据包号 大于包数 认为数已经读结束。
                nSysPara = 0;
                nSysPacket = -1;
                m_tTimeSysPara = QTime::currentTime();
                bflag = false;
            }
            else
            {
                m_pSysPara = g_sysPacketConvx.at(nSysPacket);
                emit sentstring(QString("读取系统状态参数 .....[%1] packet[%2]  [%3]").arg(g_sysPacketConvx.count()).arg(nSysPacket).arg(m_pSysPara->listPara.at(0)->sUUID));
                ReadWatch03Cmd(m_pSysPara);
                //nSysPacket ++;
                bflag = true;
            }
             mutex.unlock();
            return bflag;
        }
        else
            return false;
    }

    return false;
}

bool TTianSockets::ReadEnvent()
{
    if(m_bEvent)
    {
        /*
         *一个包读取命令
       int nStart  = m_nStart;       
       //m_nlastRecord
       int nRecord = m_nRecord;
       emit enventread(nMBAP++,1,0x74,nStart,nRecord,nEventStep,ACK_EVENTTTIME_CMD);
       */
        //分包读取命令
        if(nEventStep>=3)
        {
            //读包次数大于3次 返回读事件错误信息 停止读取
            m_bEvent = false;
            return false;
        }
        int nStart  = m_nStart;
        int nRead = m_nRecord - m_nStart;
        if(nRead >= EVENT_READ_NUM)
            nRead = EVENT_READ_NUM;

        emit enventread(nMBAP++,1,0x74,nStart,nRead,nEventStep++,ACK_EVENTTTIME_CMD);

       //m_bEvent = false;
       return true;
    }
  return false;
}

void TTianSockets::Read03Cmd()
{

    if(m_pConvX->listPara.count() >0)
    {
        mutex.lock();
        Conv_PARA* pfirst = m_pConvX->listPara.at(0);
        Conv_PARA* plast = m_pConvX->listPara.at(m_pConvX->listPara.count()-1);
        bool ok;
        long n1 = pfirst->nReg.toInt(&ok,16);
        long n2 = plast->nReg.toInt(&ok,16);
        int n3=0;
        switch (plast->VType.toInt()) {
        case 0:  //开关量
            n3 = 1;
            break;
        case 1:  //整形
            n3 = 2;
            break;
        case 2:  //浮点型
            n3 = 2;
            break;
        default:
            n3 = 2;
            break;
        }

        n2 = n2-n1 + n3;
        mutex.unlock();
        emit send(nMBAP++,1,03,n1,n2,ACK_TIME_CMD);
    }
    else
    {
        mutex.lock();
        emit sentstring("["+m_pConvX->name +  "] 无数据项,发送测试数据包.");
        //没有数据包发测试数据包
        emit send(nMBAP++,1,03,0,m_pConvX->listPara.count() * 20,ACK_TIME_CMD);
        mutex.unlock();

    }
}

void TTianSockets::ReadWriteParaSta()
{
    CONVX_W* pw = m_convx_rw.at(0);
    int value =0;
    pw->nMBAP =  nlastMBAP;
    Conv_PARA* pfirst = pw->para;
    bool ok;
    long n1 = pfirst->nReg.toInt(&ok,16);
    long n2 =2;
    switch (pfirst->VType.toInt()) {
    case 0:  //开关量
        n2 = 1;
        break;
    case 1:  //整形
        n2 = 2;
        break;
    case 2:  //浮点型
        n2 = 2;
        break;
    default:
        n2 = 2;
        break;
    }
    pw->nSta++;

    if(pw->nSta > MAX_WRITE_CNT)
    {
        emit glb_Message(QString("写参数超过最大次数，写失败 ！").arg(pw->para->sUUID).arg(pw->para->VName),"提示信息",1,1);
        m_convx_rw.pop_front();
        return ;
    }    
    emit send(nMBAP++,1,03,n1,n2,ACK_TIME_CMD);    
    emit sentstring(QString("读被写参数[%1]  [%2]").arg(pfirst->sUUID).arg(pfirst->VName));
    nWriteParaSta = II_PARAWRITE_STA;
}

void TTianSockets::ReadWatch03Cmd(CONVX *pconvx)
{
    if(!pconvx)
        return;

    if(pconvx->listPara.count() >0)
    {
        Conv_PARA* pfirst = pconvx->listPara.at(0);
        Conv_PARA* plast = pconvx->listPara.at(pconvx->listPara.count()-1);
        bool ok;
        long n1 = pfirst->nReg.toInt(&ok,16);
        long n2 = plast->nReg.toInt(&ok,16);
        int n3=0;
        switch (plast->VType.toInt()) {
        case 0:  //开关量
            n3 = 1;
            break;
        case 1:  //整形
            n3 = 2;
            break;
        case 2:  //浮点型
            n3 = 2;
            break;
        default:
            n3 = 2;
            break;
        }

        n2 = n2-n1 + n3;
        emit send(nMBAP++,1,03,n1,n2,ACK_TIME_CMD);
    }

}
void TTianSockets::Write06Cmd()
{
    CONVX_W* pw = m_convx_w.at(0);
    int value =0;
    pw->nMBAP =  nlastMBAP;
    bool ok;
    long n1 = pw->para->nReg.toInt(&ok,16);
    int n2 = 2;
    int vtype = pw->para->VType.toInt();
    if(vtype==0)
    {
      value =  pw->sValue.toInt(&ok,16);
    }
    else if(vtype==1)
    {
      value =  pw->sValue.toInt(&ok,10);
    }
    else if(vtype==2)
    {
        int nbit = pw->para->Bit.toInt();
        double fv = pw->sValue.toDouble();
        fv *= qPow(10,nbit);
        value = fv;
    }
    m_convx_w.at(0)->nCNT++;
    if(m_convx_w.at(0)->nCNT == 1)
    {
        m_convx_rw.push_back(m_convx_w.at(0));
    }
    emit write1(nMBAP++,1,06,n1,n2,value,ACK_TIME_CMD);
}

CONVX* TTianSockets::getFirstConvx()
{
     return g_convx.at(0)->ConvX.at(0);
}

void TTianSockets::sent()
{
   if (m_ReadCNT==0)
        m_ReadCNT++;
    else if(m_ReadCNT < 10)
    {
        m_ReadCNT++;
        return;
    }
    else
        m_ReadCNT = 1;

    nlastMBAP = nMBAP;
    if(!m_pConvX)
    {
        //无默认读命令时 读第一组
        m_pConvX = getFirstConvx();
        return;
    }
    //写命令包
    if(m_convx_w.count())
        return Write06Cmd();
    //写反馈数据包
    if(m_convx_rw.count())
    {
        return ReadWriteParaSta();
    }

    //优先读取波形数据包
    if(READ_WAVE_FIRST)
    {
        if(WriteWaveCmd())
            return;
    }

    //监视参数
    if(ReadWatchCmd())
        return;
    if(READ_WAVE_FIRST == 0)
    {
        //波形数据包
        if(WriteWaveCmd())
            return;
    }
    if(ReadFualtWave())
        return;
    if(ReadEnvent())
        return;
    //读当前列表
    Read03Cmd();


}

void TTianSockets::SetWaveCmd(QString sValue, int state, int tspan)
{
   nWaveSta = state;

   emit sentstring("SetWaveCmd(QString sValue, int state)");
}

void TTianSockets::SetFaultWaves(QString sValue, int state, int tspan, int channel)
{
    nFaultCnt = 0;
    if(state == II_FAULTWAVE_STAT)
    {
        nFaultWaveSta = state;
        emit sentstring(sValue + " 命令");
        nFaultWaveSta = II_FAULTWAVE_STAT;
        nFaultStep = 0;
        nFaultChannel = channel;
        m_pfaultwave = new FW_POINT();
    }
    else
    {
        nFaultWaveSta = state;
        emit sentstring(sValue + " 命令");
        nFaultWaveSta = II_WAVE_NULL;
        nFaultStep =  0;
        nFaultChannel = 0;
        if(m_pfaultwave)
            delete m_pfaultwave;
        m_pfaultwave = nullptr;
    }
}

void TTianSockets::SetEnventRead(int nStart, int nRecord, int tspan)
{
    m_nStart=nStart;
    m_nRecord=nRecord;
    m_bEvent=true;

    //emit enventread(nMBAP,1,0x74,nStart,nRecord,nEventStep,ACK_EVENTTTIME_CMD);
}


bool TTianSockets::ReadFualtWave()
{
    if(nFaultWaveSta == II_FAULTWAVE_STAT)
    {
        nFaultCnt++;
        if(nFaultCnt > II_FAULTWAVE_CNT)
        {
            nFaultCnt = 0;
            nFaultWaveSta = II_WAVE_NULL;
            return false;
        }

        int nlen = FAULTWAVE_PACKET_MAX; //0xC8
        //nFaultChannel = 1;  第X条故障曲线
        emit faultwavestate(nMBAP,1,0x60,nFaultChannel,nlen,nEventSta,ACK_FAULTTIME_CMD);
        emit sentstring("正在读故障波形");

        return true;
    }

    return false;
}

bool TTianSockets::WriteWaveCmd()
{

    int n1=0,n2=0;
    //波形设置
    int nWaves = 0;
    int npoint = ACK_WAVE_POINT;

    QString mregs[12]={""};
    QStringList str;
    if(nWaveSta == II_WAVE_SET)
    {
        for(int i=0;i<MAX_WAVE_NUM;i++)
        {
            wpt[i].clear();
            m_pWave[i] = nullptr;
            if(m_plotpara[i].pPara)
            {
                m_pWave[nWaves] = &m_plotpara[i];
                mregs[nWaves] = m_pWave[nWaves]->pPara->nReg;
                str.push_back(m_pWave[nWaves]->pPara->nReg);
                nWaves++;

            }

        }
        m_nWaveNum = nWaves;
        int n1 = 0; int n2 = 0;
        //emit waveset(nMBAP++,1,0x50,n1,n2,0);
        emit waveset2(nMBAP++,1,0x50,str,nWaves,npoint,ACK_TIME_CMD);
        nWaveSta = II_WAVE_READ;
        return true;
    }
    else if(nWaveSta == II_WAVE_READ) //波形数据
    {
        //nWaveSta = II_WAVE_READ;
        int n1 = 0; int n2 = 0;
        for(int i=0;i<MAX_WAVE_NUM;i++)
        {
            if(m_pWave[i])
            {
                str.push_back(m_pWave[i]->pPara->nReg);
                nWaves++;
            }
        }
        //波形点数 ACK_WAVE_POINT
        //读波形反馈等待时间 ACK_TIME_WAVE
        emit waveread2(nMBAP++,1,0x51,str,nWaves,ACK_WAVE_POINT,ACK_TIME_WAVE);
        return true;
    }
    else if(nWaveSta == II_WAVE_STOP) //波形停止
    {
        emit wavestop(nMBAP++,1,0x52,n1,n2,0,ACK_TIME_CMD);
        nWaveSta = II_WAVE_NULL;
        return true;
    }
    return false;
}

void TTianSockets::SetConvX(CONVX  *pconvx)
{
    mutex.lock();
    m_pConvX = pconvx;

    emit sentstring("SetConvX(CONVX  *pconvx)");

    if(pconvx->listPara.count()>0)
    {
        emit sentstring(pconvx->listPara.at(0)->VName);
        emit sentstring(pconvx->listPara.at(pconvx->listPara.count()-1)->VName);
    }
    mutex.unlock();

}

void TTianSockets::WriteParaValue(Conv_PARA *vpara, QString sValue)
{
    CONVX_W * p_w = new CONVX_W();
    p_w->para = vpara;
    p_w->sValue = sValue;
    p_w->nMBAP = -1;
    p_w->nCNT = 0;
    p_w->nSta = 0;
    m_convx_w.push_back(p_w);

    emit sentstring("WriteParaValue. "+sValue + "hash count = "+ QString().sprintf("%d",m_convx_w.count()));
}

bool TTianSockets::ParseValue(Conv_PARA *vpara,double& fv,int& nv,shht sht)
{

    if(!vpara)
        return false;
    shht vt;
    vt = sht;

    int nbit = vpara->Bit.toInt();
    nbit *= (-1);
    switch (vpara->VType.toInt())
    {
    case 0:  //开关量
        nv = vt.unshort_v;
        fv = nv;
        break;
    case 1: //整形
        nv = vt.short_v;
        fv = nv;
        break;
    case 2: //浮点型
        nv = vt.short_v;
        fv = vt.short_v;
        fv *= qPow(10,nbit);
        break;
    default:
        fv = 0.00f;
        nv = 0.;
        break;
    }

    return true;

}

bool TTianSockets::analysesFaultWave(const QByteArray &barr,int len )
{
     if(m_pfaultwave)
    {
        FW_POINT faultpoint;
        unsigned char* buf =  (unsigned char*)barr.data();
        int s0 = 8;
        int nPacket = buf[11];
        int nlen = buf[9] * 256 + buf[10];

        int offset = 11;
        memcpy((void*)(&m_pfaultwave->head),buf+offset,sizeof(m_pfaultwave->head));
        //qDebug()<<"\nfault wave:"<<m_pfaultwave->head.year + 2000<<m_pfaultwave->head.month<<m_pfaultwave->head.day<<m_pfaultwave->head.hour<<m_pfaultwave->head.minute<<m_pfaultwave->head.second;

        short s1;
        for(int k=0;k<6;k++)
        {
            s1 = m_pfaultwave->head.code[k];
            m_pfaultwave->head.code[k] = ((s1 & 0xFF00) >> 8)  + ((s1 & 0xFF) << 8);
        }
        offset = offset + sizeof(m_pfaultwave->head);

        FW_1 fw1;
        int index ;
        short sv;
        for(int i=0;i<nlen;i++)
        {
            index = buf[offset] * 256 + buf[offset+1];
            fw1.index = index-1;
            for(int j=0;j<MAX_FAULTWAVE_PLOT;j++)
            {
               sv = buf[offset+j*2 + 2] * 256 + buf[offset+j*2 + 3];
               fw1.shval[j] =  sv;
            }
            if(fw1.index < MAX_FAULWAVE_NUM && fw1.index>=0)
            {
               m_pfaultwave->faultpv[fw1.index].fw_ch = fw1;
            }
           qDebug()<<"fFW_1 fw1=>:"<<fw1.index<<fw1.shval[0]<<fw1.shval[1]<<fw1.shval[2]<<"offset:"<<offset;
           offset += sizeof(fw1);
        }

    }
     nMBAP++;
     nFaultStep++;
    if(nFaultStep>=FAULTWAVE_PACKET_ALLSTEP )
    {
        m_FaultWaveList.push_back(m_pfaultwave);
        nFaultWaveSta = II_WAVE_NULL;
        nFaultStep =  0;
        emit signsFaultWavesEnd(0);
        emit signsCommitytspan(TIME_CMD_SPAN);
        m_pfaultwave = nullptr;
    }
}

bool TTianSockets::analysesEnvent(const QByteArray &barr, int len)
{
    /*
    3 事件记录
    1）读取命令：命令码 0X74
    发送：同步码(2byte) TCP协议码(00 00) TCP数据byte长度(2byte) 设备地址(01) 命令码(74) 最近事件条数(2byte) 起始地址(2byte)
    00 01 00 00 00 06 01 74 00 01 00 00
    返回数据(设置成功)：
    返回：同步码(2byte) TCP协议码(00 00) TCP数据byte长度(2byte) 设备地址(01) 命令码(74) 最近事件条数(2byte) 起始地址(2byte) 当前记录总数(2byte)
    00 01 00 00 00 08 01 74 00 01 00 00 01 00
    00 01类型(1byte)，时间(6byte)，代码(2byte),
    00 02类型(1byte)，时间(6byte)，代码(2byte),
    00 03类型(1byte)，时间(6byte)，代码(2byte),……

    00 01 00 00 00 06 01 74 00 0F 00 00

    00 01 00 00 00 08 01 74 00 0F 00 00 00 0F
    03 16 0A 1B 0A 31 1A 00 C6 00 0F
    03 16 0A 1B 0A 31 1A 00 C4 00 0E
    01 16 0A 1B 0A 31 05 00 00 00 0D
    03 16 0A 1B 0A 31 05 00 C2 00 0C
     */
    //数据开始位置

    unsigned char* ch = (unsigned char* )barr.data();

    if(ch[7] != 0x74)  //判断是不是事件记录
        return false;
    int nLen = ch[4] * 256 + ch[5];
    if(nLen !=  len-6)
    {
        emit sentstring(QString("事件数据包长度异常[%1]!=[%2]").arg(nLen).arg(len-6));
        return false;
    }

    int qusetrow = ch[8] * 256 + ch[9];
    int nstart = ch[10] * 256 + ch[11];    
    int ackrow = ch[12] * 256 + ch[13];
    int ntotal = ch[14] * 256 + ch[15];

    QString info = QString("A:接收数据包长度：%1 事件记录->开始[%2],请求[%3]条,返回[%4],总记录[%4]").arg(len).arg(nstart).arg(qusetrow).arg(ackrow).arg(ntotal);
    emit sentstring(info);
    //事件计数器清零
     nEventStep = 0;


    unsigned char* ch2 = ch+ 16;

    EV_D1 ev1;
    QList<EV_D1> Var1 ;
    int nv = sizeof(EV_D1);
    unsigned short sh1;
    for(int i=0;i<ackrow;i++)
    {
        memcpy(&ev1,ch2+i*(sizeof(EV_D1)),sizeof(EV_D1));

        sh1 = ev1.ev_id;
        ev1.ev_id =  ((sh1 >> 8) & 0xFF) + ((sh1 & 0xFF) << 8);
        sh1 = ev1.ev_index;
        ev1.ev_index =  ((sh1 >> 8) & 0xFF) + ((sh1 & 0xFF) << 8);

        Var1.push_back(ev1);
    }
    emit sig_EventData(Var1,nstart,ackrow);
    m_nStart = m_nStart+ ackrow;
    //判断全部事件是否完成
    if(m_nStart>=m_nRecord || m_nStart>= ntotal) //m_nRecord 需要读包数量
    {
        m_bEvent = false;
        m_nStart = 0;
        m_nRecord = 0;
        //保存故障消息
        emit EventSave();
    }

    return true;
}

bool TTianSockets::analysesWave(const QByteArray &barr,int len )
{
    /*
    2）读波形命令包 命令码 0X51
    发送：同步码(2byte) TCP协议码(00 00) TCP数据byte长度(2byte) 设备地址(01) 命令码(51) 单通道数据word长度(2byte) 通道数量(1byte≤12)
    00 01 00 00 00 05 01 51 03 E8 06
    返回：同步码(2byte) TCP协议码(00 00) TCP数据byte长度(2byte) 设备地址(01) 命令码(51) 实际单通道数据word长度(2byte)  通道数量(1byte≤12)
    00 01             00 00           00 11                01          51        03 E8                      06
    第1ms (00 01)[通道地址1 数据 通道地址2 数据 通道3数据…通道6数据] 第2ms(00 02)[通道地址1 数据 通道地址2 数据 通道3数据…通道6数据]…第n ms数据(03 E8)[通道地址1 数据 通道地址2 数据 通道3数据…通道6数据]
    00 01 09 00 09 01 09 02 09 03 09 04 09 05
    00 02 09 00 09 01 09 02 09 03 09 04 09 05…
    返回数据(不成功)：
    返回：同步码(2byte) TCP协议码(00 00) TCP数据byte长度(2byte) 设备地址(01) 命令码(71+0x80) 故障码(1byte)
     */
    //数据开始位置

    shht vt;
    int s0 = 8;
    //数据总长度
    //实际单通道点数 返回位置8 9
    vt.char_v[0] =  barr[s0+1];
    vt.char_v[1] =  barr[s0];
    int dlen = vt.unshort_v;
    //通道数量
    int nchan = barr[s0+2];   //第10个返回位置
    int s2 = 8;
    int s3 = 0;
    W_POINT* pt = new W_POINT();;
    Conv_PARA* para = nullptr;
    double fv;
    int nv;

    QVector<float> Var1,Var2;

   int cva = len - 8 - 2;
   cva = cva/((nchan+1) *2) ;

   long nRet = s0+2 +   dlen * (nchan+1) * 2 ;

   long nRet2 = s0+2  +   cva * (nchan+1) * 2 ;
   QString info = QString("A:接收数据包长度：%1 [%6][%7]  通道数:(%2+1) * 波形数数:%3 * 2 + %4 + 4  = %5  ").arg(len).arg(nchan).arg(dlen).arg(s0).arg(nRet).arg(cva).arg(nRet2);
   emit sentstring(info);

   QString info1 = QString().sprintf("波形数数:%02X  - 通道数:%02X",vt.unshort_v,nchan);
   emit sentstring(info1);

   dlen = cva;

    for(int i=0;i<dlen;i++)
    {
        //时间
        s2 = s0 + 3 + i * (nchan +1 ) * 2;
        vt.char_v[0] =  barr[s2+1];
        vt.char_v[1] =  barr[s2];

        //vt.char_v[0] =  barr[s2];
        //vt.char_v[1] =  barr[s2+1];
        int ntime = vt.unshort_v;
        s2 += 2;

        if(len<= s2)
        {
            //emit sentstring("数据包异常. (analysesWave)");
            //break;
        }

        Var1.push_back(ntime);
        for(int j=0;j<nchan;j++)
        {
            //通道地址
            s3 = s2 + j * 2;
            if(len<= s3)
            {
                //emit sentstring("数据包异常. (analysesWave)");
                //break;
            }
            //通道值
            //pt = new W_POINT();
            pt->nChan = i;
            pt->time = ntime;
            pt->nChan = j;
            pt->value.char_v[0] = barr[s3+1];
            pt->value.char_v[1] = barr[s3];
            //pt->value.char_v[0] = barr[s3];
            //pt->value.char_v[1] = barr[s3+1];

            vt.char_v[0] =  barr[s3+1];
            vt.char_v[1] =  barr[s3];

            //vt.char_v[0] =  barr[s3];
            //vt.char_v[1] =  barr[s3+1];

            para = m_pWave[j]->pPara;
            fv = 0.0f;
            nv = 0;
            fv = vt.short_v;
            nv = fv;
            ParseValue(para,fv,nv,vt);
            Var2.push_back(fv);

            //wpt[j].push_back(pt);
        }
    }

    QVariant dataVar1,dataVar2;
    dataVar1.setValue(Var1);
    dataVar2.setValue(Var2);

    emit sig_WaveData(dataVar1,dataVar2,nchan,dlen);

    delete pt;
    pt = nullptr;
    return true;
}


void TTianSockets::slot_connected()
{
   emit connected();
    g_sysuser->ComunixState = "已连接";
    g_sysuser->nRunState = 1;
}

void TTianSockets::slot_disconnected()
{
   emit disconnected();
    g_sysuser->ComunixState = "连接断开";
    g_sysuser->nRunState = 0;
}


/*
void TTianSockets::WriteConvXPara(Conv_PARA *pconvx, QString svalue)
{
    CONVX_W * p_w = new CONVX_W();
    p_w->para = pconvx;
    p_w->sValue = svalue;
    m_convx_w.push_back(p_w);

    emit sentstring("WriteConvXPara.1"+svalue);

}*/

