#include "socketswidget.h"
#include "ui_socketswidget.h"
#include <QScrollBar>
#include <QStandardItemModel>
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

SocketsWidget::SocketsWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::SocketsWidget)
{
    ui->setupUi(this);
    this->setWindowIcon(QIcon(":/img/Ltd1"));

    connect(this,&SocketsWidget::sin_Operate,g_sysWind,&MainWidget::on_Operate);
    loadip();
    initview();

    connect(&tm,&QTimer::timeout,this,&SocketsWidget::RefreshViewVlaue);
    connect(&tmAutoConnect,&QTimer::timeout,this,&SocketsWidget::AutoConnect);
    qDebug()<<"Tcp Connect-> exe fun TcpConnect().";
    TcpConnect();


    InitButtonStyleSheet(ui->pushConnect,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pButton_clearip,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->timeBut,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pButton_clear,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pButton_sime,new QColor(0, 170, 0));

}

SocketsWidget::~SocketsWidget()
{
    delete ui;
}


//void sentstring(const QString & str);

void SocketsWidget::errorStop()
{

    ui->pushConnect->setText("连接");
    ui->cmbIp->lineEdit()->setEnabled(true);
    this->ui->txtPort->setEnabled(true);
    tm.stop();
    this->ui->timeBut->setEnabled(false);
    this->ui->lEdit_cmd->setEnabled(true);
    this->ui->timeBut->setText("启动定时");

    g_sysuser->ComunixState = "连接异常";
    g_sysuser->nRunState = -1;


}

void SocketsWidget::appendLog(QString str)
{
    //显示错误日志
    QString tmstr = QTime::currentTime().toString("hh:mm:ss.zzz");
    tmstr+="\t";
    if(this->ui->textEdit->toPlainText().length() > 50000)
      this->ui->textEdit->setPlainText("");
      this->ui->textEdit->append(tmstr+"->"+str+". ");

}


void SocketsWidget::slotCommitytspan(int tspan)
{
    //tm.stop();
    tm.setInterval(tspan);
}

void SocketsWidget::slotFaultWavesEnd(int state)
{
    emit signsFaultWavesEnd(state);
}

void SocketsWidget::connected()
{
   appendLog("已连接主机");
   emit sin_Operate("系统","","本机", "通讯状态","成功连接.",QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),0);
   emit signs_tcpinfo("已连接主机");
   m_bconnected = true;

}

void SocketsWidget::disconnected()
{
   appendLog("断开主机");   
   emit sin_Operate("系统","","本机", "通讯状态","断开连接.",QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),0);
   emit signs_tcpinfo("断开主机");
   m_bconnected = false;
   ui->pushConnect->setText("连接");
   ui->cmbIp->lineEdit()->setEnabled(true);
   ui->txtPort->setEnabled(true);
   tm.stop();
   ui->timeBut->setEnabled(false);
   ui->lEdit_cmd->setEnabled(true);
   ui->timeBut->setText("启动定时");
   tmAutoConnect.start(5000);
}

void SocketsWidget::showCommunixWin()
{
   Dlg_Communix* dlg = new Dlg_Communix();

   connect(dlg,&Dlg_Communix::sign_TcpConnect,this,&SocketsWidget::slot_TcpConnect);
   connect(dlg,&Dlg_Communix::sign_clearip,this,&SocketsWidget::slot_clearip);
   connect(this,&SocketsWidget::signs_tcpinfo,dlg,&Dlg_Communix::slot_tcpinfo);

   if(dlg->exec() == QDialog::Accepted)
   {

   }
   delete dlg;
   dlg = nullptr;

}

void SocketsWidget::slot_TcpConnect(QString sip, QString port)
{
    ui->cmbIp->setCurrentText(sip);
    ui->txtPort->setText(port);
    TcpConnect();
}

void SocketsWidget::slot_clearip(int index)
{
    ui->cmbIp->setCurrentIndex(index);

    int num = ui->cmbIp->count();
    int index1 = ui->cmbIp->currentIndex();
    if(index1<0)
        return;
    ui->cmbIp->removeItem(index1);

    SaveCofigfile();
}
void SocketsWidget::senterro(const QString &erro)
{
  //错误信息 停止连接
    errorStop();

    tmAutoConnect.start(5000);
    m_bconnected = false;

    appendLog("通讯异常("+erro+").");
    emit signs_tcpinfo("通讯异常("+erro+").");

}

void SocketsWidget::SetFaultWaves(QString sValue, int state, int tspan, int channel)
{

    tm.stop();
    tm.start(tspan);

    emit SetFaultWaveCmd(sValue,state,tspan, channel);
}

