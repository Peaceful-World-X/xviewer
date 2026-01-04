#include "floatingwin.h"
#include "ui_floatingwin.h"

#include "para.h"

#include<QScreen>
#include <QDebug>
#include <QPropertyAnimation>
#include <QHBoxLayout>
#include <QScrollBar>
#include <QStandardItemModel>


#define TEST_BIT(a, b) a & b
#define HIDE_BORDER 1 //隐藏时显示border
#define CHECK_BORDER 4 //边界检测宽度
#define WIN_WIDTH  200 //显示宽度
#define WIN_TOP    200 //显示宽度
#define WIN_BOTTOM  60//最低位置

#define BUTTON_HEIGHT 30        // 按钮高度;
#define BUTTON_WIDTH 30         // 按钮宽度;
#define TITLE_HEIGHT 30         // 标题栏高度;


extern QList<Conv_PARA*> g_sysSpy;
extern QList<Conv_PARA*> g_sysDebug;
extern QList<Conv_PARA*> g_sysWatch;

FloatingWin::FloatingWin(FloatingWin::FloatingFeature D, QWidget *parent, Qt::WindowFlags flags)
    : QWidget(parent, flags),
     //ui(new Ui::FloatingWin),
      m_feature(D)
{
    //ui->setupUi(this);
    this->setWindowIcon(QIcon(":/img/Ltd1"));
    setWindowFlags(Qt::WindowStaysOnTopHint | Qt::Tool | Qt::FramelessWindowHint);

    setMouseTracking(true);
    QScreen *screen=QGuiApplication::primaryScreen ();
    QRect mm=screen->availableGeometry() ;
    screen_width = mm.width();
    screen_height = mm.height();
    //move(screen_width-20,200);

    MoveWindow(QPoint(1619,200),QPoint(1918,200));
    m_IsVisible = false;

    initControl();
    initTime();


}

void FloatingWin::slot_Timer()
{

    QTableView* pView = tableView;


    QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
    if(!model2)
        model2 = new QStandardItemModel();

    int nCount = g_sysWatch.count();

    if(model2->rowCount()!= nCount)
    {
        model2->setRowCount(nCount);
    }
     QStandardItem* item;
    for(int i=0;i<nCount;i++)
    {
        item = model2->item(i,0);
        if(!item)
        {
            item =new QStandardItem();
            model2->setItem(i,0,item);
            item->setTextAlignment(Qt::AlignCenter);
        }
        //item->setText(snet+QString().sprintf("-%02d:%02d",nid,id.toInt()));
        item->setText(g_sysWatch.at(i)->Net+QString().sprintf("-%02d:%02d",g_sysWatch.at(i)->NetID.toInt(),g_sysWatch.at(i)->No.toInt()));

        item = model2->item(i,1);
        if(!item)
        {
            item =new QStandardItem();
            model2->setItem(i,1,item);
            item->setTextAlignment(Qt::AlignLeft);
        }
        item->setText(g_sysWatch.at(i)->VName);


        item = model2->item(i,2);
        if(!item)
        {
            item =new QStandardItem();
            model2->setItem(i,2,item);
            item->setTextAlignment(Qt::AlignCenter);
        }
        item->setText(g_sysWatch.at(i)->sValue);



        item = model2->item(i,3);
        if(!item)
        {
            item =new QStandardItem();
            model2->setItem(i,3,item);
            item->setTextAlignment(Qt::AlignCenter);
        }
        item->setText(g_sysWatch.at(i)->sValue0);

    }
    pView->setModel(model2);
    pView->show();

}


void FloatingWin::paintEvent(QPaintEvent *)
{
    QPainter p(this);

    //QPixmap img(":/img/logo.png");
    //p.setBrush(QBrush(img));

    p.setPen(QColor("#b5b4c9"));
    p.drawRoundedRect(0,0,width() - 1,height() - 1, 8, 8);
}

