#include "deskdockwidget.h"
#include "tool_button.h"

#include <QtCore/QtMath>
#include <QtCore/QPropertyAnimation>

#include <QtWidgets/QDesktopWidget>

#include <QSignalMapper>
#include <QVBoxLayout>
#include<QScreen>
#include <QDebug>
#include <QHBoxLayout>
#include <QScrollBar>
#include <QStandardItemModel>
#include <QTableView>
#include <QHeaderView>

#include "para.h"
#include "globalpara.h"
#include "dlg_write.h"
#include "dlg_writedi.h"


#define TEST_BIT(a, b) a & b
#define HIDE_BORDER 1 //隐藏时显示border
#define CHECK_BORDER 4 //边界检测宽度
#define SHOW_BORDER  2 //显示边界

extern QString GetConfigPath();
extern Conv_PARA* GetMap_ConvPara(QString key);
extern QList<Conv_Para_Sys*> g_sysOpate;
extern SocketsWidget* g_socket ;
extern MainWidget* g_sysWind;
extern USER_PARA* g_sysuser;

FloatingWidget::FloatingWidget(FloatingFeature D, QWidget * parent, Qt::WindowFlags flags)
	: QWidget(parent, flags)
	, m_feature(D)
{
    setWindowFlags(Qt::WindowStaysOnTopHint | Qt::Tool | Qt::FramelessWindowHint);
   // setAttribute(Qt::WA_TranslucentBackground, true);
    setMouseTracking(true);
    setParent(parent);
    //this->setParent(this);


    //load1();
    m_IsVisible = false;
    List1<<" "<<" "<<" "<<" "<<" "<<" "<<" "<<" ";
    initControl();
    Load1();

    connect(this,&FloatingWidget::SetParaValue,g_socket,&SocketsWidget::SetParaValue);
    connect(this,&FloatingWidget::sin_Operate,g_sysWind,&MainWidget::on_Operate);
    m_timerupdate = new QTimer();
    connect(m_timerupdate,&QTimer::timeout,this,&FloatingWidget::FunRefreshValue);
    m_timerupdate->start(300);

    this->setWindowTitle("");
    this->setWindowIcon(QIcon(":/img/Ltd1"));

    InitButtonStyleSheet(pButton_Stop,new QColor(0, 170, 0));
    InitButtonStyleSheet(pButton_Write,new QColor(0, 170, 0));
    InitButtonStyleSheet(pButton_Run,new QColor(0, 170, 0));
    InitButtonStyleSheet(pButton_Hide,new QColor(0, 170, 0));
    this->setStyleSheet("background-color: rgb(237,246,222);");

    setWindowPos1();


}

int FloatingWidget::GetNullRow()
{
    Conv_PARA* para;
    QStandardItemModel* model2 =(QStandardItemModel*)tableView->model();
    int nRows = model2->rowCount();

    int ret = PARA_NUM-1;

    for(int i=0;i<PARA_NUM;i++)
    {
        para = paraData[i];
        if(!para)
        {

             if(i>=nRows)
             {
                 ret = i;
                 break;
             }

            int col = 2;
            QStandardItem* item;
            item = model2->item(i,col);
            if(!item)
            {
                //item =new QStandardItem(para->sValue);
                //model2->setItem(i,col,item);
                ret = i;
                break;
            }
            else
            {
                QString str = item->text().trimmed();
                if(str.length() < 1)
                {
                    ret = i;
                    break;
                }
            }
        }
    }

    return ret;
}

void FloatingWidget::setFloatWin(Conv_PARA *para, int nChannal)
{

    setWindowPos1();

    QString text = "5566;"+ para->Net+QString().sprintf("-%02d:%02d;",para->NetID.toInt(),para->No.toInt())+para->VName;

    QStringList list = text.split(';');
    if(list.count()<3)
        return;
    if(list.at(0) != "5566")
        return;

    QString key = list.at(1);
    QString Val = "";
    QStringList list2;
    Conv_PARA* para1 = GetMap_ConvPara(key);
    int nrow  = GetNullRow();
    if(para1)
    {
        list2.append("5566");
        list2.append(key);
        list2.append(para1->VName);
        list2.append(Val);
        list2.append(para1->Unit);
        InsertPara(list2,nrow);
        paraData[nrow] = para1;

    }
    if(isHidden())
        show();

    Save1();

}


