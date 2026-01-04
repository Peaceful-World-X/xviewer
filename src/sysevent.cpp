#include "sysevent.h"
#include "ui_sysevent.h"
#include "chEventcfg.h"
#include "globalpara.h"

SysEvent::SysEvent(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::SysEvent)
{
    ui->setupUi(this);
    this->setWindowIcon(QIcon(":/img/Ltd1"));
    initview1();
    initview2();

    p = new QProcess(this);
    connect(p , SIGNAL(readyReadStandardOutput()) , this , SLOT(on_readoutput()));
    connect(p , SIGNAL(readyReadStandardError()) , this , SLOT(on_readerror()));
    connect(this,SIGNAL(signsEventSave()),this,SLOT(EventSave()));
    connect(this,&SysEvent::sin_Operate,g_sysWind,&MainWidget::on_Operate);

    readEventxml();

    LoadIcon();
    LoadProductid();

    DisplayWin(II_EVENT_INFO);


    ui->dTEdit1->setDateTime(QDateTime::fromString(QDateTime::currentDateTime().toString("yyyy-MM-dd 00:00:00"),"yyyy-MM-dd hh:mm:ss"));
    ui->dTEdit2->setDateTime(QDateTime::fromString(QDateTime::currentDateTime().toString("yyyy-MM-dd 23:59:59"),"yyyy-MM-dd hh:mm:ss"));

    InitButtonStyleSheet(ui->pBtn_ReadEnvent,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_ReadEnventlog,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_ReadOPerationlog,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pButton_find,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pButton_clear,new QColor(0, 170, 0));

    InitEditStyleSheet(ui->lEdit_Product);
    InitEditStyleSheet(ui->lEdit_Time);
}

SysEvent::~SysEvent()
{
    delete ui;
}


void SysEvent::LoadIcon()
{
    ////(F-E-S-N)  F 故障 E 告警 S 事件 N 异常 (1 2 3 4) 命令码 0x74
    ///
    iconType[0].addFile(":/ate/ico/circle_gray.ico");
    iconType[1].addFile(":/ate/ico/circle_red.ico");
    iconType[2].addFile(":/ate/ico/circle_yellow.ico");
    iconType[3].addFile(":/ate/ico/circle_grery.ico");
    iconType[4].addFile(":/ate/ico/circle_gray.ico");
}

void SysEvent::DisplayWin(int ntype)
{
    if(ntype==0)
    {
        ui->tView1->show();
        ui->wg_log->hide();
    }
    else
    {
        ui->wg_log->show();
        ui->tView1->hide();
    }
}
void SysEvent::initview1()
{
    QTableView* pView = ui->tView1;

    pView->setIconSize(QSize(20,20));

    QStringList strList;
    strList.push_back("序号");
    strList.push_back("类别");  //(F-E-S-N)  F 故障 E 告警 S 事件 N 异常 (1 2 3 4) 命令码 0x74
    strList.push_back("日期");
    strList.push_back("时间");
    strList.push_back("事件代码");
    strList.push_back("事件信息");
    strList.push_back("检索号");
    strList.push_back("备注");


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
   model2->setRowCount(100);

   //pView->setColumnWidth(0,60);
   //pView->setColumnWidth(4,60);
   //pView->setColumnWidth(5,180);
   //pView->setColumnWidth(6,60);

   pView->show();

   pView->setContextMenuPolicy(Qt::CustomContextMenu);
   connect(pView,SIGNAL(customContextMenuRequested(QPoint)),this,SLOT(cMenuRequested1(QPoint)));

   menuView1 = new QMenu(pView);
   menuView1->addAction("事件代码", this, SLOT(EventCofig()));
   menuView1->addSeparator();
   menuView1->addAction("打开目录", this, SLOT(EventPath()));
   menuView1->addSeparator();
   menuView1->addAction("打开事件记录", this, SLOT(EventLoad()));
   menuView1->addSeparator();
   ////(F-E-S-N)  F 故障 E 告警 S 事件 N 异常 (1 2 3 4) 命令码 0x74
   menuView1->addAction("显示故障", this, SLOT(DisplayFault()));
   menuView1->addAction("显示告警", this, SLOT(DisplayAlarm()));
   menuView1->addAction("显示事件", this, SLOT(DisplayEvent()));
   menuView1->addAction("显示异常", this, SLOT(DisplayNormal()));
   menuView1->addSeparator();
   menuView1->addAction("全部事件", this, SLOT(DisplayAll()));

   pView->setStyleSheet("QTableView { font: 10pt '微软雅黑';}");

   pView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
   //pView->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
   pView->setColumnWidth(0,60);

   QString  stylelsheet ="QMenu{font: 10pt '微软雅黑';background:rgba(227,248,198,1); border:none;}\
   QMenu::item{padding:3px 32px; color:rgba(51,51,51,1);font-size:12px; }\
   QMenu::item:hover{ background-color:#409CE1;}\
   QMenu::item:selected{background-color:#409CE1;}";

   menuView1->setStyleSheet(stylelsheet);




}