void FloatingWin::mousePressEvent(QMouseEvent *e)
{
    if (e->button() == Qt::LeftButton)
    {
        m_dragPosition = e->globalPos() - frameGeometry().topLeft();
        e->accept();
    }
}

void FloatingWin::mouseMoveEvent(QMouseEvent *event)
{

    if (event->buttons() & Qt::LeftButton)
    {
        QPoint pos = event->globalPos() - m_dragPosition;

        QDesktopWidget * desktop = qApp->desktop();
        QRect rect = desktop->screenGeometry(QCursor::pos());
        QRect frameRect = frameGeometry();

        /*
        qDebug()<<QString("mouseMoveEvent=>(%1,%2),(%3,%4), frame pos(%5,%6)  frame(%7,%8) ").arg(rect.top()).arg(rect.width()).arg(pos.x()).arg(pos.y())
                  .arg(frameRect.x()).arg(frameRect.y()).arg(frameRect.width()).arg(frameRect.height());
        */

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

        if (pos.y() >=rect.height()- WIN_BOTTOM)//底部位置
        {
            pos.setY(rect.height()- WIN_BOTTOM); //修正底部位置
        }

        move(pos);


        event->accept();
    }


}

void FloatingWin::mouseReleaseEvent(QMouseEvent *event)
{
  QWidget::mouseReleaseEvent(event);
}

void FloatingWin::enterEvent(QEvent *e)
{

    if (m_timer && m_timer->isActive())
    {
        m_timer->stop();
    }

    ShowDockWidget();

    QWidget::enterEvent(e);
}

void FloatingWin::leaveEvent(QEvent *e)
{

    QPoint mousePos = mapFromGlobal(QCursor::pos());
    if (rect().contains(mousePos) == false
        && mousePos.x() != rect().width())
    {
        HideDockWidget();

        qDebug()<<"HideDockWidget()   1";

        //qDebug()<<QString("leaveEvent!Point(%1,%2)").arg(mousePos.x()).arg(mousePos.y());

    }
    else
    {
        qDebug()<<"HideDockWidget()   2";
        if (m_timer == nullptr)
        {
            m_timer = new QTimer(this);
            connect(m_timer, &QTimer::timeout, this, [this]{
                QPoint mousePos = mapFromGlobal(QCursor::pos());
                if (this->rect().contains(mousePos) == false
                    && mousePos.x() != rect().width())
                {
                    HideDockWidget();
                    //qDebug()<<QString("leaveEvent!Point(%1,%2)(m_timer == nullptr)").arg(mousePos.x()).arg(mousePos.y());
                    qDebug()<<"HideDockWidget()   2";
                }
            });
        }
        m_timer->start(500);
    }

    QWidget::leaveEvent(e);

}

void FloatingWin::setDirection(FloatingWin::FloatingFeature D)
{
   m_feature = D;
}
void FloatingWin::getScreen(int &width, int&height)
{
    QScreen *screen=QGuiApplication::primaryScreen ();
    QRect mm=screen->availableGeometry() ;
    width = mm.width();
    height = mm.height();
}

void FloatingWin::initControl()
{
    main_vLayout = new QVBoxLayout(this);
    main_vLayout->setObjectName(QStringLiteral("main_vLayout"));
    horizontalLayout = new QHBoxLayout();
    horizontalLayout->setObjectName(QStringLiteral("horizontalLayout"));
    horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);
    horizontalLayout->addItem(horizontalSpacer);

    pButton_Run = new QPushButton(this);
    pButton_Run->setObjectName(QStringLiteral("pButton_Run"));
    pButton_Run->setMinimumSize(QSize(60, 30));
    pButton_Run->setText("运行");
    pButton_Run->setStyleSheet("background:white");
    //ui->pushButton->setStyleSheet("background:yellow");

    horizontalLayout->addWidget(pButton_Run);

    pButton_Stop = new QPushButton(this);
    pButton_Stop->setObjectName(QStringLiteral("pButton_Stop"));
    pButton_Stop->setMinimumSize(QSize(60, 30));
    pButton_Stop->setText("停止");
    pButton_Stop->setStyleSheet("background:white");
    horizontalLayout->addWidget(pButton_Stop);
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
    pButton_Write->setMinimumSize(QSize(60, 30));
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
    lb_title->setMinimumSize(QSize(0, 30));
    lb_title->setText("数据项:");
    lb_title->setStyleSheet("background:rgb(245,245,245)");

    main_vLayout->addWidget(lb_title);
    main_vLayout->addWidget(tableView);
    main_vLayout->addLayout(horizontalLayout);

    initview();

}