void FloatingWidget::initview()
{
    QTableView* pView = tableView;

    QStringList strList;
    //strList.push_back("序号");
    strList.push_back("参数ID");
    strList.push_back("参数名称");
    strList.push_back("参数值");
    strList.push_back("单位");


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
      pView->setStyleSheet( "QTableView{background-color: rgb(255, 255, 255);"
           "alternate-background-color: rgb(245,245,245);}" );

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

   //int n = mu->fill_table_view(sqlStr,model2,model2->columnCount());
   //QList<QStringList> list = mu->query_sql(sqlStr);
   //model2->setRowCount(list.count());

   int nMaxRow = List1.count();
   model2->setRowCount(nMaxRow);

   QString sid ;
   QString sch ;
   QStandardItem* item;
   for(int i=0;i<nMaxRow;i++)
   {
       //序号
       //sid = QString().sprintf("%02d",i+1);
       //数据项目
       col = 0;
       item = model2->item(i,col);
       if(!item)
       {
           //item =new QStandardItem(List1[i]);
           item =new QStandardItem("");
           model2->setItem(i,col,item);
           item->setTextAlignment(Qt::AlignCenter);
       }
       //数据名称
       col = 1;
       item = model2->item(i,col);
       if(!item)
       {
           item =new QStandardItem("");
           model2->setItem(i,col,item);
           item->setTextAlignment(Qt::AlignCenter);
       }
       //数据值
       col = 2;
       item = model2->item(i,col);
       if(!item)
       {
           item =new QStandardItem(" ");
           model2->setItem(i,col,item);
           item->setTextAlignment(Qt::AlignCenter);
       }
       //数据单位
       col = 3;
       item = model2->item(i,col);
       if(!item)
       {
           item =new QStandardItem("");
           model2->setItem(i,col,item);
           item->setTextAlignment(Qt::AlignCenter);
       }
   }

   pView->setModel(model2);
   pView->setColumnWidth(0,120);
   pView->setColumnWidth(1,200);
   //pView->setColumnWidth(2,1);

   pView->show();

   pView->setContextMenuPolicy(Qt::CustomContextMenu);
   connect(pView,SIGNAL(customContextMenuRequested(QPoint)),this,SLOT(cMenuRequestedPara(QPoint)));
   connect(pView, &QTableView::doubleClicked, this, &FloatingWidget::onDoubleClicked);

   menuViewPara = new QMenu(pView);
   menuViewPara->addAction("粘贴", this, SLOT(ParsteOperate()));
   menuViewPara->addAction("复制", this, SLOT(CopyOpra()));
   menuViewPara->addAction("删除", this, SLOT(DeletOperate()));
   menuViewPara->addSeparator();
   menuViewPara->addAction("保存", this, SLOT(Save1()));
   menuViewPara->addSeparator();
   menuViewPara->addAction("使用说明", this, SLOT(About1()));

   QString  stylelsheet ="QMenu{font: 10pt '微软雅黑';background:rgba(227,248,198,1); border:none;}\
   QMenu::item{padding:3px 32px; color:rgba(51,51,51,1);font-size:12px; }\
   QMenu::item:hover{ background-color:#409CE1;}\
   QMenu::item:selected{background-color:#409CE1;}";

   menuViewPara->setStyleSheet(stylelsheet);

}

void FloatingWidget::ParsteOperate()
{
    QTableView* pView = tableView;
    int nrow = pView->currentIndex().row();
    if(nrow<0)
        return;

    QClipboard *clipboard = QApplication::clipboard();
    QString text = clipboard->text().trimmed();

    QStringList list = text.split(';');
    if(list.count()<3)
        return;
    if(list.at(0) != "5566")
        return;

    QString key = list.at(1);
    QString Val = "";
    QStringList list2;
    Conv_PARA* para = GetMap_ConvPara(key);
    if(para)
    {
        list2.append("5566");
        list2.append(key);
        list2.append(para->VName);
        list2.append(Val);
        list2.append(para->Unit);
        InsertPara(list2,nrow);
        paraData[nrow] = para;
    }

}

