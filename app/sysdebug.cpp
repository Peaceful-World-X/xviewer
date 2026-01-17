#include "sysdebug.h"
#include "ui_sysdebug.h"
#include <QScrollBar>
#include <QStandardItemModel>
#include "para.h"
#include "dlg_syspara.h"
#include "socketswidget.h"
#include "globalpara.h"
#include <QResizeEvent>

extern QString GetConfigPath();
extern Conv_PARA* GetMap_ConvPara(QString key);
extern void LoadSysPara();
extern SocketsWidget* g_socket;
extern USER_PARA* g_sysuser;

extern QList<Conv_Para_Sys*> g_sysOpate;
extern QList<Conv_Para_Sys*> g_sysPara;
extern QList<Conv_Para_Sys*> g_sysAlarm;
extern QList<Conv_Para_Sys*> g_sysWarn;

extern Conv_Para_Sys* para_sys_reset;
extern QTableWidgetItem* m_tbListItem[18];

#define LOCK_MAX_COUNT  20

SysDebug::SysDebug(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::SysDebug)
{
    ui->setupUi(this);    
    this->setWindowIcon(QIcon(":/img/Ltd1"));
    connect(this,&SysDebug::sin_Operate,g_sysWind,&MainWidget::on_Operate);

    initview();
    initTime();
    DisplayState(m_nFlow,m_nState);
    QStringList list1;
    list1<<"PQ"<<"CV"<<"CC"<<"VF";
    ui->cmb_RunType->clear();
    ui->cmb_RunType->addItems(list1);

    DisPlayPage(0);


    InitToolButtonStyleSheet(ui->tBton_A,new QColor(170, 170, 255));
    InitToolButtonStyleSheet(ui->tBton_B,new QColor(255, 255, 127));

    ui->tBton_A->hide();
    ui->tBton_B->hide();

    ChangeViewWidth();

    ui->cmb_Ctrl->hide();
    ui->lb_Ctrl->hide();
    ui->lb_mode->hide();
    ui->cmb_RunType->hide();
    ui->lb_RunType->hide();
    ui->cmb_Run->hide();
    ui->cmb_Stop->hide();
    ui->pBtn_Prev->hide();
    ui->pBtn_next->hide();
    ui->pBtn_cancel->hide();
    ui->pBtn_end->hide();

    InitButtonStyleSheet(ui->cmb_Run,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->cmb_Stop,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_Prev,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_next,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_end,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_cancel,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_Reset,new QColor(0, 170, 0));
    bool bdisplay = false;
    ui->lb_Stat_a1->setVisible(bdisplay);
    ui->lb_Stat_a2->setVisible(bdisplay);
    ui->lb_Stat_a3->setVisible(bdisplay);
    ui->lb_Stat_a4->setVisible(bdisplay);
    ui->lb_Stat_a5->setVisible(bdisplay);
    ui->lb_Stat_a6->setVisible(bdisplay);

    ui->pBtn_Operate1->setCursor(Qt::PointingHandCursor);
    ui->pBtn_Operate2->setCursor(Qt::PointingHandCursor);
    ui->pBtn_Operate3->setCursor(Qt::PointingHandCursor);
    ui->pBtn_Operate4->setCursor(Qt::PointingHandCursor);
    ui->pBtn_Operate5->setCursor(Qt::PointingHandCursor);
    ui->pBtn_Operate6->setCursor(Qt::PointingHandCursor);

}

SysDebug::~SysDebug()
{
    delete ui;
}

void SysDebug::initview()
{
    QTableView* pView = ui->tView1;
    QStringList strList;

    strList.push_back("故障/告警");
    strList.push_back("来源");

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
   model2->setRowCount(0);
   pView->setColumnWidth(0,150);
   pView->show();

   pView->setContextMenuPolicy(Qt::CustomContextMenu);
   connect(pView,SIGNAL(customContextMenuRequested(QPoint)),this,SLOT(cMenuRequested(QPoint)));

   menuView1 = new QMenu(pView);
   menuView1->addAction("系统参数 ...", this, SLOT(SysCofig()));

}
void SysDebug::slot_Timer()
{
    ParaseState();
    on_update_state();

}

