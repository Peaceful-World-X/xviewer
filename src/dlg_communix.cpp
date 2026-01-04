#include "dlg_communix.h"
#include "ui_dlg_communix.h"

#include <QSettings>
#include <QDebug>
#include <QProcess>
#include "globalpara.h"



extern QString GetAppPath();
extern QString GetDbPath();
extern QString GetConfigPath();
extern QString GetNetCfgPath();
extern QString GetSvrPath();
extern QString GetTemplatePath();
extern QString GetBasePath();


Dlg_Communix::Dlg_Communix(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dlg_Communix)
{
    ui->setupUi(this);
    this->setWindowIcon(QIcon(":/img/Ltd1"));

    //statusBar= new QStatusBar(this);
    //ui->verticalLayout->addWidget(statusBar);
    //statusBar->setStyleSheet("color:black;background-color: rgb(237,246,222);");
    //statusBar->setMaximumHeight(30);
    //statusBar->showMessage("提示:");


    loadip();

    InitButtonStyleSheet(ui->pushConnect,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pButton_clearip,new QColor(0, 170, 0));

}

Dlg_Communix::~Dlg_Communix()
{
    delete ui;
}

void Dlg_Communix::on_pushConnect_clicked()
{
    QString ip = ui->cmbIp->currentText().trimmed();
    QString port = ui->txtPort->text().trimmed();

    ui->textEdit->setPlainText("");
    appendLog("---------------启动通讯测试---------------");
    emit sign_TcpConnect(ip,port);
}

void Dlg_Communix::loadip()
{
    QString strfile = GetConfigPath()+"/hostcfg.ini";

    QSettings *configIni = new QSettings(strfile,QSettings::IniFormat);
    int num = configIni->value("cfg/num",0).toInt();
    for(int i=0;i<num;i++)
    {
        QString ipAdd = configIni->value(StrAndNum("cfg/ip",i),"127.0.0.1").toString();
        QString nport = configIni->value(StrAndNum("cfg/port",i),"502").toString();

        ui->cmbIp->addItem(ipAdd,nport);
    }

    QString iplast = configIni->value("cfg/iplast","127.0.0.1").toString();
    QString ptlast = configIni->value("cfg/ptlast","502").toString();

    ui->cmbIp->setEditable(true);
    ui->cmbIp->lineEdit()->setText(iplast);
    ui->txtPort->setText(ptlast);
    delete  configIni;
}

QString Dlg_Communix::StrAndNum(QString str, int i)//给定一个字符串和一个数字，把他俩连起来。
{
    QString str_i;
    str_i.sprintf("%d",i);
    return(str+str_i);
}

void Dlg_Communix::SaveCofigfile()//给定一个字符串和一个数字，把他俩连起来。
{
    QString strfile = GetConfigPath()+"/hostcfg.ini";


    QString ip1;
    QString port1;
    int num =  ui->cmbIp->count();

    QSettings *configIni = new QSettings(strfile,QSettings::IniFormat);

    for(int i=0;i<num;i++)
    {
        ip1 = ui->cmbIp->itemText(i);
        port1 = ui->cmbIp->itemData(i).toString();
        configIni->setValue(StrAndNum("cfg/ip",i) ,ip1);
        configIni->setValue(StrAndNum("cfg/port",i) ,port1);
    }

    ip1 = ui->cmbIp->currentText();
    port1 = ui->txtPort->text();
    configIni->setValue("cfg/iplast" ,ip1);
    configIni->setValue("cfg/ptlast" ,port1);
    configIni->setValue("cfg/num" ,num);


    delete  configIni;
    configIni = nullptr;

}

void Dlg_Communix::slot_tcpinfo(QString info)
{
  appendLog(info);
}

void Dlg_Communix::appendLog(QString str)
{
    //显示错误日志
    QString tmstr = QTime::currentTime().toString("hh:mm:ss.zzz");
    tmstr+="\t";
    if(this->ui->textEdit->toPlainText().length() > 50000)
      this->ui->textEdit->setPlainText("");
      this->ui->textEdit->append(tmstr+"->"+str+". ");

}

void Dlg_Communix::on_pButton_clearip_clicked()
{
    int num = ui->cmbIp->count();
    int index = ui->cmbIp->currentIndex();
    if(index<0)
        return;
    ui->cmbIp->removeItem(index);
    emit sign_clearip(index);

    SaveCofigfile();
}

void Dlg_Communix::on_cmbIp_currentIndexChanged(int index)
{
    int num = ui->cmbIp->count();
    if(num<0)
        return;
    ui->txtPort->setText(ui->cmbIp->itemData(index).toString());
}

void Dlg_Communix::SaveCofig(QString ip, QString port)//保存配置文件
{
    QString ip1;
    QString port1;

    int num = ui->cmbIp->count();
    bool find = false;
    for(int i=0;i<num;i++)
    {
        ip1 = ui->cmbIp->itemText(i);
        port1 = ui->cmbIp->itemData(i).toString();
        if(ip1== ip && port == port1)
        {
            find = true;
            break;
        }
    }
    if(!find)
    {
        ui->cmbIp->addItem(ip,port);
    }
    SaveCofigfile();
}