void FloatingWidget::DeletOperate()
{

    QTableView* pView = tableView;
    int nrow = pView->currentIndex().row();
    if(nrow<0)
        return;

    QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
    QStandardItem* item = model2->item(nrow,0);
   item->setText("");
   item = model2->item(nrow,1);
   item->setText("");
   item = model2->item(nrow,2);
   item->setText("");
   item = model2->item(nrow,3);
   item->setText("");
   paraData[nrow] = nullptr;
   pView->repaint();
}
void FloatingWidget::Save1()
{
    QString sfile = GetConfigPath()+"/SysInfoPara.ini";
    QSettings settings(sfile,QSettings::IniFormat);

    QTableView* pView = tableView;
    //pView->repaint();
    QStandardItemModel* model =(QStandardItemModel*)tableView->model();
    int rows = model->rowCount();

    settings.setValue(QString("FloatPara/MAX/ROW"),QString("%1").arg(rows));
    for(int i=0;i<rows;i++)
    {
        settings.setValue(QString("FloatPara/ch/NetID_%1").arg(i),model->item(i,0)->text().trimmed());
        settings.setValue(QString("FloatPara/ch/Value_%1").arg(i),model->item(i,2)->text().trimmed());

    }
}


void FloatingWidget::Load1()
{
    QString sfile = GetConfigPath()+"/SysInfoPara.ini";
    QSettings settings(sfile,QSettings::IniFormat);

    QString key;
    QString Val;
    Conv_PARA* para;

    QStringList list2;

    int rows = settings.value(QString("FloatPara/MAX/ROW"),"0").toInt();
    for(int i=0;i<rows;i++)
    {
        list2.clear();
        key = settings.value(QString("FloatPara/ch/NetID_%1").arg(i),"").toString();
        Val = settings.value(QString("FloatPara/ch/Value_%1").arg(i),"").toString();
        para = GetMap_ConvPara(key);
        if(para)
        {
            list2.append("5566");
            list2.append(key);
            list2.append(para->VName);
            list2.append(Val);
            list2.append(para->Unit);
            InsertPara(list2,i);
            paraData[i] = para;
        }
    }
}


void FloatingWidget::InsertPara(QStringList list,int row)
{
    QTableView* pView = tableView;

    QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
    int nRows = model2->rowCount();
    if(row < nRows)
        ;
    else
        model2->setRowCount(nRows+1);

    QString sid ;
    QString sch ;
    int i = row;
    int col = 0;

    QStandardItem* item;

    col = 0;
    item = model2->item(i,col);
    if(!item)
    {
        item =new QStandardItem(list.at(1));
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
    }
    else
    {
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
        item->setText(list.at(1));
    }

    col = 1;
    item = model2->item(i,col);
    if(!item)
    {
        item =new QStandardItem(list.at(2));
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
    }
    else
    {
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
        item->setText(list.at(2));
    }
    col = 3;
    item = model2->item(i,col);
    if(!item)
    {
        item =new QStandardItem(list.at(4));
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
    }
    else
    {
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
        item->setText(list.at(4));
    }
}