void SysDebug::cMenuRequested(QPoint pos)
{
    if(RoleConfigPermit())
        menuView1->exec(QCursor::pos());//菜单出现位置为鼠标右键点击的位置}
}

void SysDebug::SysCofig()
{
    Dlg_SysPara* dlg = new Dlg_SysPara(this);
    dlg->exec();

}

void SysDebug::initTime()
{
    connect(&tm,&QTimer::timeout,this,&SysDebug::slot_Timer);
    tm.start(200);
}




void SysDebug::on_cmb_Ctrl_currentIndexChanged(int index)
{
    if(index<2)
    {
        QStringList list1;
        list1<<"PQ"<<"CV"<<"CC"<<"VF";
        ui->cmb_RunType->clear();
        ui->cmb_RunType->addItems(list1);
    }
    else
    {
        ui->cmb_RunType->clear();
        QStringList list1;
        list1<<"PQ"<<"CV"<<"CC"<<"VF"<<"DP";
        ui->cmb_RunType->clear();
        ui->cmb_RunType->addItems(list1);

    }

}

void SysDebug::DisplayAlarm(QStringList list1,QStringList list2)
{
    int nRows = list1.count() + list2.count();
     QStandardItemModel* model2 =(QStandardItemModel*)ui->tView1->model();
     model2->setRowCount(nRows);
     QStandardItem* item;
    for(int i=0;i< list1.count();i++)
    {
        item = model2->item(i,0);
        if(!item)
        {
            item =new QStandardItem();
            model2->setItem(i,0,item);
            item->setTextAlignment(Qt::AlignVCenter | Qt::AlignLeft );
        }
        item->setText(list1.at(i));
        item->setBackground(QBrush(QColor(248,221,33)));
        item = model2->item(i,1);
        if(!item)
        {
            item =new QStandardItem();
            model2->setItem(i,1,item);
            item->setTextAlignment(Qt::AlignVCenter | Qt::AlignLeft );
        }
        item->setText("CONV.A");
        item->setBackground(QBrush(QColor(248,221,33)));
    }
    int n2=list1.count();
    for(int i=0;i< list2.count();i++)
    {
        item = model2->item(i+n2,0);
        if(!item)
        {
            item =new QStandardItem();
            model2->setItem(i+n2,0,item);
            item->setTextAlignment(Qt::AlignVCenter | Qt::AlignLeft );
        }
        item->setText(list2.at(i));
        item->setBackground(QBrush(QColor(255,0,0)));
        item = model2->item(i+n2,1);
        if(!item)
        {
            item =new QStandardItem();
            model2->setItem(i+n2,1,item);
            item->setTextAlignment(Qt::AlignVCenter | Qt::AlignLeft);
        }
        item->setText("CONV.A");
        item->setBackground(QBrush(QColor(248,221,33)));
    }
}
void SysDebug::DisplayState(int flow,int state)
{
    QWidget *widget = ui->widget;
    widget->setObjectName("widget");
    widget->setGeometry(ui->widget->geometry());
    widget->resize( ui->widget->width(),ui->widget->height());

    switch (flow) {
    case 0:
        widget->setStyleSheet("QWidget#widget{image: url(:/img/img/flow_on.png);background-color: rgb(255, 255, 255);}" );
        break;
    case 1:
        widget->setStyleSheet("QWidget#widget{image: url(:/img/img/flow_off.png);background-color: rgb(255, 255, 255);}" );
        break;
    case 2:
        widget->setStyleSheet("QWidget#widget{image: url(:/img/img/flow_disconn.png);background-color: rgb(255, 255, 255);}" );
        break;
    default:
        widget->setStyleSheet("QWidget#widget{image: url(:/img/img/flow_disconn.png);background-color: rgb(255, 255, 255);}" );
        break;
    }


    QToolButton *tbutton = ui->tButton_state;
    tbutton->setObjectName("tbutton");
    tbutton->setGeometry(ui->tButton_state->geometry());

    switch (state) {
    case 0:
        tbutton->setStyleSheet("QToolButton#tbutton{image:url(:/ate/ico/led_green.ico);border-style: flat;}" );
        break;
    case 1:
        tbutton->setStyleSheet("QToolButton#tbutton{image:url(:/ate/ico/led_yellow.ico);border-style: flat;}" );
        break;
    case 2:
        tbutton->setStyleSheet("QToolButton#tbutton{image:url(:/ate/ico/led_red.ico);border-style: flat;}" );
        break;
    default:
        widget->setStyleSheet("QToolButton#tbutton{image:url(:/ate/ico/led_green.icoo);border-style: flat;}" );
        break;
    }
}