void SysEvent::DisplayFault()
{
   DisplayType(1);
}


void SysEvent::DisplayAlarm()
{
   DisplayType(2);
}

void SysEvent::DisplayEvent()
{
  DisplayType(3);
}

void SysEvent::DisplayNormal()
{
   DisplayType(4);
}

void SysEvent::DisplayAll()
{
    DisplayType(0);
}

void SysEvent::RoleChange(bool enable)
{

}

void SysEvent::DisplayType(int ntype)
{
    QTableView* pView = ui->tView1;

    int nCount = 0;
    //nCount = m_EventRecord.count();

    if(ntype ==0)
        nCount = m_EventRecord.count();
    else
    {
        nCount = 0;
        for(int i=0;i<m_EventRecord.count();i++)
        {
            if(ntype == m_EventRecord[i].chType)
            {
               nCount++;
            }
        }
    }


    QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
    model2->setRowCount(0);

    model2->setRowCount(nCount);

    QStandardItem* item;
    int col = 0;
    int nrow =0;
    EVENT_Record d1;
    for(int i=0;i<m_EventRecord.count();i++)
    {
        d1 = m_EventRecord[i];
        if(ntype)
        {
            if(ntype != m_EventRecord[i].chType)
                continue;
        }

        //序号
        col = 0;
        item = model2->item(nrow,col);
        if(!item)
        {
            item = new QStandardItem(iconType[0],"");
            item->setTextAlignment(Qt::AlignCenter);
            model2->setItem(nrow,col,item);
        }
        item->setText(QString("%1").arg(i+1));
        if(d1.chType>=0 && d1.chType<=4)
        {
            item->setIcon(iconType[d1.chType]);
        }
        //类别
        col = 1;
        item = model2->item(nrow,col);
        if(!item)
        {
            item = new QStandardItem("");
            item->setTextAlignment(Qt::AlignCenter);
            model2->setItem(nrow,col,item);
        }
        //(F-E-S-N)  F 故障 E 告警 S 事件 N 异常 (1 2 3 4) 命令码 0x74
        item->setText(d1.sType);
        //日期
        col = 2;
        item = model2->item(nrow,col);
        if(!item)
        {
            item = new QStandardItem("");
            item->setTextAlignment(Qt::AlignCenter);
            model2->setItem(nrow,col,item);
        }
        item->setText(d1.sDate);

        //时间
        col = 3;
        item = model2->item(nrow,col);
        if(!item)
        {
            item = new QStandardItem("");
            item->setTextAlignment(Qt::AlignCenter);
            model2->setItem(nrow,col,item);
        }
        item->setText(d1.sTime);
        //事件代码
        col = 4;
        item = model2->item(nrow,col);
        if(!item)
        {
            item = new QStandardItem("");
            item->setTextAlignment(Qt::AlignCenter);
            model2->setItem(nrow,col,item);
        }
        item->setText(QString("%1").arg(d1.ev_id));

        //事件信息
        col = 5;
        item = model2->item(nrow,col);
        if(!item)
        {
            item = new QStandardItem("");
            item->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
            model2->setItem(nrow,col,item);
        }
        item->setText(QString("%1").arg(d1.sname));
        //索引号
        col = 6;
        item = model2->item(nrow,col);
        if(!item)
        {
            item = new QStandardItem("");
            item->setTextAlignment(Qt::AlignCenter );
            model2->setItem(nrow,col,item);
        }
        item->setText(QString("%1").arg(d1.ev_index));
        //说明
        col = 7;
        item = model2->item(nrow,col);
        if(!item)
        {
            item = new QStandardItem("");
            item->setTextAlignment(Qt::AlignLeft  | Qt::AlignVCenter);
            model2->setItem(nrow,col,item);
        }
        item->setText(d1.sDesc);
        nrow++;

    }
    pView->setModel(model2);
    pView->show();

}

