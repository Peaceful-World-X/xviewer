#include "tcpsocket.h"
#include <QUuid>
#include <QDebug>
#include <QTime>
#include <QEventLoop>
#include <QCoreApplication>



TcpSocket::TcpSocket(QObject *parent) :
    QTcpSocket(parent)
{
    connect(this,SIGNAL(error(QAbstractSocket::SocketError)),this,SLOT(ReadError(QAbstractSocket::SocketError)));

    /*
    connect(this,&TcpSocket::readyRead,[&](){QString str(QString::number(this->peerPort())); str += " recv: ";
    str += this->readAll().toHex(); emit this->sentdata(str);});
    */
    /*
    connect(this,&TcpSocket::readyRead,[&](){QString str("C->S: ");
        str += this->readAll().toHex(); emit this->receivedata(str);});
    */

    /*
    connect(this,&TcpSocket::readyRead,[&](){QString str("");
        str += this->readAll().toHex(); emit this->receivedata(str);});
        */
    connect(this,&TcpSocket::readyRead,[&](){QString str("");QByteArray barr;

        int msec = nWaittime;
        QTime dieTime = QTime::currentTime().addMSecs(msec);
        while( QTime::currentTime() < dieTime )
            QCoreApplication::processEvents(QEventLoop::AllEvents, msec);

        barr = this->readAll();
        str += barr.toHex(); emit this->receivedata2(str,barr,nxMBAP);});
}

void TcpSocket::cth(const QString &host, int port)
{
    this->connectToHost(host,port);
    this->waitForConnected(5000);
}

void TcpSocket::sent()
{
    if (this->state() == QAbstractSocket::ConnectedState)
    {
        unsigned char MBAP[6] = {0x00,0x00,0x00,0x00,0x06,0x01};
        unsigned char quest[6] ={0x00};

        if(ncount> 10000)
            ncount = 0;
        ncount ++;

        MBAP[0] = ncount & 0xFF;
        MBAP[1] = (ncount >> 8) & 0xFF;
        MBAP[2] = (ncount >> 16) & 0xFF;
        MBAP[3] = (ncount >> 24) & 0xFF;

        int nlen = 0;
        //地址
        quest[nlen++] = 0x01;
        //命令码
        quest[nlen++] = 0x03;
        //寄存器地址
        quest[nlen++] = 0x00;
        quest[nlen++] = 0x00;
        //数据长度
        quest[nlen++] = 0x00;
        quest[nlen++] = 0xF0;


        QByteArray arr;
        for(int i=0;i<6;i++)
            arr.push_back(MBAP[i]);
        for(int i=0;i<nlen;i++)
            arr.push_back(quest[i]);

        emit this->qusetdata("S->C: "+arr.toHex());
        this->write(arr,arr.length());
        //tm.start();
    }
}


void TcpSocket::send(long nMBAP, int nAddr, int ncmd, int nreg, int nlen1, int nWaite)
{
    if (this->state() == QAbstractSocket::ConnectedState)
    {

        nWaittime = nWaite;
        //00 10 00 00 00 06
        //00 10 00 00 00 06 01 03 00 00 00 02

        unsigned char MBAP[6] = {0x00,0x00,0x00,0x00,0x00,0x06};
        unsigned char quest[6] ={0x00};

        MBAP[1] = nMBAP & 0xFF;
        MBAP[0] = (nMBAP >> 8) & 0xFF;
        MBAP[2] = 0x00;
        MBAP[3] = 0x00;


        /*
        MBAP[3] = nMBAP & 0xFF;
        MBAP[2] = (nMBAP >> 8) & 0xFF;
        MBAP[1] = (nMBAP >> 16) & 0xFF;
        MBAP[0] = (nMBAP >> 24) & 0xFF;
        */

        int nlen = 0;
        //地址
        quest[nlen++] = nAddr &0xff;
        //命令码
        quest[nlen++] = ncmd &0xff;
        //寄存器地址
        quest[nlen++] = (nreg >> 8) &0xFF;
        quest[nlen++] = nreg &0xFF;

        //数据长度
        quest[nlen++] = (nlen1 >> 8) &0xFF;
        quest[nlen++] = nlen1 &0xFF;



        QByteArray arr;
        for(int i=0;i<6;i++)
            arr.push_back(MBAP[i]);
        for(int i=0;i<nlen;i++)
            arr.push_back(quest[i]);

        emit this->qusetdata("C->S: "+arr.toHex());
        this->write(arr,arr.length());

        //qDebug()<<"cmd:  "<<arr.toHex();
        //tm.start();
        nxMBAP = nMBAP;
    }
}