void SocketsWidget::SetEnventCmd(int nStart, int nRecord, int tspan)
{
    tm.stop();
    tm.start(tspan);

    emit SetEnventRead(nStart,nRecord,tspan);
}

void SocketsWidget::TcpConnect()
{
    qDebug() << "点击连接：" ;
    if ("连接" == this->ui->pushConnect->text())
    {
        //若已有实例，先确保断开旧连接
        if (tcps)
        {
            emit discon();
        }
        QString ipAdd( ui->cmbIp->lineEdit()->text()), portd(this->ui->txtPort->text());
        if (ipAdd.isEmpty() || portd.isEmpty())
        {
            this->ui->textEdit->append("请输入IP和端口!");
            return;
        }
        SaveCofig(ipAdd,portd);

        if(tcps == nullptr)
        {
            tcps = new TTianSockets;
            connect(this,&SocketsWidget::con,tcps,&TTianSockets::connectsocket);
            connect(this,&SocketsWidget::discon,tcps,&TTianSockets::disconnectsoc);
            connect(tcps,&TTianSockets::connected,this,&SocketsWidget::connected);
            connect(tcps,&TTianSockets::disconnected,this,&SocketsWidget::disconnected);

            connect(this,&SocketsWidget::SetFaultWaves,tcps,&TTianSockets::SetFaultWaves);

            //接收消息数据包
            connect(tcps,&TTianSockets::senterro,this,&SocketsWidget::senterro);
            connect(tcps,&TTianSockets::sentstring,[&](const QString & str){
                if(ui->ckbox_AutoMsg->isChecked())
                {
                    appendLog(str);                    
                }});
            //设置监视组
            connect(this,&SocketsWidget::SetConvX,tcps,&TTianSockets::SetConvX);
             //设置波形
            connect(this,&SocketsWidget::SetWavesCmd,tcps,&TTianSockets::SetWaveCmd);
            //波形数据采集解析结束
            connect(tcps,&TTianSockets::waveStateSignal,this,&SocketsWidget::slotWaveState);
            //发送读数据包
            //写参数
             connect(this,&SocketsWidget::WriteParaValue,tcps,&TTianSockets::WriteParaValue);
             //故障波形
              connect(this,&SocketsWidget::SetFaultWaveCmd,tcps,&TTianSockets::SetFaultWaves);
             //设置波形
            connect(this,&SocketsWidget::SetWavesCmd,tcps,&TTianSockets::SetWaveCmd);
            //修改命令周期
            connect(tcps,&TTianSockets::signsCommitytspan,this,&SocketsWidget::slotCommitytspan);
            //结束读故障波形
            connect(tcps,&TTianSockets::signsFaultWavesEnd,this,&SocketsWidget::slotFaultWavesEnd);
            //事件消息连接
             connect(this,&SocketsWidget::SetEnventRead,tcps,&TTianSockets::SetEnventRead);

             connect(tcps,&TTianSockets::glb_Message,g_sysWind,&MainWidget::glb_Message);

        }
        emit con(ui->cmbIp->lineEdit()->text(),this->ui->txtPort->text().toInt());
        ui->pushConnect->setText("断开");

        appendLog("连接主控...");
        emit signs_tcpinfo("连接主控...");
        ui->cmbIp->lineEdit()->setEnabled(false);
        this->ui->txtPort->setEnabled(false);
        this->ui->timeBut->setEnabled(true);

        on_timeBut_clicked();

        m_bconnected = true;
        tmAutoConnect.stop();
    }
    else
    {
        ui->pushConnect->setText("连接");
        //ui->textEdit->append("断开连接");
        appendLog("断开连接");
        emit signs_tcpinfo("断开连接");
        ui->cmbIp->lineEdit()->setEnabled(true);
        this->ui->txtPort->setEnabled(true);
        emit this->discon();
        tm.stop();
        this->ui->timeBut->setEnabled(false);
        this->ui->lEdit_cmd->setEnabled(true);
        this->ui->timeBut->setText("启动定时");

        m_bconnected = false;
        tmAutoConnect.start(5000);

    }

    int tspan = ui->lEdit_cmd->text().toInt();
    if(tspan<100)
    {
        ui->lEdit_cmd->setText("100");
        tspan = 100;
    }

}

void SocketsWidget::on_pushConnect_clicked()
{

     TcpConnect();

}

void SocketsWidget::on_timeBut_clicked()
{

    if (this->ui->lEdit_cmd->text().isEmpty())
    {
        this->ui->textEdit->append("请输入时间：");
        return;
    }
    if ("启动定时" == this->ui->timeBut->text())
    {
        int tspan = this->ui->lEdit_cmd->text().toInt();

        if(tspan<100)
        {
            this->ui->lEdit_cmd->setText("100");
            tspan = 100;
        }
        tm.start(tspan);
        this->ui->lEdit_cmd->setEnabled(false);
        this->ui->timeBut->setText("停止定时");
    }
    else
    {
        tm.stop();
        this->ui->timeBut->setText("启动定时");
        this->ui->lEdit_cmd->setEnabled(true);
    }


}