void SysEvent::initview2()
{
    QTableView* pView = ui->tView2;

    pView->setIconSize(QSize(20,20));

    QStringList strList;
    strList.push_back("序号");
    strList.push_back("时间");
    strList.push_back("操作人员");
    strList.push_back("日志类别");
    strList.push_back("日志信息");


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
   model2->setRowCount(100);

   //pView->setColumnWidth(0,60);
   //pView->setColumnWidth(1,150);
   //pView->setColumnWidth(2,100);
   //pView->setColumnWidth(3,140);

   pView->show();

   pView->setContextMenuPolicy(Qt::CustomContextMenu);
   connect(pView,SIGNAL(customContextMenuRequested(QPoint)),this,SLOT(cMenuRequested2(QPoint)));

   menuView2 = new QMenu(pView);
   menuView2->addAction("设置 ...", this, SLOT(EventCofig()));
   menuView2->addSeparator();
   menuView2->addAction("目录", this, SLOT(EventPath()));
   menuView2->addSeparator();
   menuView2->addAction("打开事件记录", this, SLOT(EventLoad()));
   //menuView1->addAction("保存", this, SLOT(EventSave()));

   pView->setStyleSheet("QTableView { font: 10pt '微软雅黑';}");
   pView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
   pView->setColumnWidth(0,60);

}

void SysEvent::updateView()
{
    QTableView* pView = ui->tView1;

    QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
    model2->setRowCount(m_EventRecord.count());

    QStandardItem* item;
    int col = 0;
    EVENT_Record d1;
    for(int i=0;i<m_EventRecord.count();i++)
    {

         d1 = m_EventRecord[i];
        //序号
        col = 0;
        item = model2->item(i,col);
        if(!item)
        {
            item = new QStandardItem(iconType[0],"");
            item->setTextAlignment(Qt::AlignCenter);
            model2->setItem(i,col,item);
        }
        item->setText(QString("%1").arg(i+1));
        if(d1.chType>=0 && d1.chType<=4)
        {
            item->setIcon(iconType[d1.chType]);
        }
        //类别
        col = 1;
        item = model2->item(i,col);
        if(!item)
        {
            item = new QStandardItem("");
            item->setTextAlignment(Qt::AlignCenter);
            model2->setItem(i,col,item);
        }
        //(F-E-S-N)  F 故障 E 告警 S 事件 N 异常 (1 2 3 4) 命令码 0x74
        item->setText(d1.sType);

        /*
        if(d1.chType ==1 )
            item->setData(QColor(Qt::gray), Qt::BackgroundRole);
        else if(d1.chType ==2 )
            item->setData(QColor(Qt::green), Qt::BackgroundRole);
        else if(d1.chType ==3 )
                item->setData(QColor(Qt::red), Qt::BackgroundRole);
        else if(d1.chType ==4 )
            item->setData(QColor(Qt::blue), Qt::BackgroundRole);
        else
            item->setData(QColor(Qt::yellow), Qt::BackgroundRole);
            */

        //日期
        col = 2;
        item = model2->item(i,col);
        if(!item)
        {
            item = new QStandardItem("");
            item->setTextAlignment(Qt::AlignCenter);
            model2->setItem(i,col,item);
        }
        item->setText(d1.sDate);

        //时间
        col = 3;
        item = model2->item(i,col);
        if(!item)
        {
            item = new QStandardItem("");
            item->setTextAlignment(Qt::AlignCenter);
            model2->setItem(i,col,item);
        }
        item->setText(d1.sTime);
        //事件代码
        col = 4;
        item = model2->item(i,col);
        if(!item)
        {
            item = new QStandardItem("");
            item->setTextAlignment(Qt::AlignCenter);
            model2->setItem(i,col,item);
        }
        item->setText(QString("%1").arg(d1.ev_id));

        //事件信息
        col = 5;
        item = model2->item(i,col);
        if(!item)
        {
            item = new QStandardItem("");
            item->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
            model2->setItem(i,col,item);
        }
        item->setText(QString("%1").arg(d1.sname));
        //索引号
        col = 6;
        item = model2->item(i,col);
        if(!item)
        {
            item = new QStandardItem("");
            item->setTextAlignment(Qt::AlignCenter );
            model2->setItem(i,col,item);
        }
        item->setText(QString("%1").arg(d1.ev_index));
        //说明
        col = 7;
        item = model2->item(i,col);
        if(!item)
        {
            item = new QStandardItem("");
            item->setTextAlignment(Qt::AlignLeft  | Qt::AlignVCenter);
            model2->setItem(i,col,item);
        }
        item->setText(d1.sDesc);

    }
    pView->setModel(model2);
}
EVENT_INFO SysEvent::GetEventInfo(int index)
{
    EVENT_INFO info;
    for(int i=0;i<m_EventDb.count();i++)
    {
        if(m_EventDb[i].index == index)
        {
            info = m_EventDb[i];
            return info;
        }
    }

    return info;
}