void TcpSocket::faultwavestate(long nMBAP,int nAddr,int ncmd,int nfaultwave,int nPoint,int npacket,int nWaite)
{
     qDebug()<<"void TcpSocket::faultwavestate(start)";
    if (this->state() == QAbstractSocket::ConnectedState)
    {

        qDebug()<<"void TcpSocket::faultwavestate(start)";
        nWaittime = nWaite;
        //00 01 00 00 00 06
        //00 01 00 00 00 11 01 50 00 10 06 09 00 09 01 09 02 09 03 09 04 09 05
        unsigned char MBAP[6] = {0x00,0x00,0x00,0x00,0x00,0x11};
        unsigned char quest[20] ={0x00};

        MBAP[0] = (nMBAP >> 8) & 0xFF;
        MBAP[1] = nMBAP & 0xFF;
        MBAP[2] = 0x00;
        MBAP[3] = 0x00;
        MBAP[4] = 0x00;
        MBAP[5] = 0x11;

        //ncmd = 0x60;
        int nlen = 0;
        //地址
        quest[nlen++] = nAddr &0xff;
        //命令码
        quest[nlen++] = ncmd &0xff;
        //故障波形数量
        int nwavle= nfaultwave;
        quest[nlen++] = nwavle &0xFF;
        //故障波形点数
        quest[nlen++] = (nPoint>>8) &0xFF;
        quest[nlen++] = nPoint &0xFF;
        //包号
#if FAULWAVE_ASC_PACKECT
        quest[nlen++] = npacket &0xFF;
#endif
        //数据长度
        MBAP[5] = nlen;


        QByteArray arr;
        for(int i=0;i<6;i++)
            arr.push_back(MBAP[i]);
        for(int i=0;i<nlen;i++)
            arr.push_back(quest[i]);

        emit this->qusetdata("C->S: [faultWave state] "+arr.toHex());
        this->write(arr,arr.length());

        nxMBAP = nMBAP;
        qDebug()<<"void TcpSocket::faultwavestate(end)";
    }
}

void TcpSocket::faultwaveset(long nMBAP,int nAddr,int ncmd,QStringList str,int nwave,int nPoint,int nWaite)
{
    if (this->state() == QAbstractSocket::ConnectedState)
    {
        nWaittime = nWaite;
        //00 01 00 00 00 06
        //00 01 00 00 00 11 01 50 00 10 06 09 00 09 01 09 02 09 03 09 04 09 05
        unsigned char MBAP[6] = {0x00,0x00,0x00,0x00,0x00,0x11};
        unsigned char quest[20] ={0x00};

        MBAP[0] = (nMBAP >> 8) & 0xFF;
        MBAP[1] = nMBAP & 0xFF;
        MBAP[2] = 0x00;
        MBAP[3] = 0x00;
        MBAP[4] = 0x00;
        MBAP[5] = 0x11;

        //ncmd = 0x50;
        int nlen = 0;
        //地址
        quest[nlen++] = nAddr &0xff;
        //命令码
        quest[nlen++] = ncmd &0xff;
        //读点数
        int npoint= nPoint;
        quest[nlen++] = (npoint >> 8) &0xFF;
        quest[nlen++] = npoint &0xFF;
        //波形通道数
        int channel = nwave;
        quest[nlen++] = channel &0xFF;
        //6个通道地址
        //unsigned short ch[12]={0x0900,0x0901,0x0902,0x0903,0x0904,0x0905,0x0906,0x0907,0x0908,0x0909,0x090A,0x090B};
        unsigned short ch[12]={0x00};
        bool ok;
        for(int i=0;i<channel;i++)
        {
            ch[i] = str.at(i).toInt(&ok,16);
        }
        for(int i=0;i<channel;i++)
        {
            //示波器通道地址
            quest[nlen++] = (ch[i] >> 8) &0xFF;
            quest[nlen++] = ch[i] &0xFF;

        }
        //数据长度
        MBAP[5] = 5 + channel*2;


        QByteArray arr;
        for(int i=0;i<6;i++)
            arr.push_back(MBAP[i]);
        for(int i=0;i<nlen;i++)
            arr.push_back(quest[i]);

        emit this->qusetdata("C->S: [Wave SET] "+arr.toHex());
        this->write(arr,arr.length());

        nxMBAP = nMBAP;
    }
}