void SysDebug::on_tBton_A_clicked()
{

    DisplayState(m_nFlow,m_nState);
    Conv_PARA* para;
    bool bflag = false;
    for(int i=0;i<g_sysWarn.count();i++)
    {
        para    = g_sysWarn.at(i)->pPara;
        if(para)
        {
            if(para->nValue <= 0)
                para->nValue = 1;
            para->nValue += 1;
            bflag = true;
        }
        if(bflag)
            break;
    }


}

void SysDebug::on_tBton_B_clicked()
{


    DisplayState(m_nFlow,m_nState);
    Conv_PARA* para;
    bool bflag = false;
    for(int i=0;i<g_sysAlarm.count();i++)
    {
        para    = g_sysAlarm.at(i)->pPara;
        if(para)
        {
            if(para->nValue <= 0)
                para->nValue = 1;
            para->nValue += 1;
            bflag = true;
        }
        if(bflag)
            break;
    }
}

void SysDebug::ParaseState()
{
    /*
    extern QList<Conv_Para_Sys*> g_sysOpate;
    extern QList<Conv_Para_Sys*> g_sysPara;
    extern QList<Conv_Para_Sys*> g_sysAlarm;
    extern QList<Conv_Para_Sys*> g_sysWarn;
    */
    Conv_Para_Sys* sysPara = nullptr;
    Conv_PARA* para = nullptr;

    //故障信息
    QStringList list1;
    for(int i=0;i<g_sysWarn.count();i++)
    {
        para    = g_sysWarn.at(i)->pPara;
        sysPara = g_sysWarn.at(i);
        if(para)
        {
            //para->VType
            switch (para->VType.toInt())
            {
            case 0:  //开关量
            case 1:  //整形
                {
                    int flag = 1;
                    for(int j=0;j<16;j++)
                    {
                        if(para->nValue & flag)
                        {
                            list1.push_back(para->xDesc[j]);
                        }
                        flag <<= 1;
                    }
                    break;
                }

            case 2:  //浮点

                break;
            default:
                break;
            }


        }
    }

    //报警信息
    QStringList list2;
    for(int i=0;i<g_sysAlarm.count();i++)
    {
        para    = g_sysAlarm.at(i)->pPara;
        sysPara = g_sysAlarm.at(i);
        if(para)
        {
            //para->VType
            switch (para->VType.toInt())
            {
            case 0:  //开关量
            case 1:  //整形
                {
                    int flag = 1;
                    for(int j=0;j<16;j++)
                    {
                        if(para->nValue & flag)
                        {
                            list2.push_back(para->xDesc[j]);
                        }
                        flag <<= 1;
                    }
                     break;
                }
            case 2:  //浮点

                break;
            default:
                break;
            }
        }
    }

    DisplayAlarm(list1,list2);
    //指示灯
    int flag=0;
    if(g_sysOpate.count()<4)
        return;
    Conv_Para_Sys* para_sys_green =  g_sysOpate.at(1);
    Conv_Para_Sys* para_sys_org   =  g_sysOpate.at(2);
    Conv_Para_Sys* para_sys_red   =  g_sysOpate.at(3);
    if(para_sys_green->pPara)
    {
        if(para_sys_green->pPara->nValue == para_sys_green->sValue.toInt())
        {
            flag  = 0;
        }
    }
    if(para_sys_org->pPara)
    {
        if(para_sys_org->pPara->nValue == para_sys_org->sValue.toInt())
        {
            flag  = 1;
        }
    }
    if(para_sys_red->pPara)
    {
        if(para_sys_red->pPara->nValue == para_sys_red->sValue.toInt())
        {
            flag  = 2;
        }
    }
    if(flag != m_nState)
    {
        m_nState = flag;
        DisplayState(m_nFlow,m_nState);
    }
    //

}