void SysEvent::on_pBtn_ReadEnvent_clicked()
{
    DisplayWin(II_EVENT_INFO);
    m_EventRecord.clear();
    int nStart = 0;
    int nRecord = 200;
    int nSpan   = 100;
    int n = ui->cmBoxCount->currentIndex();
    if(n == 0)
        nRecord = 200;
    else if(n == 1)
        nRecord = 500;
    else
        nRecord = 47007;

    emit signsEnventCmd(nStart,nRecord,nSpan);
    ui->lEdit_Time->setText(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));
    p->start("systeminfo");
}

void SysEvent::on_pBtn_ReadEnventlog_clicked()
{
    EventLoad();
}

void SysEvent::on_EventData(QList<EV_D1> list, int nstart, int nrows)
{
  EV_D1 d1;
  EVENT_Record record;
  EVENT_INFO info;
  for(int i=0;i<list.count();i++)
  {
      d1 = list[i];
      info = GetEventInfo(d1.ev_id);
      record.ParaseEvent(info,d1);
      m_EventRecord.push_back(record);
  }
  list.clear();
  updateView();

  //emit signsEventSave();
}

void SysEvent::on_readoutput()
{
   /*
    QByteArray qba = process.readAllStandardOutput();
    QTextCodec* pTextCodec = QTextCodec::codecForName("System");
    assert(pTextCodec != nullptr);
    QString str = pTextCodec->toUnicode(qba);
    */
    p->waitForFinished();

    QByteArray qba = p->readAllStandardOutput();
    QTextCodec* pTextCodec = QTextCodec::codecForName("System");
    QString str =  pTextCodec->toUnicode(qba);
    QStringList list1 = str.split("\r\n");
    QString str2="";
    QString str3="";
    for(int i=0;i<list1.count();i++)
    {
        str2 = list1.at(i);
        if(str2.indexOf("ID",0) > -1)
        {
            i=list1.count()+1;
            break;
        }
        else
        {
          str2="";
        }
    }
    if(str2 != "")
    {
        int n1  = str2.indexOf(":");
        if(n1>=0)
        {
            n1 += 1;
           str3 =  str2.right(str2.length()-n1);
           str3 = str3.trimmed();
        }
    }
    if(str3!="")
    {
        ui->lEdit_Product->setText(str3); //将输出信息读取到编辑框
        SavedProductid();
    }
}

void SysEvent::on_readerror()
{
    QMessageBox::information(0, "Error", p->readAllStandardError().data()); //弹出信息框提示错误信息
}


void SysEvent::cMenuRequested1(QPoint pos)
{
   menuView1->exec(QCursor::pos());//菜单出现位置为鼠标右键点击的位置}
}

void SysEvent::cMenuRequested2(QPoint pos)
{
   //menuView2->exec(QCursor::pos());//菜单出现位置为鼠标右键点击的位置}
}