void FloatingWidget::FunStart()
{
     if(!RoleWritePermit())
     {
         QMessageBox::information(this,"提示信息:","用户未登录，或者无控制权限！");
         return;
     }

    if(g_sysOpate.count() < 5)
        return;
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

void FloatingWidget::FunStop()
{
    if(!RoleWritePermit())
    {
        QMessageBox::information(this,"提示信息:","用户未登录，或者无控制权限！");
        return;
    }

    if(g_sysOpate.count() < 6)
        return;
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

void FloatingWidget::FunHide()
{
   this->hide();
}

void FloatingWidget::FunRefreshValue()
{
    Conv_PARA* para;
    QStandardItemModel* model2 =(QStandardItemModel*)tableView->model();
    int nRows = model2->rowCount();

    for(int i=0;i<PARA_NUM;i++)
    {
        para = paraData[i];
        if(para)
        {
             if(i>=nRows)
                 break;

            int col = 2;
            QStandardItem* item;
            item = model2->item(i,col);
            if(!item)
            {
                item =new QStandardItem(para->sValue);
                model2->setItem(i,col,item);
            }
            else
            {
                item->setText(para->sValue);
                model2->setItem(i,col,item);
                //item->setText(QString("%1").arg(ncc++));

            }
        }

    }
    tableView->setModel(model2);
    tableView->show();

    lb_title->setText(QString("浮动窗口"));
    if(ncc> 200)
        ncc = 0;
}



void FloatingWidget::initControl()
{
    main_vLayout = new QVBoxLayout(this);
    main_vLayout->setObjectName(QStringLiteral("main_vLayout"));
    horizontalLayout = new QHBoxLayout();
    horizontalLayout->setObjectName(QStringLiteral("horizontalLayout"));
    horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);
    horizontalLayout->addItem(horizontalSpacer);

    hLayoutTop= new QHBoxLayout();
    hLayoutTop->setObjectName(QStringLiteral("hLayoutTop"));
    //hSpacerTop = new QSpacerItem(30, 20,QSizePolicy::Expanding, QSizePolicy::Minimum);
    //hLayoutTop->addItem(hSpacerTop);

    pButton_Run = new QPushButton(this);
    pButton_Run->setObjectName(QStringLiteral("pButton_Run"));
    pButton_Run->setMinimumSize(QSize(75, 30));
    pButton_Run->setText("开机");
    pButton_Run->setStyleSheet("background:white");
    //ui->pushButton->setStyleSheet("background:yellow");

    horizontalLayout->addWidget(pButton_Run);
    QLabel *labelspace= new QLabel("");
    //labelspace->setStyleSheet("background:white");
    labelspace->setMinimumSize(QSize(100, 30));
    horizontalLayout->addWidget(labelspace);

    pButton_Stop = new QPushButton(this);
    pButton_Stop->setObjectName(QStringLiteral("pButton_Stop"));
    pButton_Stop->setMinimumSize(QSize(75, 30));
    pButton_Stop->setText("停机");
    pButton_Stop->setStyleSheet("background:white");
    horizontalLayout->addWidget(pButton_Stop);

    pButton_Hide = new QPushButton(this);
    pButton_Hide->setObjectName(QStringLiteral("pButton_Hide"));
    pButton_Hide->setMinimumSize(QSize(25, 25));
    pButton_Hide->setMaximumSize(QSize(25, 25));
    pButton_Hide->setText("X");
    pButton_Hide->setFlat(true);
    pButton_Hide->setStyleSheet("background:white");
    //horizontalLayout->addWidget(pButton_Hide);

    horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);
    horizontalLayout->addItem(horizontalSpacer_2);
    //参数写入数据项目
    paraWriteLayout = new QVBoxLayout();
    paraWriteLayout->setObjectName(QStringLiteral("paraWriteLayout"));
    //paraWriteLayout->addWidget(lb_title);
    horizontalLayout_2 = new QHBoxLayout();
    horizontalLayout_2->setObjectName(QStringLiteral("horizontalLayout_2"));
    lEdit_Value = new QLineEdit(this);
    lEdit_Value->setObjectName(QStringLiteral("lEdit_Value"));
    lEdit_Value->setMinimumSize(QSize(60, 30));
    lEdit_Value->setStyleSheet("background:white");
    horizontalLayout_2->addWidget(lEdit_Value);
    pButton_Write = new QPushButton(this);
    pButton_Write->setObjectName(QStringLiteral("pButton_Write"));
    pButton_Write->setMinimumSize(QSize(75, 30));
    pButton_Write->setText("写入");
    pButton_Write->setStyleSheet("background:white");
    horizontalLayout_2->addWidget(pButton_Write);
    paraWriteLayout->addLayout(horizontalLayout_2);
    main_vLayout->addLayout(paraWriteLayout);
    lEdit_Value->hide();
    pButton_Write->hide();
    /////////////////////////////////////////////////////////
    tableView = new QTableView(this);
    tableView->setObjectName(QStringLiteral("tableView"));

    lb_title = new QLabel(this);
    lb_title->setObjectName(QStringLiteral("lb_title"));
    lb_title->setMinimumSize(QSize(180, 30));
    lb_title->setText("参数列表");
    lb_title->setAlignment(Qt::AlignCenter);

    QFont safe_1_font = lb_title->font();
    safe_1_font.setPointSize(12);
    safe_1_font.setBold(true);
    lb_title->setFont(safe_1_font);

    hLayoutTop->addWidget(lb_title,1, Qt::AlignHCenter);
    hLayoutTop->addWidget(pButton_Hide,0,Qt::AlignRight  | Qt::AlignTop);
    //main_vLayout->addWidget(pButton_Hide,0,Qt::AlignRight);
    main_vLayout->addLayout(hLayoutTop);
    //main_vLayout->addWidget(lb_title);
    main_vLayout->addWidget(tableView);
    main_vLayout->addLayout(horizontalLayout);
    connect(pButton_Run,&QPushButton::clicked,this,&FloatingWidget::FunStart);
    connect(pButton_Stop,&QPushButton::clicked,this,&FloatingWidget::FunStop);
    connect(pButton_Hide,&QPushButton::clicked,this,&FloatingWidget::FunHide);

    initview();
}