void FloatingWin::initview()
{
    QTableView* pView = tableView;

    QStringList strList;
    strList.push_back("参数ID");
    strList.push_back("参数名称");
    strList.push_back("当前值");
    strList.push_back("写入值");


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

   pView->setModel(model2);
   model2->setRowCount(0);
   pView->setColumnWidth(0,60);
   pView->setColumnWidth(1,80);
   pView->setColumnWidth(2,50);

   pView->show();
}

void FloatingWin::initTime()
{
  //tm
    connect(&tm,&QTimer::timeout,this,&FloatingWin::slot_Timer);
    tm.start(300);
}



void FloatingWin::HideDockWidget()
{
    if (m_IsVisible == false)
    {
        return;
    }

    m_IsVisible = false;

    int curHeight = height();
    int curWidth = width();

    QDesktopWidget * desktop = qApp->desktop();
    QRect rect = desktop->screenGeometry(this);

    if (frameGeometry().left() - CHECK_BORDER <= rect.top()
        && TEST_BIT(m_feature, LeftArea))
    {
        MoveWindow(pos(), pos() - QPoint(curWidth - HIDE_BORDER, 0));
    }
    else if (frameGeometry().right() + CHECK_BORDER >= rect.right()
        && TEST_BIT(m_feature, RightArea))
    {
        MoveWindow(pos(), pos() + QPoint(curWidth - HIDE_BORDER, 0));
    }
    else if (frameGeometry().top() - CHECK_BORDER <= rect.top()
        && TEST_BIT(m_feature, TopArea))
    {
        MoveWindow(pos(), pos() - QPoint(0, curHeight - HIDE_BORDER));
    }
    else
    {
        this->activateWindow();

        m_IsVisible = true;
    }

    if (m_IsVisible == false)
    {
        if (m_timer && m_timer->isActive())
        {
            m_timer->stop();
        }
    }
}

void FloatingWin::ShowDockWidget()
{
    qDebug()<<"ShowDockWidget()   1";
    if (m_IsVisible)
    {
        return;
    }
    qDebug()<<"ShowDockWidget()   2";

    m_IsVisible = true;

    int curHeight = height();
    int curWidth = width();

    QDesktopWidget * desktop = qApp->desktop();
    QRect rect = desktop->screenGeometry(this);
    QRect frameRect = frameGeometry();

    if (frameRect.left() == m_RecoverPosition.x() - (curWidth - HIDE_BORDER)
        && TEST_BIT(m_feature, LeftArea))
    {
        MoveWindow(pos(), m_RecoverPosition);
    }
    else if (frameRect.left() == m_RecoverPosition.x() + (curWidth - HIDE_BORDER)
        && TEST_BIT(m_feature, RightArea))
    {
        MoveWindow(pos(), m_RecoverPosition);
    }
    else if (frameRect.top() == m_RecoverPosition.y() - (curHeight - HIDE_BORDER)
        && TEST_BIT(m_feature, TopArea))
    {
        MoveWindow(pos(), m_RecoverPosition);
    }
    else
    {
        qDebug()<<"ShowDockWidget()   3";
        m_IsVisible = false;
    }

}

void FloatingWin::MoveWindow(const QPoint &start, const QPoint &end, unsigned int step)
{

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