void SysDebug::on_pBtn_Reset_clicked()
{
    if(g_sysuser->nRunState != 1)
    {
        QMessageBox::warning(this,"系统信息","通讯异常，无法执行复位命令!");
        return;
    }

    Conv_Para_Sys* para_sys_reset = g_sysOpate.at(0);
    if(para_sys_reset->pPara)
    {
        emit SetParaValue(para_sys_reset->pPara,para_sys_reset->sValue);
        emit sin_Operate(g_sysuser->User,"","本机", "故障复位",para_sys_reset->pPara->VName +" 写入 "+para_sys_reset->sValue+"，执行故障复位操作.",QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),0);

    }
    else
    {
        QMessageBox::information(this,"系统信息","请检查配置");
    }
}

void SysDebug::on_pBtn_Prev_clicked()
{

    nStep = 0;
    DisPlayPage(0);
    emit signal_turnPage(0);

}

void SysDebug::CmdExec()
{
    int mode = ui->cmb_Ctrl->currentIndex()+19;
    int runtype = ui->cmb_RunType->currentIndex()+3+19;

    Conv_Para_Sys* sys_para1 = g_sysOpate.at(mode);
    Conv_Para_Sys* sys_para2 = g_sysOpate.at(runtype);


    if(sys_para1->pPara)
    {
        emit SetParaValue(sys_para1->pPara,sys_para1->sValue);
    }
    else
    {
        QMessageBox::information(this,"系统信息","请检查配置[控制方式]");
    }
    if(sys_para2->pPara)
    {
        emit SetParaValue(sys_para2->pPara,sys_para2->sValue);
    }
    else
    {
         QMessageBox::information(this,"系统信息","请检查配置[运行模式]");
    }

}

QString SysDebug::GetCmdInfo(int nstep)
{
    if(nstep == 0)
    {
        QString scmd = QString("控制方式[%1],运行模式[%2]").arg(ui->cmb_Ctrl->currentText()).arg(ui->cmb_RunType->currentText());
        return scmd;
    }
}

void SysDebug::resizeEvent(QResizeEvent * re)
{

   //ChangeViewWidth();

}

void SysDebug::ChangeViewWidth()
{

    QTableView * pView = ui->tView1;
    int width1  = pView->width();
    width1 -= 10;

   QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
   if(!model2)
   {
       pView->setModel(model2);
       pView->setColumnWidth(0,width1 * 0.4);
       pView->setColumnWidth(1,width1 * 0.3);
       pView->show();
   }

}


void SysDebug::on_pBtn_next_clicked()
{

    int mode = ui->cmb_Ctrl->currentIndex();
    int runtype = ui->cmb_RunType->currentIndex();

    if(mode == 0)
    {
        QString
        CmdExec();
        emit signal_turnPage(0);

        DisPlayPage(0);
        nStep = 0;
        emit sin_Operate(g_sysuser->User,"","本机", "系统调试","设定模式："+GetCmdInfo(0),QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),0);
    }
    else if(mode==1)
    {

        emit sin_Operate(g_sysuser->User,"","本机", "系统调试","设定模式："+GetCmdInfo(0),QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),0);
        if(nStep == 0)
        {
            CmdExec();
            DisPlayPage(1);
            nStep = 1;
        }
        else
        {
            DisPlayPage(0);
            nStep = 0;
            emit signal_turnPage(0);
        }

    }
    else if(mode==2)
    {

        emit sin_Operate(g_sysuser->User,"","本机", "系统调试","设定模式："+GetCmdInfo(0),QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),0);
        if(nStep == 0)
        {
            CmdExec();
            DisPlayPage(1);
            nStep = 1;
        }
        else
        {
            DisPlayPage(0);
            nStep = 0;
            emit signal_turnPage(0);
        }

    }

}

