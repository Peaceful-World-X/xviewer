#ifndef TTIANSOCKETS_H
#define TTIANSOCKETS_H

#include <QObject>
#include <QtNetwork>
#include "tcpsocket.h"
#include "para.h"

class TTianSockets : public QObject
{
    Q_OBJECT
public:
    explicit TTianSockets(QObject *parent = 0);
    ~TTianSockets();

signals:
    //void sent();
    void connectsocket(const QString & ip, int port);
    void sentstring(const QString & str);
    void senterro(const QString & erro);
    void waveStateSignal(int nstate);
    void connected();
    void disconnected();
    void disconnectsoc();
    void send(long nMBAP,int nAddr,int ncmd,int nreg,int nlen1,int nWaite);
    void write1(long nMBAP,int nAddr,int ncmd,int nreg,int nlen1,int value,int nWaite);

    void waveread2(long nMBAP,int nAddr,int ncmd,QStringList str,int nwave,int npoint,int nWaite);
    void waveset2(long nMBAP,int nAddr,int ncmd,QStringList str,int nwave,int npoint,int nWaite);
    void wavestop(long nMBAP,int nAddr,int ncmd,int nreg,int nlen1,int value,int nWaite);

    void sig_WaveData(QVariant vx,QVariant vy,int nwave,int npoint);  //波形数量   单条波形点数
    void sig_EventData(QList<EV_D1> list,int nstart,int nrows);      //记录数据

    void ReadFaultWaves(QString sValue, int state);
    void faultwaveset(long nMBAP,int nAddr,int ncmd,QStringList str,int nwave,int nPoint,int nWaite);
    void faultwavestate(long nMBAP,int nAddr,int ncmd,int nfaultwave,int nPoint,int npacket,int nWaite);
    //修改读命令周期
    void signsCommitytspan(int tspan);
    //读命令周期
    void signsFaultWavesEnd(int state);
    //事件读取
    void enventread(long nMBAP,int nAddr,int ncmd,int nstart,int nrecord,int nStep,int nWaite);
    void EventSave();
    void glb_Message(QString oprater, QString sdev, int nstate, int nbutton);
public slots:
    void sent();
    void SetConvX(CONVX *pconvx);    
    void receivedata(const QString & str);
    void qusetdata(const QString & str);
    void receivedata2(const QString & str,const QByteArray & barr,int xMBAP);
    void WriteParaValue(Conv_PARA *vpara, QString sValue);
    void SetWaveCmd(QString sValue,int state,int tspan);
    void SetFaultWaves(QString sValue, int state, int tspan,int channel);
    void SetEnventRead(int nStart, int nRecord, int tspan); //读取事件记录
    void slot_connected();
    void slot_disconnected();

private:

    QTimer tm;
    QThread* m_thread = nullptr;
    TcpSocket* m_socket = nullptr;
    long nMBAP = 0;
    long nlastMBAP = 0;
    int nWaveSta = 0;
    int nEventSta = 0;
    int nFaultWaveSta = 0;
    int nFaultCnt = 0;
    int nFaultStep = 0;

    int nWriteParaSta = 0;
    int nSysPara = 0;
    int nSysPacket = 0;
    int nSysMaxPacket = 3;
    int nFaultChannel =0;
    int m_ReadCNT =0;  //通讯延时计数器

    int m_nStart=0;
    int m_nRecord=0;
    int nEventStep = 0;   //读数计数器
    bool m_bEvent=false;

    CONVX* m_pConvX = nullptr;
    CONVX* m_pSysPara = nullptr;
    QTime  m_tTimeSysPara ;
    QList<CONVX_W*> m_convx_w;
    QList<CONVX_W*> m_convx_rw;
    FW_POINT* m_pfaultwave = nullptr;
    int m_nWaveNum=0;                  //读波形总数量

    QMutex mutex;
public:
    void Write06Cmd();
    bool WriteWaveCmd();
    void Read03Cmd();
    void ReadWriteParaSta();
    bool ReadWatchCmd();
    bool ReadFualtWave();
    bool ReadEnvent();
    void ReadWatch03Cmd(CONVX *pconvx);
    bool analysesWave(const QByteArray &barr, int len);
    bool analyses06(const QByteArray &barr, int len, int cmd);
    bool analyses03(const QByteArray &barr, int len);
    bool analyses03Watch(const QByteArray &barr, int len,CONVX *pconvx);
    bool analyses03WriteSta(const QByteArray &barr, int len);
    bool analysesEnvent(const QByteArray &barr, int len);
    bool analysesFaultWave(const QByteArray &barr, int len);    
    bool ParseValue(Conv_PARA *vpara, double &fv, int &nv, shht sht);
    CONVX *getFirstConvx();
};

#endif // TTIANSOCKETS_H