void SocketsWidget::on_pButton_clear_clicked()
{
    ui->textEdit->setText("");
}

void SocketsWidget::initview()
{
    QTableView* pView = ui->tView1;

    QStringList strList;
    strList.push_back("参数ID");
    strList.push_back("参数名称");
    strList.push_back("参数值");

    QFont font = pView->horizontalHeader()->font();
    font.setBold(true);
    pView->horizontalHeader()->setFont(font);

    pView->horizontalHeader()->setStretchLastSection(true); //设置充满表宽度
    pView->setFrameShape(QFrame::NoFrame); //设置无边框

    pView->verticalHeader()->setVisible(false); //设置垂直头不可见
    pView->setSelectionMode(QAbstractItemView::ExtendedSelection);  //可多选（Ctrl、Shift、  Ctrl+A都可以）
    pView->setSelectionBehavior(QAbstractItemView::SelectRows);  //设置选择行为时每次选择一行
    pView->setEditTriggers(QAbstractItemView::NoEditTriggers); //设置不可编辑
    pView->horizontalHeader()->resizeSection(0,100); //设置表头第一列的宽度为150

    pView->setStyleSheet("selection-background-color:lightblue;"); //设置选中背景色

    pView->horizontalHeader()->setStyleSheet("QHeaderView::section{background:skyblue;}"); //设置表头背景色

    pView->horizontalScrollBar()->setStyleSheet("QScrollBar{background:transparent; height:20px;}"
      "QScrollBar::handle{background:lightgray; border:2px solid transparent; border-radius:5px;}"
      "QScrollBar::handle:hover{background:gray;}"
      "QScrollBar::sub-line{background:transparent;}"
      "QScrollBar::add-line{background:transparent;}");

      pView->verticalScrollBar()->setStyleSheet("QScrollBar{background:transparent; width: 10px;}"
      "QScrollBar::handle{background:lightgray; border:2px solid transparent; border-radius:5px;}"
      "QScrollBar::handle:hover{background:gray;}"
      "QScrollBar::sub-line{background:transparent;}"
      "QScrollBar::add-line{background:transparent;}");
      pView->setAlternatingRowColors( true );

   QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
   if(!model2)
       model2 = new QStandardItemModel();
   else
       model2->clear();

   model2->setColumnCount(strList.count());
   int col = 0;
   for(int i=0;i<strList.count();i++)
   {
      model2->setHeaderData(col++,Qt::Horizontal,strList.at(i));
   }

   pView->setModel(model2);
   model2->setRowCount(100);
   pView->setColumnWidth(0,60);
   pView->setColumnWidth(1,120);
   pView->setColumnWidth(2,30);
   pView->show();



}