void SysDebug::DisPlayPage(int nPage)
{
    return;

    if(nPage ==0)
    {
        ui->cmb_Run->hide();
        ui->cmb_Stop->hide();
        ui->cmb_RunType->show();
        ui->cmb_Ctrl->show();
        ui->lb_Ctrl->show();
        ui->lb_RunType->show();
        nStep = nPage;
    }
    else if(nPage ==1)
    {
        ui->cmb_Run->show();
        ui->cmb_Stop->show();
        ui->cmb_RunType->hide();
        ui->cmb_Ctrl->hide();
        ui->lb_Ctrl->hide();
        ui->lb_RunType->hide();
        nStep = nPage;
    }

}

void SysDebug::RoleChange(bool enable)
{

}
void SysDebug::on_pBtn_end_clicked()
{
  nStep = 0;
  DisPlayPage(0);
  emit signal_turnPage(0);
}

void SysDebug::on_pBtn_cancel_clicked()
{
    nStep = 0;
    DisPlayPage(0);
    emit signal_turnPage(0);
}

void SysDebug::on_cmb_Run_clicked()
{
    Conv_Para_Sys* sys_para1 = g_sysOpate.at(4);
    if(sys_para1->pPara)
    {
        emit SetParaValue(sys_para1->pPara,sys_para1->sValue);
        emit sin_Operate(g_sysuser->User,"","本机", "启动",sys_para1->pPara->VName +" 写入 "+sys_para1->sValue+"，执行启动操作.",QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),0);

    }
    else
    {
        QMessageBox::information(this,"系统信息","请检查配置[运行]");
    }
}

void SysDebug::on_cmb_Stop_clicked()
{

    Conv_Para_Sys* sys_para1 = g_sysOpate.at(5);
    if(sys_para1->pPara)
    {
        emit SetParaValue(sys_para1->pPara,sys_para1->sValue);
        emit sin_Operate(g_sysuser->User,"","本机", "停机",sys_para1->pPara->VName +" 写入 "+sys_para1->sValue+"，执行停机操作.",QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),0);

    }
    else
    {
        QMessageBox::information(this,"系统信息","请检查配置[停止]");
    }
}

bool SysDebug::Get_State(Conv_Para_Sys* para,bool &bValue)
{
   if(!para->pPara)
       return false;
   if(para->nType == 0)
   {
       int nbit    = 1;
       int noffest = 0;
       int nvalue;
       if(para->pPara)
       {
           noffest = para->sValue.toInt();
           nvalue  = nbit << noffest;
           nvalue = nvalue & para->pPara->nValue;
           if(nvalue)
           {
               bValue = true;
               return true;
           }
           else
           {
               bValue = false;
               return true;
           }
       }

   }
   else
   {
       int nvalue;
       if(para->pPara)
       {
           nvalue = para->sValue.toInt();
           if(nvalue == para->pPara->nValue )
           {
               bValue = true;
               return true;
           }
           else
           {
               bValue = false;
               return true;
           }
       }

   }
   bValue = false;
   return false;

}

bool SysDebug::Get_ParaSetValue(Conv_Para_Sys* para,int & nValue,bool bValue)
{
   if(!para->pPara)
       return false;
   if(para->nType == 0)
   {
       int nbit    = 1;
       int noffest = 0;
       int nvalue;
       if(para->pPara)
       {
           noffest = para->sValue.toInt();           
           nValue  = nbit << noffest;
           if(bValue)
           {
               nValue |= para->pPara->nValue;
           }
           else
           {
               nValue = ~nValue;
               nValue &=  para->pPara->nValue;
           }

           return true;
       }
   }
   else
   {
       nValue = para->sValue.toInt();
       return true;
   }
   return false;
}