void FloatingWidget::WritePara(int index)
{
    if(index >= PARA_NUM)
        return ;
    Conv_PARA *vpara = paraData[index];
    if(vpara)
    {
        if(vpara->VType.toInt() == 0)
        {
            Dlg_WriteDi*dlg = new Dlg_WriteDi(this);
            dlg->SetPara(vpara);
            QObject::connect(dlg,&Dlg_WriteDi::SetParaValue,g_socket,&SocketsWidget::SetParaValue);
            dlg->exec();
        }
        else
        {
            Dlg_Write*dlg = new Dlg_Write(this);
            dlg->SetPara(vpara);
            QObject::connect(dlg,&Dlg_Write::SetParaValue,g_socket,&SocketsWidget::SetParaValue);
            dlg->exec();
        }
    }
}

void FloatingWidget::onDoubleClicked(const QModelIndex &index)
{
    if(!RoleWritePermit())
        return;

   if(index.row() <0 )
       return ;
   WritePara(index.row());
}

void FloatingWidget::RoleChange()
{

}

void FloatingWidget::load1()
{
    QStringList string_list;

    string_list<<":/newCharacter/btn_0"<<":/newCharacter/btn_1"<<":/newCharacter/btn_2"<<":/newCharacter/btn_3"<<":/newCharacter/btn_1"<<":/newCharacter/btn_2"<<":/newCharacter/btn_3";

    /*
    string_list<<":/toolWidget/tiJian"<<":/toolWidget/muMa"<<":/toolWidget/repair"<<":/toolWidget/qingLi"
        <<":/toolWidget/jiaSu"<<":/toolWidget/expert"<<":/toolWidget/menZhen"<<":/toolWidget/gongNeng"<<":/toolWidget/tiJian"<<":/toolWidget/muMa"<<":/toolWidget/qingLi";
    */
    //QHBoxLayout *button_layout = new QHBoxLayout();

    QVBoxLayout *button_layout = new QVBoxLayout();

    QSignalMapper *signal_mapper = new QSignalMapper(this);
    for(int i=0; i<string_list.size(); i++)
    {
        ToolButton *tool_button = new ToolButton(string_list.at(i));
        button_list.append(tool_button);
        connect(tool_button, SIGNAL(clicked()), signal_mapper, SLOT(map()));
        signal_mapper->setMapping(tool_button, QString::number(i, 10));

        button_layout->addWidget(tool_button, 0, Qt::AlignBottom);
    }
    //connect(signal_mapper, SIGNAL(mapped(QString)), this, SLOT(turnPage(QString)));


    button_layout->addStretch();
    button_layout->setSpacing(4);
    //->setContentsMargins(15, 0, 15, 0);
    button_layout->setContentsMargins(0, 0, 0, 0);

    QVBoxLayout *main_layout = new QVBoxLayout();
    main_layout->addLayout(button_layout);
    main_layout->setSpacing(0);
    main_layout->setContentsMargins(0, 0, 0, 0);

    setLayout(main_layout);
    setFixedHeight(string_list.size()*60);
    is_move = false;

}