void SocketsWidget::SetConvX1(CONVX *pconvx)
{
    QTableView* pView = ui->tView1;

    QStringList strList;
    strList.push_back("参数ID");
    strList.push_back("参数名称");
    strList.push_back("参数值");
    //strList.push_back("默认值");
    //strList.push_back("单位");
    //strList.push_back("描述");

    QFont font = pView->horizontalHeader()->font();
    font.setBold(true);
    pView->horizontalHeader()->setFont(font);

    pView->horizontalHeader()->setStretchLastSection(true); //设置充满表宽度
    pView->setFrameShape(QFrame::NoFrame); //设置无边框

    pView->verticalHeader()->setVisible(false); //设置垂直头不可见
    pView->setSelectionMode(QAbstractItemView::ExtendedSelection);  //可多选（Ctrl、Shift、  Ctrl+A都可以）
    pView->setSelectionBehavior(QAbstractItemView::SelectRows);  //设置选择行为时每次选择一行
    pView->setEditTriggers(QAbstractItemView::NoEditTriggers); //设置不可编辑
    pView->horizontalHeader()->resizeSection(0,100); //设置表头第一列的宽度为150
    pView->setStyleSheet("selection-background-color:lightblue;"); //设置选中背景色
    pView->horizontalHeader()->setStyleSheet("QHeaderView::section{background:skyblue;}"); //设置表头背景色

    pView->horizontalScrollBar()->setStyleSheet("QScrollBar{background:transparent; height:20px;}"
      "QScrollBar::handle{background:lightgray; border:2px solid transparent; border-radius:5px;}"
      "QScrollBar::handle:hover{background:gray;}"
      "QScrollBar::sub-line{background:transparent;}"
      "QScrollBar::add-line{background:transparent;}");
      pView->verticalScrollBar()->setStyleSheet("QScrollBar{background:transparent; width: 10px;}"
      "QScrollBar::handle{background:lightgray; border:2px solid transparent; border-radius:5px;}"
      "QScrollBar::handle:hover{background:gray;}"
      "QScrollBar::sub-line{background:transparent;}"
      "QScrollBar::add-line{background:transparent;}");
      pView->setAlternatingRowColors( true );

   QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
   if(!model2)
       model2 = new QStandardItemModel();
   else
       model2->clear();

   model2->setColumnCount(strList.count());
   int col = 0;
   for(int i=0;i<strList.count();i++)
   {
      model2->setHeaderData(col++,Qt::Horizontal,strList.at(i));
   }
   model2->setRowCount(pconvx->listPara.count());



  // QList<Conv_PARA*> listPara;

   QStringList strlist1;
   QStandardItem* item;
   int nCol = 0;
   for(int i=0;i<pconvx->listPara.count();i++)
   {
       Conv_PARA* para=pconvx->listPara.at(i);

       item = model2->item(i,4);
       if(!item)
       {
           item =new QStandardItem();
           model2->setItem(i,item);
       }

       /*
        QString NetID;
        QString VName;
        QString VType;
        QString Desc;
        QString No;
        QString Net;
        QString Unit;
        QString Bit;
        QString VTState;
        */
       QString id=para->NetID;
       nCol = 1;
       item->setText(para->Net+QString().sprintf("-%02d:%02d",para->NetID.toInt(),para->No.toInt()));
       item->setTextAlignment(Qt::AlignCenter);
       item = model2->item(i,nCol);
       if(!item)
       {
           item =new QStandardItem();
           model2->setItem(i,nCol,item);
       }
       item->setText(para->VName);
       item->setTextAlignment(Qt::AlignLeft);

       nCol = 2;
       item = model2->item(i,nCol);
       if(!item)
       {
           item =new QStandardItem();
           model2->setItem(i,nCol,item);
       }
       item->setText("--");
       item->setTextAlignment(Qt::AlignCenter);
   }

   pView->setModel(model2);
   pView->setColumnWidth(0,60);
   pView->setColumnWidth(1,120);
   pView->setColumnWidth(2,30);
   pView->repaint();

   m_pConvX = pconvx;

}

void SocketsWidget::loadip()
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


void SocketsWidget::SaveCofig(QString ip, QString port)//保存配置文件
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

void SocketsWidget::SaveCofigfile()//给定一个字符串和一个数字，把他俩连起来。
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

QString SocketsWidget::StrAndNum(QString str, int i)//给定一个字符串和一个数字，把他俩连起来。
{
    QString str_i;
    str_i.sprintf("%d",i);
    return(str+str_i);
}

void SocketsWidget::on_pButton_clearip_clicked()
{
    int num = ui->cmbIp->count();
    int index = ui->cmbIp->currentIndex();
    if(index<0)
        return;
    ui->cmbIp->removeItem(index);

    SaveCofigfile();

}

void SocketsWidget::on_cmbIp_currentIndexChanged(int index)
{
    int num = ui->cmbIp->count();
    if(num<0)
        return;
    ui->txtPort->setText(ui->cmbIp->itemData(index).toString());
}

void SocketsWidget::SetParaValue(Conv_PARA *vpara, QString sValue)
{

    emit WriteParaValue(vpara,sValue);

    if(this->ui->textEdit->toPlainText().length() > 10000)
        this->ui->textEdit->setPlainText("");
    this->ui->textEdit->append(vpara->VName+" 写入："+ sValue);

}

void SocketsWidget::AutoConnect()
{
    if(m_bconnected == false)
    {
       TcpConnect();
    }
}

void SocketsWidget::RefreshViewVlaue()
{
    QTableView* pView = ui->tView1;
    QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
    if(!model2)
        return;

    if(!m_pConvX)
        return;

    int n1 = model2->rowCount();
    int n2 = m_pConvX->listPara.count();
    if(n1<n2)
        n2=n1;
    n1=0;
    QStandardItem* item;
    while (n1<n2) {
        int nCol = 2;
        item = model2->item(n1,nCol);
        item->setText(m_pConvX->listPara.at(n1)->sValue);
        n1++;
    }
}

void SocketsWidget::RoleChange()
{

}

void SocketsWidget::slotWaveState(int nstate)
{
  emit waveStateSignal(nstate);
}


void SocketsWidget::on_pButton_sime_clicked()
{    
    QProcess* caller = new QProcess(this);
    QString sfile = GetAppPath() + "/QThreadTcpServer.exe";

    qDebug()<<"start file:\n"+sfile;
    caller->start(sfile);
    m_simdata  = 1;

}