void TcpSocket::waveset2(long nMBAP,int nAddr,int ncmd,QStringList str,int nwave,int nPoint,int nWaite)
{
    if (this->state() == QAbstractSocket::ConnectedState)
    {
        nWaittime = nWaite;
        //00 01 00 00 00 06
        //00 01 00 00 00 11 01 50 00 10 06 09 00 09 01 09 02 09 03 09 04 09 05
        unsigned char MBAP[6] = {0x00,0x00,0x00,0x00,0x00,0x11};
        unsigned char quest[20] ={0x00};

        MBAP[0] = (nMBAP >> 8) & 0xFF;
        MBAP[1] = nMBAP & 0xFF;
        MBAP[2] = 0x00;
        MBAP[3] = 0x00;
        MBAP[4] = 0x00;
        MBAP[5] = 0x11;

        //ncmd = 0x50;
        int nlen = 0;
        //地址
        quest[nlen++] = nAddr &0xff;
        //命令码
        quest[nlen++] = ncmd &0xff;
        //读点数
        int npoint= nPoint;
        quest[nlen++] = (npoint >> 8) &0xFF;
        quest[nlen++] = npoint &0xFF;
        //波形通道数
        int channel = nwave;
        quest[nlen++] = channel &0xFF;
        //6个通道地址
        //unsigned short ch[12]={0x0900,0x0901,0x0902,0x0903,0x0904,0x0905,0x0906,0x0907,0x0908,0x0909,0x090A,0x090B};
        unsigned short ch[12]={0x00};
        bool ok;
        for(int i=0;i<channel;i++)
        {
            ch[i] = str.at(i).toInt(&ok,16);
        }
        for(int i=0;i<channel;i++)
        {
            //示波器通道地址
            quest[nlen++] = (ch[i] >> 8) &0xFF;
            quest[nlen++] = ch[i] &0xFF;

        }
        //数据长度
        MBAP[5] = 5 + channel*2;


        QByteArray arr;
        for(int i=0;i<6;i++)
            arr.push_back(MBAP[i]);
        for(int i=0;i<nlen;i++)
            arr.push_back(quest[i]);

        emit this->qusetdata("C->S: [Wave SET] "+arr.toHex());
        this->write(arr,arr.length());

        nxMBAP = nMBAP;
    }
}

void TcpSocket::waveread2(long nMBAP,int nAddr,int ncmd,QStringList str,int nwaves,int nPoint, int nWaite)
{
    if (this->state() == QAbstractSocket::ConnectedState)
    {
        nWaittime = nWaite;
        //00 01 00 00 00 06
        //00 01 00 00 00 05 01 51 00 10 06
        unsigned char MBAP[6] = {0x00,0x00,0x00,0x00,0x00,0x11};
        unsigned char quest[20] ={0x00};

        MBAP[0] = (nMBAP >> 8) & 0xFF;
        MBAP[1] = nMBAP & 0xFF;
        MBAP[2] = 0x00;
        MBAP[3] = 0x00;
        MBAP[4] = 0x00;
        MBAP[5] = 0x05;

        //ncmd = 0x51;

        int nlen = 0;
        //地址
        quest[nlen++] = nAddr &0xff;
        //命令码
        quest[nlen++] = ncmd &0xff;
        //读每个通道点数
        //int npoint= 16;
        int npoint= nPoint;
        quest[nlen++] = (npoint >> 8) &0xFF;
        quest[nlen++] = npoint &0xFF;
        //波形通道数
        int channel = nwaves;
        quest[nlen++] = channel &0xFF;

        QByteArray arr;
        for(int i=0;i<6;i++)
            arr.push_back(MBAP[i]);
        for(int i=0;i<nlen;i++)
            arr.push_back(quest[i]);

        emit this->qusetdata("C->S:  [Wave Read] "+arr.toHex());
        this->write(arr,arr.length());

        nxMBAP = nMBAP;
    }
}

