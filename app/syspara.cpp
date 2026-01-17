#include "syspara.h"
#include "ui_syspara.h"
#include <QScrollBar>
#include <QStandardItemModel>
#include "para.h"
#include "dlg_syspara.h"
#include "socketswidget.h"
#include "globalpara.h"



SysPara::SysPara(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::SysPara)
{
    ui->setupUi(this);
    this->setWindowIcon(QIcon(":/img/Ltd1"));
    connect(this,&SysPara::sin_Operate,g_sysWind,&MainWidget::on_Operate);

    initview();

    DisplayState(m_nFlow,m_nState);
    initTime();
    init_lable(ui->frame);

    InitButtonStyleSheet(ui->pBtn_Reset,new QColor(0, 170, 0));
    InitToolButtonStyleSheet(ui->tBton_A,new QColor(170, 170, 255));
    InitToolButtonStyleSheet(ui->tBton_B,new QColor(255, 255, 127));


    ui->tBton_B->hide();
    ui->tBton_A->hide();

}

SysPara::~SysPara()
{
    delete ui;
}

void SysPara::initview()
{
    QTableView* pView = ui->tView1;

    QStringList strList;

    strList.push_back("故障/告警");
    strList.push_back("来源");

    /*
    strList.push_back("参数ID");
    strList.push_back("默认值");
    strList.push_back("单位");
    strList.push_back("描述");
    */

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
    //pView->horizontalHeader()->setFixedHeight(25); //设置表头的高度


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
      //pView->setStyleSheet( "QTableView{background-color: rgb(255, 255, 255);"
      //     "alternate-background-color: rgb(167, 220, 168);}" );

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

void SysPara::slot_Timer()
{
    ParaseState();

}

void SysPara::cMenuRequested(QPoint pos)
{
    if(RoleConfigPermit())
        menuView1->exec(QCursor::pos());//菜单出现位置为鼠标右键点击的位置}
}

void SysPara::SysCofig()
{
    Dlg_SysPara* dlg = new Dlg_SysPara(this);
    dlg->exec();

}

void SysPara::RoleChange(bool enable)
{

}


void SysPara::initTime()
{
  //tm
    connect(&tm,&QTimer::timeout,this,&SysPara::slot_Timer);
    tm.start(500);
}

void SysPara::DisplayAlarm(QStringList list1,QStringList list2)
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

void SysPara::DisplayState(int flow,int state)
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

void SysPara::on_tBton_A_clicked()
{
    //int m_nFlow=0;
    //int m_nState=0;
    /*
    m_nFlow++;
    if(m_nFlow>2)
        m_nFlow = 0;

    DisplayState(m_nFlow,m_nState);
    Conv_PARA* para;
    for(int i=0;i<g_sysWarn.count();i++)
    {
        para    = g_sysWarn.at(i)->pPara;
        if(para)
        {
            para->nValue = 11;
        }
    }
    */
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

void SysPara::on_tBton_B_clicked()
{
    /*
    m_nState++;
    if(m_nState>2)
        m_nState = 0;

    DisplayState(m_nFlow,m_nState);
    */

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

void SysPara::ParaseState()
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

    //显示参数
    int ncnt = 18;
    if(g_sysPara.count() < ncnt)
        ncnt = g_sysPara.count();
    for(int i=0;i<ncnt;i++)
    {

        if(g_sysPara.at(i)->pPara)
        {
           if(i== SYS_STATE_INDEX)
           {
              int nValue =g_sysPara.at(i)->pPara->nValue;
              QString sta1;

                   //0:停机；1:启动；2:运行；3：待机；4:故障；5:调试
                   switch (nValue) {
                   case 0:
                       sta1 = "停机";
                       break;
                   case 1:
                       sta1 = "启动";
                       break;
                   case 2:
                       sta1 = "运行";
                       break;
                   case 3:
                       sta1 = "待机";
                       break;
                   case 4:
                       sta1 = "故障";
                       break;
                   case 5:
                       sta1 = "调试";
                       break;
                   default:
                       sta1 = QString("状态[%1]").arg(nValue);
                       break;
                   }
                   m_tblable[i]->setText(sta1);


           }
           else if(i== SYS_STATE_MODE)
           {
              int nValue =g_sysPara.at(i)->pPara->nValue;
              QString sta1;
               //1:PQ；2:CV；3：CC；4:VF；5:DP
               switch (nValue) {
               case 1:
                   sta1 = "PQ";
                   break;
               case 2:
                   sta1 = "CV";
                   break;
               case 3:
                   sta1 = "CC";
                   break;
               case 4:
                   sta1 = "VF";
                   break;
               case 5:
                   sta1 = "DP";
                   break;
               default:
                   sta1 = QString("模式[%1]").arg(nValue);
                   break;
               }
               m_tblable[i]->setText(sta1);
           }
           else
               m_tblable[i]->setText(g_sysPara.at(i)->pPara->sValue);
        }
        else
        {
           m_tblable[i]->setText("???");
        }

    }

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
        //para_sys_red->pPara->nValue = 4;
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

void SysPara::on_pBtn_Reset_clicked()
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

void SysPara::init_lable(QFrame* wg)
{
    QString StyleSheet1="QLabel {font:12pt '黑体';color: black;background-color: white;border:1px solid rgb(200, 200, 200);}";
    QString StyleSheet2="QLabel {font:12pt '黑体';color: black;border:1px solid rgb(200, 200, 200); }";

   int minwidth =100;
   int minheght = 40;
    QGridLayout *layout = new QGridLayout;
    QLabel* lable;
    QStringList headerList;
    headerList << QStringLiteral("名称") << QStringLiteral("A相")
               << QStringLiteral("B相") << QStringLiteral("C相")
               << QStringLiteral("单位") //<< QStringLiteral("  ")
               << QStringLiteral("名称")<< QStringLiteral("数值")<< QStringLiteral("单位");
    for(int i=0;i<headerList.count();i++)
    {
        lable = new QLabel(headerList.at(i));
        lable->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding); //设置组件大小可扩展
        lable->setStyleSheet(StyleSheet1);
        lable->setAlignment(Qt::AlignCenter|Qt::AlignLeft);
        lable->setMinimumSize(minwidth,minheght);
        layout->addWidget(lable, 1, i+1);
    }
    QStringList List2;
    List2 << QStringLiteral("交流有功") << QStringLiteral("交流无功")
               << QStringLiteral("功率因数") << QStringLiteral("模块温度")
               << QStringLiteral("柜体温度")<< QStringLiteral("运行状态")
               << QStringLiteral("运行模式");
    for(int i=0;i<List2.count();i++)
    {
        lable = new QLabel(List2.at(i));
        lable->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding); //设置组件大小可扩展
        lable->setStyleSheet(StyleSheet2);
        lable->setAlignment(Qt::AlignCenter|Qt::AlignLeft);
        lable->setMinimumSize(minwidth,minheght);
        layout->addWidget(lable, i+2, 6);
    }

    QStringList Unit1;
    Unit1 << QStringLiteral("V") << QStringLiteral("A")
               << QStringLiteral("Hz") << QStringLiteral("V")
               << QStringLiteral("A")<< QStringLiteral("kW")
               << QStringLiteral("%");
    for(int i=0;i<Unit1.count();i++)
    {
        lable = new QLabel(Unit1.at(i));
        lable->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding); //设置组件大小可扩展
        lable->setStyleSheet(StyleSheet2);
        lable->setAlignment(Qt::AlignCenter|Qt::AlignLeft);
        lable->setMinimumSize(minwidth,minheght);
        layout->addWidget(lable, i+2, 5);
    }

    QStringList List1;
    List1 << QStringLiteral("电网电压") << QStringLiteral("电网电流")
               << QStringLiteral("电网频率") << QStringLiteral("直流电压")
               << QStringLiteral("直流电流")<< QStringLiteral("直流功率")
               << QStringLiteral("系统效率");

    for(int i=0;i<List1.count();i++)
    {
        lable = new QLabel(List1.at(i));
        lable->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding); //设置组件大小可扩展
        lable->setStyleSheet(StyleSheet2);
        lable->setAlignment(Qt::AlignCenter|Qt::AlignLeft);
        lable->setMinimumSize(minwidth,minheght);
        layout->addWidget(lable, i+2, 1);
    }

    QStringList Unit2;
    Unit2 << QStringLiteral("kW") << QStringLiteral("kVar")
               << QStringLiteral("--") << QStringLiteral("℃")
               << QStringLiteral("℃")<< QStringLiteral("--")
               << QStringLiteral("--");
    for(int i=0;i<Unit2.count();i++)
    {
        lable = new QLabel(Unit2.at(i));
        lable->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding); //设置组件大小可扩展
        lable->setStyleSheet(StyleSheet2);
        lable->setAlignment(Qt::AlignCenter|Qt::AlignLeft);
        lable->setMinimumSize(minwidth,minheght);
        layout->addWidget(lable, i+2, 8);
    }

    for(int i=0;i<18;i++)
    {
        lable = new QLabel("???");
        lable->setAlignment(Qt::AlignCenter);
        lable->setMinimumSize(minwidth,minheght);
        lable->setStyleSheet(StyleSheet2);
        m_tblable[i] = lable;
    }
    //显示row
    int row = 2;
    //显示电压
    layout->addWidget(m_tblable[0],row,2);
    layout->addWidget(m_tblable[1],row,3);
    layout->addWidget(m_tblable[2],row,4);
    //显示电压
    row = 3;
    layout->addWidget(m_tblable[3],row,2);
    layout->addWidget(m_tblable[4],row,3);
    layout->addWidget(m_tblable[5],row,4);
    //电网频率
    row = 4;
    layout->addWidget(m_tblable[6],row,2,1,3);
    //电网频率
    row = 5;
    layout->addWidget(m_tblable[7],row,2,1,3);
    //电网频率
    row = 6;
    layout->addWidget(m_tblable[8],row,2,1,3);
    //电网频率
    row = 7;
    layout->addWidget(m_tblable[9],row,2,1,3);
    //电网频率
    row = 8;
    layout->addWidget(m_tblable[10],row,2,1,3);


    //显示row
    row = 2;
    layout->addWidget(m_tblable[11],row,7);
    row = 3;
    layout->addWidget(m_tblable[12],row,7);
    row = 4;
    layout->addWidget(m_tblable[13],row,7);
    //电网频率
    row = 5;
    layout->addWidget(m_tblable[14],row,7);
    //电网频率
    row = 6;
    layout->addWidget(m_tblable[15],row,7);
    //电网频率
    row = 7;
    layout->addWidget(m_tblable[16],row,7);
    //电网频率
    row = 8;
    layout->addWidget(m_tblable[17],row,7);
    wg->setLayout(layout);
    wg->setContentsMargins(0,0,0,0);
    layout->setSpacing(1);

}