bool SysDebug::check_unlock_state(int index)
{
    if(index < 0 || index >5)
        return true;
    else if(m_nlock[index] <= LOCK_MAX_COUNT)
        return false;

    return true;
}

void SysDebug::on_update_lock()
{
    if(m_nlock[0] <= LOCK_MAX_COUNT)
        m_nlock[0]++;
    if(m_nlock[1] <= LOCK_MAX_COUNT)
        m_nlock[1]++;
    if(m_nlock[2] <= LOCK_MAX_COUNT)
        m_nlock[2]++;
    if(m_nlock[3] <= LOCK_MAX_COUNT)
        m_nlock[3]++;
    if(m_nlock[4] <= LOCK_MAX_COUNT)
        m_nlock[4]++;
    if(m_nlock[5] <= LOCK_MAX_COUNT)
        m_nlock[5]++;
}

void SysDebug::update_state(Conv_Para_Sys* para1, int index, QPushButton* button, QLabel *lable)
{
    bool bValue = false;
    if(Get_State(para1,bValue))
    {
        if(m_bSate[index] != bValue)
        {
            if(bValue)
            {
                button->setStyleSheet("border-image: url(:/img/on1);");
                lable->setStyleSheet("background-color: rgb(85, 255, 0);");
            }
            else
            {
                button->setStyleSheet("border-image: url(:/img/off2);");
                lable->setStyleSheet("");
            }
            m_bSate[index] = bValue;
            m_bwriteSate[index] = bValue;
        }
    }
     //m_bSate[index] = bValue;
    /*
    if( check_unlock_state(index))
    {
        bool bValue = false;

        if(Get_State(para1,bValue))
        {
            button->setStyleSheet("border-image: url(:/img/off2);");
            lable->setStyleSheet("background-color: rgb(85, 255, 0);");
        }
        else
        {
            button->setStyleSheet("border-image: url(:/img/on1);");
            lable->setStyleSheet("");
        }
        m_bSate[index] = bValue;
    }*/
}

void SysDebug::on_update_state()
{
    /*
    typedef struct
    {
        Conv_PARA* pPara;
        QString   sValue;
        QString   sTag;
    }Conv_Para_Sys;
     */
    //15 16
    //on_update_lock();

    Conv_Para_Sys* sys_para1;
    bool bValue = false;
    if(g_sysOpate.count() <PARA_OPERATE_STA_06)
        return ;
    sys_para1 = g_sysOpate.at(PARA_OPERATE_STA_01);
    update_state(sys_para1,0,ui->pBtn_Operate1,ui->lb_pd1);
    sys_para1 = g_sysOpate.at(PARA_OPERATE_STA_02);    
    update_state(sys_para1,1,ui->pBtn_Operate2,ui->lb_pd1_2);
    sys_para1 = g_sysOpate.at(PARA_OPERATE_STA_03);
    update_state(sys_para1,2,ui->pBtn_Operate3,ui->lb_pd1_3);
    sys_para1 = g_sysOpate.at(PARA_OPERATE_STA_04);
    update_state(sys_para1,3,ui->pBtn_Operate4,ui->lb_pd1_4);
    sys_para1 = g_sysOpate.at(PARA_OPERATE_STA_05);
    update_state(sys_para1,4,ui->pBtn_Operate5,ui->lb_pd1_5);
    sys_para1 = g_sysOpate.at(PARA_OPERATE_STA_06);
    update_state(sys_para1,5,ui->pBtn_Operate6,ui->lb_pd1_6);

}

void SysDebug::Update_ButtonState(QPushButton *button,int index,bool bstate)
{
    if(bstate)
        button->setStyleSheet("border-image: url(:/img/off2);");
    else
        button->setStyleSheet("border-image: url(:/img/on1);");

}