void TcpSocket::wavestop(long nMBAP, int nAddr, int ncmd, int nreg, int nlen1, int value, int nWaite)
{
    if (this->state() == QAbstractSocket::ConnectedState)
    {
        nWaittime = nWaite;
        //00 01 00 00 00 06
        //00 01 00 00 00 05 01 52 00 10 06
        unsigned char MBAP[6] = {0x00,0x00,0x00,0x00,0x00,0x11};
        unsigned char quest[6] ={0x00};

        MBAP[0] = (nMBAP >> 8) & 0xFF;
        MBAP[1] = nMBAP & 0xFF;
        MBAP[2] = 0x00;
        MBAP[3] = 0x00;
        MBAP[4] = 0x00;
        MBAP[5] = 0x05;

        ncmd = 0x52;

        int nlen = 0;
        //地址
        quest[nlen++] = nAddr &0xff;
        //命令码
        quest[nlen++] = ncmd &0xff;
        //读每个通道点数
        int npoint= 16;
        quest[nlen++] = (npoint >> 8) &0xFF;
        quest[nlen++] = npoint &0xFF;
        //波形通道数
        int channel = 6;
        quest[nlen++] = channel &0xFF;

        QByteArray arr;
        for(int i=0;i<6;i++)
            arr.push_back(MBAP[i]);
        for(int i=0;i<nlen;i++)
            arr.push_back(quest[i]);

        emit this->qusetdata("C->S:  [Wave stop] "+arr.toHex());
        this->write(arr,arr.length());

        nxMBAP = nMBAP;
    }
}

void TcpSocket::enventread(long nMBAP,int nAddr,int ncmd,int nstart,int nrecord,int nStep,int nWaite)
{

    if (this->state() == QAbstractSocket::ConnectedState)
    {
        nWaittime = nWaite;
        //00 01 00 00 00 06
        //00 01 00 00 00 05 01 51 00 10 06
        unsigned char MBAP[6] = {0x00,0x00,0x00,0x00,0x00,0x11};
        unsigned char quest[20] ={0x00};

        MBAP[0] = (nMBAP >> 8) & 0xFF;
        MBAP[1] = nMBAP & 0xFF;
        MBAP[2] = 0x00;
        MBAP[3] = 0x00;
        MBAP[4] = 0x00;
        MBAP[5] = 0x05;

        int nlen = 0;
        //地址
        quest[nlen++] = nAddr &0xff;
        //命令码
        quest[nlen++] = ncmd &0xff;
        //读记录数
        int channel = nrecord;
        quest[nlen++] = ((nrecord &0xFF00) >> 8);
        quest[nlen++] = nrecord &0xFF;
        //起始事件记录号
        int npoint= nstart;
        quest[nlen++] = (npoint >> 8) &0xFF;
        quest[nlen++] = npoint &0xFF;

        MBAP[4] = ((nlen &0xFF00) >> 8);;
        MBAP[5] = nlen &0xFF;

        QByteArray arr;
        for(int i=0;i<6;i++)
            arr.push_back(MBAP[i]);
        for(int i=0;i<nlen;i++)
            arr.push_back(quest[i]);

        emit this->qusetdata("C->S:  [Envent Read] "+arr.toHex());
        qDebug()<<arr.toHex();

        this->write(arr,arr.length());
        nxMBAP = nMBAP;
    }

}



void TcpSocket::write1(long nMBAP, int nAddr, int ncmd, int nreg, int nlen1, int value, int nWaite)
{
    if (this->state() == QAbstractSocket::ConnectedState)
    {
        nWaittime = nWaite;

        unsigned char MBAP[6] = {0x00,0x00,0x00,0x00,0x00,0x06};
        unsigned char quest[6] ={0x00};

        MBAP[1] = nMBAP & 0xFF;
        MBAP[0] = (nMBAP >> 8) & 0xFF;
        MBAP[2] = 0x00;
        MBAP[3] = 0x00;

        int nlen = 0;
        //地址
        quest[nlen++] = nAddr &0xff;
        //命令码 0x06
        quest[nlen++] = ncmd &0xff;
        //寄存器地址
        quest[nlen++] = (nreg >> 8) &0xFF;
        quest[nlen++] = nreg &0xFF;
        //数据值
        quest[nlen++] = (value >> 8) &0xFF;
        quest[nlen++] = value &0xFF;



        QByteArray arr;
        for(int i=0;i<6;i++)
            arr.push_back(MBAP[i]);
        for(int i=0;i<nlen;i++)
            arr.push_back(quest[i]);

        emit this->qusetdata("S->C: "+arr.toHex());
        this->write(arr,arr.length());
        //tm.start();
        nxMBAP = nMBAP;
    }
}


void TcpSocket::ReadError(QAbstractSocket::SocketError)
{
    QString str(QString::number(this->peerPort()));
    str += " : erro : ";
    str += this->errorString();
    emit senterro(str);
}