void SysEvent::EventCofig()
{

    ChEventCfg* dlg = new ChEventCfg(this);
    if(dlg->exec() == QDialog::Accepted)
    {

        readEventxml();
    }
}
void SysEvent::EventLoad()
{

    QString path = GetEventLogPath();
    QString fileName = QFileDialog::getOpenFileName(this, tr("事件记录文件对话框"), path, tr("事件文件( * log);;事件文件(* log)"));

    if(fileName.length() < 1)
        return;

    QDir dir;
    if(!dir.exists(fileName))
    {
        QMessageBox::information(this,"提示信息","事件记录文件不存在！");
        return ;
    }

    DisplayWin(II_EVENT_INFO);

    m_EventRecord.clear();
    EVENT_Record rd;

    static QMutex mutex;
    mutex.lock();
    QFile file(fileName);
    if (file.open(QIODevice::ReadOnly))
    {
        QTextStream out(&file);
        QStringList tempOption = out.readAll().split("\r\n");
        file.close();

        for (int i = 0; i < tempOption.count(); i++)
        {
            if(i==0) //文件头
            {
                if(tempOption.at(i) != "事件记录")
                {
                    mutex.unlock();
                    QMessageBox::information(this,"提示信息","事件记录文件错误，未知格式的文件。");
                    return;
                }
                continue;

            }
            else if(i==1) //机器编号
            {
                QStringList tempbar = tempOption.at(i).split("：");
                if(tempbar.count() < 2)
                {
                    mutex.unlock();
                    QMessageBox::information(this,"提示信息","事件记录文件错误，未知格式的文件。");
                    return;
                }
                ui->lEdit_Product->setText(tempbar.at(1));
                continue;
            }
            else if(i==2) //时间
            {
                QStringList tempbar = tempOption.at(i).split("：");
                if(tempbar.count() < 2)
                {
                    mutex.unlock();
                    QMessageBox::information(this,"提示信息","事件记录文件错误，未知格式的文件。");
                    return;
                }
                ui->lEdit_Time->setText(tempbar.at(1));
                continue;
            }
            else if(i==3) //列信息
            {
                QStringList tempbar = tempOption.at(i).split(",");
                if(tempbar.count() != 9)
                {
                    mutex.unlock();
                    QMessageBox::information(this,"提示信息","事件记录文件错误，未知格式的文件。");
                    return;
                }
                continue;
            }
            QStringList tempbar = tempOption.at(i).split(",");

            QString temps;
            //tempbar.removeLast();   // last is empty item
            //evs = QString("%1,%2,%3,%4,%5,%6,%7,%8,%9").arg(i).arg(rd.chType).arg(rd.sType).arg(rd.sDate).arg(rd.sTime).arg(rd.ev_id).arg(rd.sname).arg(rd.ev_index).arg(rd.sDesc);

            if (tempbar.size() ==9)
            {
                temps = tempbar[1];
                rd.chType = temps.toInt();
                rd.sType = tempbar.at(2);
                rd.sDate = tempbar.at(3);
                rd.sTime = tempbar.at(4);
                temps = tempbar[5];
                rd.ev_id = temps.toInt();
                rd.sname = tempbar.at(6);
                temps = tempbar[7];
                rd.ev_index = temps.toInt();
                rd.sDesc = tempbar.at(8);
                m_EventRecord.push_back(rd);
            }
        }
    }
    mutex.unlock();

    updateView();
}

void SysEvent::EventSave()
{
   /*
    StandardButton QMessageBox::question(QWidget *parent,
                                         const QString &title,
                                         const QString &text,
                                         StandardButtons buttons = StandardButtons( Yes | No ),
                                         StandardButton defaultButton = NoButton)
                                         */
    int ret = QMessageBox::question(this, "事件记录","是否保存事件记录？",QMessageBox::Yes|QMessageBox::No);
    if(ret != QMessageBox::Yes)
        return;

   QString stime = ui->lEdit_Time->text().trimmed();

   QDateTime tm;
   if(stime!="")
       tm = QDateTime::fromString(stime,"yyyy-MM-dd hh:mm:ss");
   else
       tm = QDateTime::currentDateTime();
   QString sfile1 = GetEventLogPath()+"/Event_"+tm.toString("yyyyMMdd_hhmmss")+".log";

   QString path = GetEventLogPath();
   QString filename = QFileDialog::getSaveFileName(this, tr("保存事件记录"), sfile1, tr("事件文件( * log);;事件文件(* log)"));

   if(filename.length() < 1)
       return;


   static QMutex mutex;
   mutex.lock();

   QFile::remove(filename);

   QFile file(filename);
   if (file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text))
   {
       QString strCurTime = QDateTime::currentDateTime().toString("yyyy/MM/dd hh:mm:ss");
       QTextStream in(&file);
       //机器编号
       QString strf1 = QString(u8"事件记录").arg(ui->lEdit_Product->text().trimmed());
       in << strf1 << '\n';
       //机器编号
       QString strMessage = QString(u8"机器编号：%1").arg(ui->lEdit_Product->text().trimmed());
       in << strMessage << '\n';
       //记录时间
       QString strTime = QString(u8"记录时间：%1").arg(ui->lEdit_Time->text().trimmed());
       in << strTime << '\n';
       //标题
       QString strhead ="序号,类别编号,类别名称,日期,时间,事件代码,事件信息,检索号,备注";
       in << strhead << '\n';
       //事件信息
       EVENT_Record rd;
       QString evs;
       for(int i=0;i<m_EventRecord.count();i++)
       {
           rd = m_EventRecord[i];

           evs = QString("%1,%2,%3,%4,%5,%6,%7,%8,%9").arg(i).arg(rd.chType).arg(rd.sType).arg(rd.sDate).arg(rd.sTime).arg(rd.ev_id).arg(rd.sname).arg(rd.ev_index).arg(rd.sDesc);
           in << evs << '\n';

       }
       file.close();
   }
   mutex.unlock();
}

