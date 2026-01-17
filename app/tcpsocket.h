#ifndef TCPSOCKET_H
#define TCPSOCKET_H

#include <QTcpSocket>
#include <QTime>
#include "para.h"
#include <QMetaType>
#include <QVariant>

//Q_DECLARE_METATYPE(QVector<float>);


class TcpSocket : public QTcpSocket
{
    Q_OBJECT
public:
    explicit TcpSocket(QObject *parent = 0);

signals:
    void sentdata(const QString & str);
    void qusetdata(const QString & str);
    void receivedata(const QString & str);
    void receivedata2(const QString & str,const QByteArray  & barr,int xMBAP);
    void senterro(const QString & erro);

public slots:
    void cth(const QString &host, int port);
    void sent();

    void ReadError(QAbstractSocket::SocketError);
    void send(long nMBAP,int nAddr,int ncmd,int nreg,int nlen1, int nWaite);
    void write1(long nMBAP, int nAddr, int ncmd, int nreg, int nlen1,int value, int nWaite);

    void waveset2(long nMBAP, int nAddr, int ncmd, QStringList str, int nwave, int nPoint, int nWaite);
    void waveread2(long nMBAP, int nAddr, int ncmd, QStringList str, int nwaves, int nPoint, int nWaite);
    void wavestop(long nMBAP, int nAddr, int ncmd, int nreg, int nlen1, int value, int nWaite);
    void faultwaveset(long nMBAP, int nAddr, int ncmd, QStringList str, int nwave, int nPoint, int nWaite);
    void faultwavestate(long nMBAP, int nAddr, int ncmd, int nfaultwave, int nPoint, int npacket, int nWaite);
    //事件信息
    void enventread(long nMBAP,int nAddr,int ncmd,int nstart,int nrecord,int nStep,int nWaite);

protected:
    //QTime tm;

    int ncount=0;
    int nxMBAP=0;
    int nWaittime = 50;

};

#endif // TCPSOCKET_H