void SysDebug::on_writeSwitch(int ncfgtag,int nSwitch,QPushButton *button)
{
    if(g_sysuser->nRunState != 1)
    {
        QMessageBox::warning(this,"系统信息","通讯异常，无法执行控制命令!");
        return;
    }
    QStringList List2;
    List2<<"直流预充开关"<<"直流主开关"<<"交流预充开关"<<"交流主开关"<<"风扇"<<"未定义";

    if((ncfgtag +1) >= g_sysOpate.count())
    {
        QMessageBox::information(this,"系统信息","请检查系统配置！");
        return;
    }
    int index = nSwitch;
    Conv_Para_Sys* sys_para1;
    //m_bwriteSate[index] = bValue;
    //if(m_bSate[index])
     //m_bwriteSate[index] = ~m_bwriteSate[index];
    if(m_bSate[index])
    {
       sys_para1 = g_sysOpate.at(ncfgtag+1);
    }
    else
       sys_para1 = g_sysOpate.at(ncfgtag);


    if(sys_para1->pPara)
    {
        int nValue = 0;
        QString sValue = "";

        /*
        int vtype = sys_para1->pPara->VType.toInt();
        if(vtype==0)
        {
          sValue =  QString().sprintf("%x",nValue);
        }
        else if(vtype==1)
        {
          sValue =  QString().sprintf("%d",nValue);
        }
        else if(vtype==2)
        {
            int nbit = pw->para->Bit.toInt();
            double fv = pw->sValue.toDouble();
            fv *= qPow(10,nbit);
            value = fv;
        }*/

        //if(m_bSate[index]==false)
        if(m_bwriteSate[index]==false)
        {
            Get_ParaSetValue(sys_para1,nValue,true);
            if(sys_para1->nType==0)
                sValue =  QString().sprintf("%x",nValue);
            else
                sValue =  QString("%1").arg(nValue);

            emit SetParaValue(sys_para1->pPara,sValue);
            emit sin_Operate(g_sysuser->User,"","本机",List2.at(index) ,sys_para1->pPara->VName +" 写入 "+ QString("%1").arg(nValue)+"，执行打开操作.",QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),0);
            Update_ButtonState(button,nSwitch,false);
            m_bwriteSate[index] = true;
        }
        else
        {
            Get_ParaSetValue(sys_para1,nValue,false);
            if(sys_para1->nType==0)
                sValue =  QString().sprintf("%x",nValue);
            else
                sValue =  QString("%1").arg(nValue);

            emit SetParaValue(sys_para1->pPara,sValue);
            emit sin_Operate(g_sysuser->User,"","本机", List2.at(index),sys_para1->pPara->VName +" 写入 0 " + "，执行关闭操作.",QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),0);
            Update_ButtonState(button,nSwitch,true);

            m_bwriteSate[index] = false;
        }
        m_nlock[nSwitch] = 0;

    }
    else
    {
        QMessageBox::information(this,"系统信息","请检查配置["+List2.at(index)+"]");
    }
}


void SysDebug::on_pBtn_Operate1_clicked()
{
   on_writeSwitch(PARA_OPERATE_01_ON,0,ui->pBtn_Operate1);
}

void SysDebug::on_pBtn_Operate2_clicked()
{
    on_writeSwitch(PARA_OPERATE_02_ON,1,ui->pBtn_Operate2);
}

void SysDebug::on_pBtn_Operate3_clicked()
{
    on_writeSwitch(PARA_OPERATE_03_ON,2,ui->pBtn_Operate3);
}

void SysDebug::on_pBtn_Operate4_clicked()
{
     on_writeSwitch(PARA_OPERATE_04_ON,3,ui->pBtn_Operate4);
}

void SysDebug::on_pBtn_Operate5_clicked()
{
     on_writeSwitch(PARA_OPERATE_05_ON,4,ui->pBtn_Operate5);
}

void SysDebug::on_pBtn_Operate6_clicked()
{
     on_writeSwitch(PARA_OPERATE_06_ON,5,ui->pBtn_Operate6);
}
