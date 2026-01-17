#ifndef SOCKETSWIDGET_H
#define SOCKETSWIDGET_H

#include <QWidget>
#include "ttiansockets.h"
#include "dlg_communix.h"
#include "para.h"

namespace Ui {
class SocketsWidget;
}

class SocketsWidget : public QWidget
{
    Q_OBJECT

public:
    explicit SocketsWidget(QWidget *parent = 0);
    ~SocketsWidget();

    void initview();
signals:
    void con(const QString & str, int port);
    void discon();
    void SetConvX(CONVX *pconvx);
    void WriteParaValue(Conv_PARA *vpara, QString sValue);
    void SetWavesCmd(QString sValue, int state,int tspan);
    void SetFaultWaveCmd(QString sValue, int state,int tspan,int channel);
    void SetEnventRead(int nStart, int nRecord, int tspan);
    void waveStateSignal(int nstate);
    void signsFaultWavesEnd(int state);    
    void sin_Operate(QString oprater, QString sdev, QString host, QString log1, QString log2, QString tTime, int nWriteFlag);
    void signs_tcpinfo(QString info);
private slots:
    void on_pushConnect_clicked();
    void on_timeBut_clicked();
    void on_pButton_clear_clicked();
    void on_pButton_clearip_clicked();
    void on_cmbIp_currentIndexChanged(int index);

    void on_pButton_sime_clicked();

public slots:
    void SetConvX1(CONVX *pconvx);
    void SetParaValue(Conv_PARA *vpara, QString sValue);
    void RefreshViewVlaue();
    void slotSetWaves(QString sValue, int state,int tspan){
       emit SetWavesCmd(sValue,state,tspan);
    }    
    void RoleChange();
    void slotWaveState(int nstate);
    void errorStop();
    void senterro(const QString & erro);
    void SetFaultWaves(QString sValue, int state, int tspan,int channel);
    void SetEnventCmd(int nStart, int nRecord, int tspan);  //读事件记录
    void AutoConnect();
    void TcpConnect();
    void appendLog(QString str);
    void slotCommitytspan(int tspan);
    void slotFaultWavesEnd(int state);
    void connected();
    void disconnected();
    void showCommunixWin();
    void slot_TcpConnect(QString sip, QString port);
    void slot_clearip(int index);
private:
    Ui::SocketsWidget *ui;
    TTianSockets * tcps = nullptr;
    QTimer tm;
    QTimer tmAutoConnect;
   // QTimer tm;
    CONVX* m_pConvX = nullptr;

    bool m_bconnected = false;

public:
    void loadip();

    QString StrAndNum(QString str, int i);
    void SaveCofig(QString ip, QString port);
    void SaveCofigfile();
};

#endif // SOCKETSWIDGET_H