void FloatingWidget::MoveWindow(const QPoint & start, const QPoint & end, unsigned int step)
{	

    //qDebug()<<"MoveWindow(): start x:"<<start.x() << "\t"<<"stop x:"<<end.x();

	QPoint distance = end - start;
	QPoint stepPos, stepOne;
	if (end.x() == start.x())
	{
		stepOne.setY(step * (distance.y() > 0 ? 1 : -1));
	}
	else
	{
		stepOne.setX(step * (distance.x() > 0 ? 1 : -1));
	}
	stepPos = stepOne;

	int disLenght = distance.manhattanLength();
	while (stepPos.manhattanLength() <= disLenght)
	{
		move(start + stepPos);
		stepPos += stepOne;
	}
    move(end);
	m_RecoverPosition = start;
}

void FloatingWidget::setDirection(FloatingFeature D)
{
	m_feature = D;
}

void FloatingWidget::paintEvent(QPaintEvent *e)
{
	QPainter p(this);

    QPixmap img(":/img/logo.png");

	p.setBrush(QBrush(img));

	p.setPen(QColor("#b5b4c9"));

    p.drawRoundedRect(0,0,width() - 1,height() - 1, 8, 8);

}

void FloatingWidget::HideDockWidget()
{
	if (m_IsVisible == false)
	{
		return;
	}

	int curHeight = height();
	int curWidth = width();

	QDesktopWidget * desktop = qApp->desktop();
	QRect rect = desktop->screenGeometry(this);

    //qDebug()<<"HideDockWidget() 0 ";

	if (frameGeometry().left() - CHECK_BORDER <= rect.top() 
		&& TEST_BIT(m_feature, LeftArea))
	{
        MoveWindow(pos(), pos() - QPoint(curWidth - HIDE_BORDER, 0));
        // qDebug()<<"HideDockWidget() 1 ";
	}
    else if (frameGeometry().right() + CHECK_BORDER >= rect.right()-10
		&& TEST_BIT(m_feature, RightArea))
	{
        MoveWindow(pos(), pos() + QPoint(curWidth - HIDE_BORDER, 0));
        //qDebug()<<"Move Win:Poit("<<pos().x()<<","<<pos().y()<<")";
        // qDebug()<<"HideDockWidget() 2 ";
	}
	else if (frameGeometry().top() - CHECK_BORDER <= rect.top()
		&& TEST_BIT(m_feature, TopArea))
	{
        MoveWindow(pos(), pos() - QPoint(0, curHeight - HIDE_BORDER));
        //qDebug()<<"HideDockWidget() 3 ";

	}
	else
	{
        m_IsVisible = true;
        //qDebug()<<"HideDockWidget()  4 "<<frameGeometry().right() << CHECK_BORDER<<" "<<rect.right();
	}

    /*
    if (m_IsVisible == true)
	{

		if (m_timer && m_timer->isActive())
		{
			m_timer->stop();
        }
    }*/
    //m_timer->stop();
    m_IsVisible = false;
}

void FloatingWidget::ShowDockWidget()
{

    //return;

    if (m_IsVisible)
	{
		return;
	}
    int curHeight = height();
    int curWidth = width();

	QDesktopWidget * desktop = qApp->desktop();
	QRect rect = desktop->screenGeometry(this);
	QRect frameRect = frameGeometry();

   if (frameRect.left() == m_RecoverPosition.x() - (curWidth - HIDE_BORDER)
		&& TEST_BIT(m_feature, LeftArea))
	{
		MoveWindow(pos(), m_RecoverPosition);
        qDebug() << "ShowDockWidget() 2";
	}
    //else if (frameRect.left() == m_RecoverPosition.x() + (curWidth - HIDE_BORDER)
    //	&& TEST_BIT(m_feature, RightArea))
    else if (frameRect.left() == m_RecoverPosition.x() + (curWidth - HIDE_BORDER)
        && TEST_BIT(m_feature, RightArea))
	{
		MoveWindow(pos(), m_RecoverPosition);
        //qDebug() << "ShowDockWidget() 3";
	}
	else if (frameRect.top() == m_RecoverPosition.y() - (curHeight - HIDE_BORDER)
		&& TEST_BIT(m_feature, TopArea))
	{
		MoveWindow(pos(), m_RecoverPosition);
        //qDebug() << "ShowDockWidget() 4";
	}
	else
	{
        m_IsVisible = true;
        //qDebug() << "ShowDockWidget() 5";
    }

    /*
    if (m_IsVisible == false)
    {

        if (m_timer && (!m_timer->isActive()))
        {
            m_timer->start(300);
        }
        m_IsVisible = true;
    }*/

    //if(!m_timer->isActive())
    //    m_timer->start(300);
    //m_timer->start(300);

     m_IsVisible = true;


}