void SysEvent::EventPath()
{

    QString strFilePath = "file:///" + GetEventLogPath();
    QDesktopServices::openUrl(QUrl(strFilePath));

}

void SysEvent::readEventxml()
{

    QString filename= GetConfigPath()+"/EventCfg.xml";
    EVENT_INFO tmpInfo;
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly|QIODevice::Text))
    {
    return;
    }
    //清除缓冲
    m_EventDb.clear();

    QDomDocument doc;  //xml格式文件
    if (!doc.setContent(&file))
    {
    file.close();
    return;
    }
    file.close();
    QDomElement root = doc.documentElement(); //节点 ALL
    if (!root.isNull())
    {
        QDomNode node_a = root.firstChild(); //节点DATA
        while (!node_a.isNull())
        {
            QDomElement node_all = node_a.toElement(); //QDomnode转成QDomElement
            if (!node_all.isNull())
            {

                tmpInfo.clear(); //清空
                tmpInfo.sname = node_all.attribute("sname","");
                tmpInfo.sDesc = node_all.attribute("sDesc","");
                tmpInfo.index = node_all.attribute("index","0").toInt();
                tmpInfo.type = node_all.attribute("type","0").toInt();
                tmpInfo.sType = node_all.attribute("sType","");

                m_EventDb.push_back(tmpInfo);
            }
            node_a = node_a.nextSibling();       //读取下一个DATA节点
        }
    }
}

void SysEvent::LoadProductid()
{

    QString sfile = GetConfigPath() + "product.ini";
    QSettings settings(sfile, QSettings::IniFormat);

    QString sproduct =  settings.value("SYSTEM/PRODUCT/ID","N/A").toString();

    g_sysuser->MachineCode = sproduct;
    ui->lEdit_Product->setText(sproduct.trimmed());


}

void SysEvent::SavedProductid()
{
    QString sfile = GetConfigPath() + "product.ini";
    QSettings settings(sfile, QSettings::IniFormat);

    QString sproduct = ui->lEdit_Product->text().trimmed();

    settings.setValue("SYSTEM/PRODUCT/ID",sproduct);

}

void SysEvent::on_pBtn_ReadOPerationlog_clicked()
{
    DisplayWin(II_EVENT_LOG);
    QustLog(ui->dTEdit1->dateTime(),ui->dTEdit2->dateTime(),200);
}

void SysEvent::PermitClearLog(int nclear)
{
    if(nclear)
    {
        ui->pButton_clear->setVisible( true);
        ui->pBtn_ReadOPerationlog->setVisible(true);
        DisplayWin(II_EVENT_LOG);
    }
    else
    {
        ui->pButton_clear->setVisible( false);
        ui->pBtn_ReadOPerationlog->setVisible(false);
        DisplayWin(II_EVENT_INFO);
    }

}

void SysEvent::on_pButton_find_clicked()
{
    DisplayWin(II_EVENT_LOG);
    QustLog(ui->dTEdit1->dateTime(),ui->dTEdit2->dateTime(),200);
}

void SysEvent::QustLog(QDateTime dt1,QDateTime dt2,int nCount)
{

    QString tmp1="";


    //tmp1 = "SELECT devname,host,Operater,tTime,log1,log2 from `Operate_log` ";

    tmp1 = QString("SELECT id,tTime,Operater,log1,log2 from `Operate_log` where tTime between '%1' and '%2'").arg(dt1.toString("yyyy-MM-dd hh:mm:ss")).arg(dt2.toString("yyyy-MM-dd hh:mm:ss"));

    QString sqlStr=tmp1;
    QStandardItemModel* model= (QStandardItemModel*)ui->tView2->model();
    Mysql_Util* mu = new Mysql_Util();
    mu->fill_table_view(sqlStr,model,model->columnCount());
    delete mu;

    for(int i=0;i<model->rowCount();i++)
    {
        model->item(i,4)->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    }

}

void SysEvent::on_pButton_clear_clicked()
{
    //清空日志
    if(RoleConfigPermit())
    {
        //emit logtable();
        g_sysWind->logtable();
        QustLog(ui->dTEdit1->dateTime(),ui->dTEdit2->dateTime(),200);
    }
}