void FloatingWidget::cMenuRequestedPara(QPoint pos)
{
   if(!RoleConfigPermit())
       return;
   menuViewPara->exec(QCursor::pos());//菜单出现位置为鼠标右键点击的位置}
}

void FloatingWidget::mousePressEvent(QMouseEvent *e)
{
    //qDebug()<<"mousePressEvent(QMouseEvent * event)";
	if (e->button() == Qt::LeftButton)
	{
		m_dragPosition = e->globalPos() - frameGeometry().topLeft();
		e->accept();
	}
}

void FloatingWidget::mouseMoveEvent(QMouseEvent * event)
{
    //qDebug()<<"mouseMoveEvent(QMouseEvent * event)";

    //return ;
	if (event->buttons() & Qt::LeftButton)
	{
		QPoint pos = event->globalPos() - m_dragPosition;

		QDesktopWidget * desktop = qApp->desktop();
		QRect rect = desktop->screenGeometry(QCursor::pos());
		QRect frameRect = frameGeometry();
		if (rect.top() >= pos.y())//修正顶端位置
		{
			pos.setY(rect.top());
		}

		if (rect.left()>= pos.x())//修正左侧位置
		{
			int leftScreenNumber = desktop->screenNumber(pos - QPoint(width(), 0));
			if (desktop->screenGeometry(leftScreenNumber).contains((pos - QPoint(width(), 0))) == false)
			{
				pos.setX(rect.left());
			}
		}

		if (rect.right() <= pos.x() + frameRect.width())//修正右侧位置
		{
			int rightScreenNumber = desktop->screenNumber(pos + QPoint(width(), 0));
			if (desktop->screenGeometry(rightScreenNumber).contains((pos + QPoint(width(), 0))) == false)
			{
				pos.setX(rect.right() - frameRect.width());
			}
		}
        move(pos);

		event->accept();
	}
}

void FloatingWidget::mouseReleaseEvent(QMouseEvent * event)
{
    //qDebug()<<"mousePressEvent(QMouseEvent * event)";
	QWidget::mouseReleaseEvent(event);
}

void FloatingWidget::enterEvent(QEvent * e) 
{
    //qDebug()<<"enterEvent(QEvent * e) ";
	if (m_timer && m_timer->isActive())
	{
		m_timer->stop();
	}

    ShowDockWidget();

	QWidget::enterEvent(e);
}

void FloatingWidget::leaveEvent(QEvent * e) 
{
    //qDebug()<<"leaveEvent(QEvent * e) ";
	QPoint mousePos = mapFromGlobal(QCursor::pos());
	if (rect().contains(mousePos) == false
		&& mousePos.x() != rect().width())
	{
        HideDockWidget();
	}
	else
	{
		if (m_timer == nullptr)
		{
			m_timer = new QTimer(this);
			connect(m_timer, &QTimer::timeout, this, [this]{
				QPoint mousePos = mapFromGlobal(QCursor::pos());
				if (this->rect().contains(mousePos) == false
					&& mousePos.x() != rect().width())
				{
					HideDockWidget();
				}
			});
		}
		m_timer->start(500);
	}

	QWidget::leaveEvent(e);
}

void FloatingWidget::setWindowPos1()
{
    int parentX     = g_sysWind->geometry().x();
    int parentY     = g_sysWind->geometry().y();
    int parentWidth = g_sysWind->geometry().width();
    int parentHeight =g_sysWind->geometry().height();

    m_RecoverPosition = QPoint(parentWidth - width()-SHOW_BORDER - 20,200);
    move(parentWidth - width()-SHOW_BORDER - 20,200);

}
