#include "waveplot.h"
#include "ui_waveplot.h"
#include "dlg_plot.h"
#include "para.h"
#include <QSettings>
#include <QVector>
#include <QTimer>
#include <QTime>
#include "globalpara.h"



#define II_WAVE_TIME_LONG    1000    //显示波形长度 单位分钟
#define II_MAXPOINT_WVAE     1900000

//QList<W_POINT*> wpt_data[12];

WavePlot::WavePlot(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::WavePlot)
{
    ui->setupUi(this);
    this->setWindowIcon(QIcon(":/img/Ltd1"));

    setFocusPolicy(Qt::StrongFocus);
    installEventFilter(this);

    LoadColorCfg();
    Init_XAix();
    Init_Plot(ui->wg2);
    for(int i=0;i<MAX_WAVE_NUM;i++)
    {
         InitPlotLine(i);
    }

    connect(&m_tm,&QTimer::timeout,this,&WavePlot::newWavePlot);
    connect(this,&WavePlot::sig_AutoRecord,this,&WavePlot::Slot_AutoRecord);
    SetCtrlPtr();
    initYAix();
    SetAixX(0,m_nDisplayUnit);

    QCustomPlot *plot =  ui->wg2;

    m_linetn[0] = new XxwTraceLine(plot,false,XxwTraceLine::VerticalLine);//直线
    m_linetn[1] = new XxwTraceLine(plot,true,XxwTraceLine::VerticalLine);//直线
    m_linetn[2] = new XxwTraceLine(plot,false,XxwTraceLine::HorizonLine);//直线
    m_linetn[3] = new XxwTraceLine(plot,true,XxwTraceLine::HorizonLine);//直线

    m_xnTracer[0] = new XxwTracer(plot, XxwTracer::XAxisTracer,false);//x1轴
    m_xnTracer[1] = new XxwTracer(plot, XxwTracer::XAxisTracer,false);//x2轴
    m_xnTracer[2] = new XxwTracer(plot, XxwTracer::YAxisTracer,false);//y1轴
    m_xnTracer[3] = new XxwTracer(plot, XxwTracer::YAxisTracer,false);//y轴

    ui->lEdit_AutoRecord->hide();
    ui->lEdit_Point->hide();
    ui->hScrollBarPlot->hide();
    InitStyleSheet();
    UpdateButtonColor();

    inti_realtime_plot();

    /*
    InitButtonStyleSheet(ui->pBtn_run,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_stop,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_Zoom_min,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_Zoom_Large,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_Zoom_left,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_Zoom_right,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_lubo,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_SetAix,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pButton_Save,new QColor(0, 170, 0));
    */

    ui->cmdBox_line->setCurrentIndex(1);
    InitIcon();

    m_srocordstate = " 00:00:00";
    ui->lb_lubotime->setVisible(false);
    ui->pBtn_lubo->setVisible(false);
    //ui->lb_timetype->setVisible(false);
    ui->cmdBox_line->setVisible(false);

    m_customGroup = new QButtonGroup(this);
    m_RdTime1  = ui->rButton_1;
    m_RdTime2  = ui->rButton_2;
    m_customGroup->addButton(m_RdTime1 ,0);
    m_customGroup->addButton(m_RdTime2 ,1);
    connect(m_customGroup,SIGNAL(buttonToggled(int, bool)), this, SLOT(on_bgGroup_toggled(int, bool)));

    m_RdTime2->setChecked(true);


}

void WavePlot::on_bgGroup_toggled(int id, bool state)
{

    qDebug() << m_customGroup->checkedId();
    qDebug() << id;

    switch(m_customGroup->checkedId())
    {
    case 0:
        m_nAixType = 0;
        break;
    case 1:
        m_nAixType = 1;
        break;
    case 2:
        m_nAixType = 0;
        break;
    }


    MakePlot_Hash2();
    //SetTimeLablePos(ui->wg2,m_nAixType);
}

void WavePlot::InitIcon()
{
    /*
    QIcon icon_start;
    QIcon icon_stop;
    QIcon icon_add;
    QIcon icon_sub;
    QIcon icon_left;
    QIcon icon_right;
     */
    icon_start.addPixmap(QPixmap(":/img/start"));
    icon_stop.addPixmap(QPixmap(":/img/pause"));
    icon_add.addPixmap(QPixmap(":/img/add"));
    icon_sub.addPixmap(QPixmap(":/img/sub3"));
    icon_left.addPixmap(QPixmap(":/img/left"));
    icon_right.addPixmap(QPixmap(":/img/right"));
    icon_record.addPixmap(QPixmap(":/img/record"));
    ui->pBtn_run->setIcon(icon_start);
    ui->pBtn_stop->setIcon(icon_stop);
    ui->pBtn_Zoom_min->setIcon(icon_add);
    ui->pBtn_Zoom_Large->setIcon(icon_sub);
    ui->pBtn_Zoom_left->setIcon(icon_left);
    ui->pBtn_Zoom_right->setIcon(icon_right);
    ui->pBtn_lubo->setIcon(icon_record);

    ui->pBtn_run->setText("");
    ui->pBtn_stop->setText("");
    ui->pBtn_Zoom_min->setText("");
    ui->pBtn_Zoom_Large->setText("");
    ui->pBtn_Zoom_left->setText("");
    ui->pBtn_Zoom_right->setText("");


}

void WavePlot::InitStyleSheet()
{
    InitButtonStyleSheet(ui->pBtn_run,nullptr);
    InitButtonStyleSheet(ui->pBtn_stop,nullptr);
    InitButtonStyleSheet(ui->pBtn_Zoom_min,nullptr);
    InitButtonStyleSheet(ui->pBtn_Zoom_Large,nullptr);
    InitButtonStyleSheet(ui->pBtn_Zoom_left,nullptr);
    InitButtonStyleSheet(ui->pBtn_Zoom_right,nullptr);
    InitButtonStyleSheet(ui->pBtn_lubo,nullptr);
    InitButtonStyleSheet(ui->pBtn_SetAix,nullptr);
    InitButtonStyleSheet(ui->pButton_Save,nullptr);
    InitEditStyleSheet(ui->lEdit_Ymin);
    InitEditStyleSheet(ui->lEdit_Ymax);

    QFont font("微软雅黑",10); //使用微软雅黑字体，大小为14，加粗并斜体
    font.setBold(true);
    ui->pBtn_run->setFont(font);
    ui->pBtn_stop->setFont(font);
    ui->pBtn_Zoom_min->setFont(font);
    ui->pBtn_Zoom_Large->setFont(font);
    ui->pBtn_Zoom_left->setFont(font);
    ui->pBtn_Zoom_right->setFont(font);
    ui->pBtn_lubo->setFont(font);
    ui->pBtn_SetAix->setFont(font);
    ui->pButton_Save->setFont(font);
    ui->lEdit_Ymin->setFont(font);
    ui->lEdit_Ymax->setFont(font);



}

void WavePlot::inti_realtime_plot()
{
    //QHBoxLayout *bottom_layout = new QHBoxLayout();
    statusBar= new QStatusBar(this);
    ui->verticalLayout_2->addWidget(statusBar);
    statusBar->setStyleSheet("color:green;background-color: rgb(135,206,235);");
    statusBar->setMaximumHeight(30);

    customPlot = ui->wg3;
    customPlot->addGraph(); // blue line
    customPlot->graph(0)->setPen(QPen(QColor(40, 110, 255)));
    customPlot->addGraph(); // red line
    customPlot->graph(1)->setPen(QPen(QColor(255, 110, 40)));
    customPlot->addGraph(); // red line
    customPlot->graph(2)->setPen(QPen(QColor(105, 210, 140)));
    customPlot->addGraph(); // red line
    customPlot->graph(3)->setPen(QPen(QColor(105, 0, 180)));
    customPlot->addGraph(); // red line
    customPlot->graph(4)->setPen(QPen(QColor(0, 0, 214)));
    customPlot->addGraph(); // red line
    customPlot->graph(5)->setPen(QPen(QColor(125, 215, 0)));
    customPlot->addGraph(); // red line
    customPlot->graph(6)->setPen(QPen(QColor(176, 223, 255)));
    customPlot->addGraph(); // red line
    customPlot->graph(7)->setPen(QPen(QColor(210, 180, 255)));
    customPlot->addGraph(); // red line
    customPlot->graph(8)->setPen(QPen(QColor(125, 104, 130)));
    customPlot->addGraph(); // red line
    customPlot->graph(9)->setPen(QPen(QColor(210, 225, 160)));
    customPlot->addGraph(); // red line
    customPlot->graph(10)->setPen(QPen(QColor(175, 234, 190)));
    customPlot->addGraph(); // red line
    customPlot->graph(11)->setPen(QPen(QColor(125, 10, 0)));

    QSharedPointer<QCPAxisTickerTime> timeTicker(new QCPAxisTickerTime);
    timeTicker->setTimeFormat("%h:%m:%s");
    customPlot->xAxis->setTicker(timeTicker);
    customPlot->axisRect()->setupFullAxesBox();
    customPlot->yAxis->setRange(-7.2, 7.2);

    // make left and bottom axes transfer their ranges to right and top axes:
    connect(customPlot->xAxis, SIGNAL(rangeChanged(QCPRange)), customPlot->xAxis2, SLOT(setRange(QCPRange)));
    connect(customPlot->yAxis, SIGNAL(rangeChanged(QCPRange)), customPlot->yAxis2, SLOT(setRange(QCPRange)));

    // setup a timer that repeatedly calls MainWindow::realtimeDataSlot:
    //connect(&dataTimer, SIGNAL(timeout()), this, SLOT(realtimeDataSlot()));
    //dataTimer.start(0); // Interval 0 means to refresh as fast as possible

    customPlot->axisRect()->setBackground(QBrush(QColor(240,249,223)));//背景黑色
    customPlot->xAxis->grid()->setPen(QPen(QColor(180, 180, 180), 1, Qt::PenStyle::DashLine));//网格白色虚线
    customPlot->yAxis->grid()->setPen(QPen(QColor(180, 180, 180), 1, Qt::PenStyle::DashLine));//网格白色虚线
    customPlot->xAxis->grid()->setSubGridPen(QPen(QColor(50, 50, 50), 1, Qt::DotLine));//网格浅色点线
    customPlot->yAxis->grid()->setSubGridPen(QPen(QColor(50, 50, 50), 1, Qt::DotLine));//网格浅色点线
    customPlot->xAxis->grid()->setSubGridVisible(false);//显示x轴子网格线
    customPlot->yAxis->grid()->setSubGridVisible(false);//显示要轴子网格线
    customPlot->xAxis->grid()->setZeroLinePen(QPen(Qt::black));//x轴0线颜色白色
    customPlot->yAxis->grid()->setZeroLinePen(QPen(Qt::black));//y轴0线颜色白色
    customPlot->setBackground(QBrush(QColor(240,249,223)));

    customPlot->xAxis2->ticker()->setTickCount(Tick_XAix_COUNT);//主刻度
    customPlot->xAxis2->ticker()->setTickStepStrategy(QCPAxisTicker::tssReadability);//可读性优于设置
    customPlot->xAxis->ticker()->setTickCount(Tick_XAix_COUNT);//主刻度
    customPlot->xAxis->ticker()->setTickStepStrategy(QCPAxisTicker::tssReadability);//可读性优于设置
    customPlot->yAxis->ticker()->setTickCount(Tick_YAix_COUNT);//主刻度
    customPlot->yAxis->ticker()->setTickStepStrategy(QCPAxisTicker::tssReadability);//可读性优于设置
#if PLOT_WAVE_01
    customPlot->hide();
    statusBar->hide();
#endif

#if PLOT_WAVE_02
    customPlot->hide();
    statusBar->hide();
#endif


}


void WavePlot::realtimepop()
{
    customPlot = ui->wg3;
    long nx = customPlot->graph(0)->data()->size();
    long nsize = 2000000;
    if(nx > nsize)
    {

        nx = nx - nsize;
        if(nx > 2)
        {
            nx -= 1;
            //time.addMSecs(nx);
            int nGraphy = 0;
            customPlot->graph(nGraphy)->data().data()->remove(customPlot->graph(nGraphy)->data().data()->at(0)->key,customPlot->graph(nGraphy)->data().data()->at(0+nx)->key);
            nGraphy = 1;
            customPlot->graph(nGraphy)->data().data()->remove(customPlot->graph(nGraphy)->data().data()->at(0)->key,customPlot->graph(nGraphy)->data().data()->at(0+nx)->key);
            nGraphy = 2;
            customPlot->graph(nGraphy)->data().data()->remove(customPlot->graph(nGraphy)->data().data()->at(0)->key,customPlot->graph(nGraphy)->data().data()->at(0+nx)->key);
            nGraphy = 3;
            customPlot->graph(nGraphy)->data().data()->remove(customPlot->graph(nGraphy)->data().data()->at(0)->key,customPlot->graph(nGraphy)->data().data()->at(0+nx)->key);
            nGraphy = 4;
            customPlot->graph(nGraphy)->data().data()->remove(customPlot->graph(nGraphy)->data().data()->at(0)->key,customPlot->graph(nGraphy)->data().data()->at(0+nx)->key);
            nGraphy = 5;
            customPlot->graph(nGraphy)->data().data()->remove(customPlot->graph(nGraphy)->data().data()->at(0)->key,customPlot->graph(nGraphy)->data().data()->at(0+nx)->key);
            nGraphy = 6;
            customPlot->graph(nGraphy)->data().data()->remove(customPlot->graph(nGraphy)->data().data()->at(0)->key,customPlot->graph(nGraphy)->data().data()->at(0+nx)->key);
            nGraphy = 7;
            customPlot->graph(nGraphy)->data().data()->remove(customPlot->graph(nGraphy)->data().data()->at(0)->key,customPlot->graph(nGraphy)->data().data()->at(0+nx)->key);
            nGraphy = 8;
            customPlot->graph(nGraphy)->data().data()->remove(customPlot->graph(nGraphy)->data().data()->at(0)->key,customPlot->graph(nGraphy)->data().data()->at(0+nx)->key);
            nGraphy = 9;
            customPlot->graph(nGraphy)->data().data()->remove(customPlot->graph(nGraphy)->data().data()->at(0)->key,customPlot->graph(nGraphy)->data().data()->at(0+nx)->key);
            nGraphy = 10;
            customPlot->graph(nGraphy)->data().data()->remove(customPlot->graph(nGraphy)->data().data()->at(0)->key,customPlot->graph(nGraphy)->data().data()->at(0+nx)->key);
            nGraphy = 11;
            customPlot->graph(nGraphy)->data().data()->remove(customPlot->graph(nGraphy)->data().data()->at(0)->key,customPlot->graph(nGraphy)->data().data()->at(0+nx)->key);

        }
    }
}


void WavePlot::realtimeDataSlot()
{
    realtimepop();

#if PLOT_WAVE_02
    return;
#endif

    customPlot = ui->wg3;
    static QTime time(QTime::currentTime());
    static long n_timereg = (time.hour() * 60 + time.minute() ) * 60;
    // calculate two new data points:
    n_timereg  = 0;
    double x1 = time.elapsed();
    double key = x1 /1000.0 + n_timereg; // time elapsed since start of demo, in seconds
    static double lastPointKey = 0;
    if (key-lastPointKey > 0.002) // at most add point every 2 ms
    {
      // add data to lines:
        lastPointKey = key ;
        //for(int i=0;i<1000;i++)
        {
          customPlot->graph(0)->addData(key, qSin(key)+qrand()/(double)RAND_MAX*0.5*qSin(key/0.3843));
          customPlot->graph(1)->addData(key, qCos(key)+qrand()/(double)RAND_MAX*0.5*qSin(key/0.4364));
          customPlot->graph(2)->addData(key, -2+qCos(key)+qrand()/(double)RAND_MAX*0.5*qSin(key/0.5104));
          customPlot->graph(3)->addData(key, qCos(key)+qrand()/(double)RAND_MAX*0.5*qSin(key/0.2164));
          customPlot->graph(4)->addData(key, 4+qCos(key)+qrand()/(double)RAND_MAX*0.5*qSin(key/0.7184));
          customPlot->graph(5)->addData(key, qSin(key)+qrand()/(double)RAND_MAX*1*qSin(key/0.3843));
          customPlot->graph(6)->addData(key, qCos(key)+qrand()/(double)RAND_MAX*0.5*qSin(key/0.4364));
          customPlot->graph(7)->addData(key, -3+qCos(key)+qrand()/(double)RAND_MAX*0.5*qSin(key/0.5104));
          customPlot->graph(8)->addData(key, qCos(key)+qrand()/(double)RAND_MAX*0.5*qSin(key/0.9964));
          customPlot->graph(9)->addData(key, qSin(key)+qrand()/(double)RAND_MAX*0.5*qSin(key/0.3843));
          customPlot->graph(10)->addData(key, qCos(key)+qrand()/(double)RAND_MAX*0.5*qSin(key/0.6364));
          customPlot->graph(11)->addData(key, -5+qCos(key)+qrand()/(double)RAND_MAX*0.5*qSin(key/0.7104));
          // rescale value (vertical) axis to fit the current data:
          //ui->customPlot->graph(0)->rescaleValueAxis();
          //ui->customPlot->graph(1)->rescaleValueAxis(true);
          //key =  key + 0.00001 * i;
           lastPointKey = key ;
        }
    }

    // make key axis range scroll with the data (at a constant range size of 8):
    //m_nSpan2 = 20 默认
    customPlot->xAxis->setRange(key, m_nSpan2 , Qt::AlignRight);
    customPlot->replot();

    // calculate frames per second:
    static double lastFpsKey;
    static int frameCount;
    ++frameCount;
    if (key-lastFpsKey > 2) // average fps over 2 seconds
    {
     statusBar->showMessage(
            QString("%1 FPS, Total Data points: %2")
            .arg(frameCount/(key-lastFpsKey), 0, 'f', 0)
            .arg(customPlot->graph(0)->data()->size())
            , 0);
      lastFpsKey = key;
      frameCount = 0;
    }
}

void WavePlot::SetButtonColor(QPushButton *button,QColor color)
{

    QString str1 = QString("background-color: rgb(%1, %2, %3);").arg(color.red()).arg(color.green()).arg(color.blue());
    QString str2 = QString("QPushButton{%1;border:1px groove gray;border-radius:4px;padding:1px 4px;border-style: outset;} \
                           QPushButton:hover{background-color:rgb(229, 241, 251); color: black;}\
                           QPushButton:pressed{background-color:rgb(204, 228, 247);border-style: inset;}").arg(str1);



                           button->setStyleSheet(str2);;;
    button->setMinimumSize(30,25);
}

WavePlot::~WavePlot()
{
    m_plotrtdata.ClearHash();
    delete ui;
}

//label_ax1
void WavePlot::initYAix()
{
    ui->lEdit_Ymin->setText(QString("%1").arg(m_aixrang.y1));
    ui->lEdit_Ymax->setText(QString("%1").arg(m_aixrang.y2));

    SetAixY();
}



void WavePlot::SetCtrlPtr()
{
    int i=0;
    m_chbox[i++] = ui->ck_Ch_1;
    m_chbox[i++] = ui->ck_Ch_2;
    m_chbox[i++] = ui->ck_Ch_3;
    m_chbox[i++] = ui->ck_Ch_4;
    m_chbox[i++] = ui->ck_Ch_5;
    m_chbox[i++] = ui->ck_Ch_6;
    m_chbox[i++] = ui->ck_Ch_7;
    m_chbox[i++] = ui->ck_Ch_8;
    m_chbox[i++] = ui->ck_Ch_9;
    m_chbox[i++] = ui->ck_Ch_10;
    m_chbox[i++] = ui->ck_Ch_11;
    m_chbox[i++] = ui->ck_Ch_12;

     i=0;
     m_ledit[i++] = ui->lEdit_CH_1;
     m_ledit[i++] = ui->lEdit_CH_2;
     m_ledit[i++] = ui->lEdit_CH_3;
     m_ledit[i++] = ui->lEdit_CH_4;
     m_ledit[i++] = ui->lEdit_CH_5;
     m_ledit[i++] = ui->lEdit_CH_6;
     m_ledit[i++] = ui->lEdit_CH_7;
     m_ledit[i++] = ui->lEdit_CH_8;
     m_ledit[i++] = ui->lEdit_CH_9;
     m_ledit[i++] = ui->lEdit_CH_10;
     m_ledit[i++] = ui->lEdit_CH_11;
     m_ledit[i++] = ui->lEdit_CH_12;
     i=0;
     m_pBtnDele[i++] = ui->pBtn_Del_1;
     m_pBtnDele[i++] = ui->pBtn_Del_2;
     m_pBtnDele[i++] = ui->pBtn_Del_3;
     m_pBtnDele[i++] = ui->pBtn_Del_4;
     m_pBtnDele[i++] = ui->pBtn_Del_5;
     m_pBtnDele[i++] = ui->pBtn_Del_6;
     m_pBtnDele[i++] = ui->pBtn_Del_7;
     m_pBtnDele[i++] = ui->pBtn_Del_8;
     m_pBtnDele[i++] = ui->pBtn_Del_9;
     m_pBtnDele[i++] = ui->pBtn_Del_10;
     m_pBtnDele[i++] = ui->pBtn_Del_11;
     m_pBtnDele[i++] = ui->pBtn_Del_12;

     i=0;
     m_pBtnChPara[i++] = ui->pBtn_Ch_1;
     m_pBtnChPara[i++] = ui->pBtn_Ch_2;
     m_pBtnChPara[i++] = ui->pBtn_Ch_3;
     m_pBtnChPara[i++] = ui->pBtn_Ch_4;
     m_pBtnChPara[i++] = ui->pBtn_Ch_5;
     m_pBtnChPara[i++] = ui->pBtn_Ch_6;
     m_pBtnChPara[i++] = ui->pBtn_Ch_7;
     m_pBtnChPara[i++] = ui->pBtn_Ch_8;
     m_pBtnChPara[i++] = ui->pBtn_Ch_9;
     m_pBtnChPara[i++] = ui->pBtn_Ch_10;
     m_pBtnChPara[i++] = ui->pBtn_Ch_11;
     m_pBtnChPara[i++] = ui->pBtn_Ch_12;

     i=0;
     m_pBthit[i++]    = ui->ptn_Select_1;
     m_pBthit[i++]    = ui->ptn_Select_2;
     m_pBthit[i++]    = ui->ptn_Select_3;
     m_pBthit[i++]    = ui->ptn_Select_4;
     m_pBthit[i++]    = ui->ptn_Select_5;
     m_pBthit[i++]    = ui->ptn_Select_6;
     m_pBthit[i++]    = ui->ptn_Select_7;
     m_pBthit[i++]    = ui->ptn_Select_8;
     m_pBthit[i++]    = ui->ptn_Select_9;
     m_pBthit[i++]    = ui->ptn_Select_10;
     m_pBthit[i++]    = ui->ptn_Select_11;
     m_pBthit[i++]    = ui->ptn_Select_12;

     //
     for(int i=0;i<MAX_WAVE_NUM;i++)
     {
         connect(m_chbox[i],SIGNAL(stateChanged(int)),this,SLOT(OncbxChanged()));
         connect(m_pBtnDele[i],SIGNAL(clicked()),this,SLOT(OnpBtnDeleteClick()));
         connect(m_pBtnChPara[i],SIGNAL(clicked()),this,SLOT(OnpBtnChPara()));
         connect(m_pBthit[i],SIGNAL(clicked()),this,SLOT(OnpBtnChHit()));

         m_pBtnDele[i]->setText("×");
         InitEditStyleSheet(m_ledit[i]);
         InitButtonStyleSheet(m_pBtnDele[i],nullptr);
          m_pBtnDele[i]->setMinimumSize(25,25);
          m_pBthit[i]->setMinimumSize(25,25);
          m_chbox[i]->setText("");

          //m_pBthit[i]->setStyleSheet("QPushButton { font: 14pt '微软雅黑';}");
          //m_ledit[i]->setStyleSheet("QLineEdit { font: 10pt '微软雅黑';}");

          m_ledit[i]->setFont(QFont("微软雅黑",9));
     }


}

void WavePlot::UpdateButtonColor()
{

    for(int i=0;i<12;i++)
    {
        SetButtonColor(m_pBtnChPara[i],m_plotpara[i].color);
        SetButtonTextColor(m_pBthit[i],m_plotpara[i].color,m_bHit[i]);
    }
}

void WavePlot::SetButtonTextColor(QPushButton *button,QColor color,bool bhit)
{

    if(bhit)
    {
        QString str1 = QString("background-color: rgb(%1, %2, %3);").arg(color.red()).arg(color.green()).arg(color.blue());
        QString str2 = QString("QPushButton{font: 10pt '微软雅黑';%1;border:1px groove gray;border-radius:4px;padding:1px 4px;border-style: outset;} \
                               QPushButton:hover{background-color:rgb(229, 241, 251); color: black;}\
                               QPushButton:pressed{background-color:rgb(204, 228, 247);border-style: inset;}").arg(str1);
                               button->setStyleSheet(str2);;;
    }
    else
    {
        QString str1 = QString("background-color: rgba(%1, %2, %3, 0);").arg(color.red()).arg(color.green()).arg(color.blue());
        QString str2 = QString("QPushButton{font: 10pt '微软雅黑';%1;border:1px groove gray;border-radius:4px;padding:1px 4px;border-style: outset;} \
                               QPushButton:hover{background-color:rgb(229, 241, 251); color: black;}\
                               QPushButton:pressed{background-color:rgb(204, 228, 247);border-style: inset;}").arg(str1);
                               button->setStyleSheet(str2);;;
    }
    button->setMinimumSize(25,25);
}
void WavePlot::OnpBtnChHit()
{
    //颜色设置
    QPushButton * pbtn = (QPushButton*)sender();
    int index  = pbtn->objectName().right(pbtn->objectName().length()-11).toInt();
    index = index-1;

    if(m_bHit[index])
        m_bHit[index] = false;
    else
        m_bHit[index] = true;

    SetButtonTextColor(m_pBthit[index],m_plotpara[index].color,m_bHit[index]);
    OnpHitLine(index,m_bHit[index]);
    SetPlotLine(index);

}

void WavePlot::OnpHitLine(int index,int bhit)
{
    QCPGraph *pgraph = m_plotpara[index].pgraph;
    if(pgraph)
    {
        QPen pen = pgraph->pen();
        int wid1 = pen.width();
        if(bhit)
            pen.setWidth(4);
        else
            pen.setWidth(1);
        pgraph->setPen(pen);
    }
    customplot->replot(QCustomPlot::rpQueuedReplot);
    //customPlot->replot(QCustomPlot::rpQueuedReplot)
}

void WavePlot::LoadColorCfg()
{

    QString sfile = GetConfigPath()+"/WaveColor.ini";
    QSettings settings(sfile, QSettings::IniFormat);

    int r,g,b;
    for(int i=0;i<12;i++)
    {
        m_plotpara[i].lv = settings.value(QString("Para/PLOT/lv_%1").arg(i),"1.00").toDouble();
        m_plotpara[i].offset = settings.value(QString("Para/PLOT/offset_%1").arg(i),"0.00").toDouble();
        r = settings.value(QString("Color/PLOT/red_%1").arg(i),"0").toInt();
        g = settings.value(QString("Color/PLOT/green_%1").arg(i),"0").toInt();
        b = settings.value(QString("Color/PLOT/blue_%1").arg(i),"0").toInt();
        m_plotpara[i].color.setRgb(r,g,b);
    }
    m_aixrang.y1 = settings.value(QString("AIX/PLOT/y1"),"-2000").toDouble();
    m_aixrang.y2 = settings.value(QString("AIX/PLOT/y2"),"2000").toDouble();

}

void WavePlot::SaveColorCfg()
{
    QString sfile = GetConfigPath()+"/WaveColor.ini";

    qDebug()<<"path: "<< sfile;
    QSettings settings(sfile,QSettings::IniFormat);

    for(int i=0;i<12;i++)
    {
        settings.setValue(QString("Para/PLOT/lv_%1").arg(i),QString("%1").arg(m_plotpara[i].lv));
        settings.setValue(QString("Para/PLOT/offset_%1").arg(i),QString("%1").arg(m_plotpara[i].offset));
        settings.setValue(QString("Color/PLOT/red_%1").arg(i),QString("%1").arg(m_plotpara[i].color.red()));
        settings.setValue(QString("Color/PLOT/green_%1").arg(i),QString("%1").arg(m_plotpara[i].color.green()));
        settings.setValue(QString("Color/PLOT/blue_%1").arg(i),QString("%1").arg(m_plotpara[i].color.blue()));
    }

    m_aixrang.y1 = ui->lEdit_Ymin->text().toDouble();
    m_aixrang.y2 = ui->lEdit_Ymax->text().toDouble();


    settings.setValue(QString("AIX/PLOT/y1"),QString("%1").arg(m_aixrang.y1));
    settings.setValue(QString("AIX/PLOT/y2"),QString("%1").arg(m_aixrang.y2));


}

int WavePlot::SavePlotChannel()
{
    QString sfile = GetConfigPath()+"/PlotChannel.ini";
    QSettings settings(sfile,QSettings::IniFormat);

    //PLOT_PARA* para;
    int nReadCh = 0;
    Conv_PARA* para;
    QString tag;
    for(int i=0;i<12;i++)
    {
         para = m_plotpara[i].pPara;
        if(para)
        {
            tag=para->Net+QString().sprintf("-%02d:%02d",para->NetID.toInt(),para->No.toInt());
            settings.setValue(QString("Plot/Channel/tag_%1").arg(i),tag);
            nReadCh++;
        }
        else
        {
            settings.setValue(QString("Plot/Channel/tag_%1").arg(i),"");
        }
    }

    return nReadCh;

}



void WavePlot::LoadPlotChannel()
{

    QString sfile = GetConfigPath()+"/PlotChannel.ini";
    QSettings settings(sfile, QSettings::IniFormat);

    QString tag,Net,NetID,No,VName;

    Conv_PARA* pPara;
    for(int i=0;i<12;i++)
    {
        tag =  settings.value(QString("Plot/Channel/tag_%1").arg(i),"").toString();
        pPara = GetMap_ConvPara(tag);
        if(pPara)
        {
            setWavePlot(pPara,i+1);
        }
    }
}


void WavePlot::SetAixY()
{
    customplot = ui->wg2;
    double ymin,ymax;
    ymin = ui->lEdit_Ymin->text().toDouble();
    ymax = ui->lEdit_Ymax->text().toDouble();

    double ny1 = ymin;
    double ny2 = ymax;
    customplot->yAxis->setRange(ny1,ny2);
    customplot->replot(QCustomPlot::rpQueuedReplot);
}

void WavePlot::on_pBtn_SetAix_clicked()
{   
    SetAixY();

    SaveColorCfg();


}

/**
* @brief 鼠标点击事件
* @param e
*/
//int clickNum = 0; //用于判断是偶数双击还是单数双击
void WavePlot::mousePress(QMouseEvent* e)
{

    QCustomPlot *plot = qobject_cast<QCustomPlot *>(sender());
    if(plot == customplot)
    {
        //确保后续滚轮事件能获取到当前的按键修饰符
        customplot->setFocus(Qt::MouseFocusReason);
        m_istracemove[0] = false;
        m_istracemove[1] = false;
        m_istracemove[2] = false;
        m_istracemove[3] = false;
        /*
         SetTimeLablePos(plot);

         double step = plot->xAxis->range().size();
         step /= 20;
         intTicker->setTickStep(step);
         customplot->xAxis->setTicker( intTicker ) ;
         plot->replot();
         */

    }

}


/**
* @brief 鼠标双击事件
* @param e
*/
void WavePlot::mouseDoubleClick(QMouseEvent* e)
{
    /*
   QCustomPlot *plot = qobject_cast<QCustomPlot *>(sender());
   if(plot == customplot)
   {
       m_istracemove[0] = false;
       m_istracemove[1] = false;
       m_istracemove[2] = false;
       m_istracemove[3] = false;

   }*/

}

void WavePlot::Trace_line(QMouseEvent *e,int x_pos,int y_pos,QCustomPlot *plot)
{

    //像素坐标转成实际的x,y轴的坐标
    float x_val = plot->xAxis->pixelToCoord(x_pos);
    float y_val = plot->yAxis->pixelToCoord(y_pos);
    float xlower = plot->xAxis->range().lower;
    float xupper = plot->xAxis->range().upper;


    int ntrace=0;
    if(m_istrace[ntrace])
    {        
        if(m_istracemove[ntrace])
        {
            m_xnTracer[ntrace]->updatePosition(x_val, y_val,0,0,false,xlower,xupper,1000.0f);
            x_lastval[ntrace] = x_val;
            y_lastval[ntrace] = y_val;
            if(m_xnTracer[ntrace+1])
                m_xnTracer[ntrace+1]->updatePosition(x_lastval[ntrace+1],x_lastval[ntrace+1],x_val, y_val,true,xlower,xupper,1000.0);
        }
    }

    ntrace=1;
   if(m_istrace[ntrace])
   {
       //if(Q_NULLPTR == m_xnTracer[ntrace])
       //    m_xnTracer[ntrace] = new XxwTracer(plot, XxwTracer::XAxisTracer,true);//x2轴
       if(m_istracemove[ntrace])
       {
           m_xnTracer[ntrace]->updatePosition(x_val, y_val,x_lastval[ntrace-1],x_lastval[ntrace-1],true,xlower,xupper,1000.0);
           x_lastval[ntrace] = x_val;
           y_lastval[ntrace] = y_val;
       }
   }
   ntrace=2;
  if(m_istrace[ntrace])
  {
      //if(Q_NULLPTR == m_xnTracer[ntrace])
      //    m_xnTracer[ntrace] = new XxwTracer(plot, XxwTracer::YAxisTracer,false);//y1轴

      if(m_istracemove[ntrace])
      {
          m_xnTracer[ntrace]->updatePosition(x_val, y_val,0,0,false,xlower,xupper,1.0f);
          x_lastval[ntrace] = x_val;
          y_lastval[ntrace] = y_val;
          if(m_xnTracer[ntrace+1])
              m_xnTracer[ntrace+1]->updatePosition(y_lastval[ntrace+1],y_lastval[ntrace+1],x_val, y_val,true,xlower,xupper,1.0);
      }
  }
  ntrace=3;
 if(m_istrace[ntrace])
 {
     //if(Q_NULLPTR == m_xnTracer[ntrace])
     //    m_xnTracer[ntrace] = new XxwTracer(plot, XxwTracer::YAxisTracer,true);//y2轴
     if(m_istracemove[ntrace])
     {
         m_xnTracer[ntrace]->updatePosition(x_val, y_val,y_lastval[ntrace-1],y_lastval[ntrace-1],true,xlower,xupper,1.0);
         x_lastval[ntrace] = x_val;
         y_lastval[ntrace] = y_val;
     }
 }

     /*
    if(Q_NULLPTR == m_linetn[0])
        m_linetn[0] = new XxwTraceLine(plot,false,XxwTraceLine::VerticalLine);//直线
    if(Q_NULLPTR == m_linetn[1])
        m_linetn[1] = new XxwTraceLine(plot,true,XxwTraceLine::VerticalLine);//直线
    if(Q_NULLPTR == m_linetn[2])
        m_linetn[2] = new XxwTraceLine(plot,false,XxwTraceLine::HorizonLine);//直线
    if(Q_NULLPTR == m_linetn[3])
        m_linetn[3] = new XxwTraceLine(plot,true,XxwTraceLine::HorizonLine);//直线
        */

    m_linetn[0]->updatePosition(x_lastval[0], y_lastval[0]);
    m_linetn[1]->updatePosition(x_lastval[1], y_lastval[1]);
    m_linetn[2]->updatePosition(x_lastval[2], y_lastval[2]);
    m_linetn[3]->updatePosition(x_lastval[3], y_lastval[3]);


    plot->replot(QCustomPlot::rpQueuedReplot);//曲线重绘
}


/**
* @brief 鼠标移动事件
* @param e
*/
void WavePlot::mouseMove(QMouseEvent *e)
{
   QCustomPlot *plot = qobject_cast<QCustomPlot *>(sender());
   if(plot == customplot)
   {
       int x_pos = e->pos().x();
       int y_pos = e->pos().y();
       Trace_line(e,x_pos,y_pos,plot);

       SetTimeLablePos(plot,m_nAixType);

       double step = plot->xAxis->range().size();
       step /= 20;
#if PLOT_WAVE_01
       intTicker->setTickStep(step);
       plot->xAxis->setTicker( intTicker ) ;
#endif

#if PLOT_WAVE_02
    //timeTicker->setTickStep(step);
    plot->xAxis->setTicker( timeTicker ) ;
#endif
       plot->replot(QCustomPlot::rpQueuedReplot);
   }
}

/**
* @brief 鼠标移动事件
* @param e
*/
void WavePlot::mouseRelease(QMouseEvent *e)
{
   QCustomPlot *plot = qobject_cast<QCustomPlot *>(sender());
   if(plot == customplot)
   {
       /*
       int x_pos = e->pos().x();
       int y_pos = e->pos().y();
       Trace_line(e,x_pos,y_pos,plot);

       SetTimeLablePos(customplot);
       */
       DisplayLabs(plot);

       //m_tm.start(500);


       qDebug()<<"Event: void WavePlot::mouseRelease(QMouseEvent *e)";

       MakePlot_Hash2();

   }
   customplot->replot(QCustomPlot::rpQueuedReplot);
   DisplayLabs(customplot);
   SetTimeLablePos(ui->wg2,m_nAixType);

}

void WavePlot::keyPressEvent(QKeyEvent *event)
{
    switch(event->key()){
    case Qt::Key_Shift:
        shift_key = KEY_STATE_Press;
        break;
    case Qt::Key_Control:
        ctrl_key = KEY_STATE_Press;
        break;
        break;
    }
}

void WavePlot::keyReleaseEvent(QKeyEvent *event)
{
    switch(event->key()){
    case Qt::Key_Shift:
        shift_key = KEY_STATE_Release;
        break;
    case Qt::Key_Control:
        ctrl_key = KEY_STATE_Release;
        break;
    }

    customplot->replot(QCustomPlot::rpQueuedReplot);
    DisplayLabs(customplot);

    GetHisData();
}

void WavePlot::GetHisData()
{
  ui->lEdit_AutoRecord->setText(QDateTime::currentDateTime().toString("yyyy-dd-mm hh:MM:ss"));
}

void WavePlot::mouseWheel(QWheelEvent *event)
{
    int numDegrees = event->delta();
    numDegrees /= 8;
    int nStep = 50;

    double x = event->x();
    double y = event->y();

    double x1 = customplot->xAxis->range().lower;
    double x2 = customplot->xAxis->range().upper;

    double x3 = customplot->xAxis->pixelToCoord(x);
    double y3 = customplot->yAxis->pixelToCoord(y);

    //ui->pPosInfo->setText(QString("x1=%1,x2=%2;mouse x= %3[%5],y=%4[%6]").arg(x1).arg(x2).arg(x).arg(y).arg(x3).arg(y3));
    double x0 = x2-x1;
    x0 /= nStep;

    double y1 = customplot->yAxis->range().lower;
    double y2 = customplot->yAxis->range().upper;
    double y0 = y2-y1;
    y0 /= nStep;

    //直接读取当前事件的按键修饰符，避免依赖焦点导致的 Shift/Ctrl 状态丢失
    const Qt::KeyboardModifiers mods = event->modifiers();
    const bool ctrlHeld  = mods.testFlag(Qt::ControlModifier) || ctrl_key == KEY_STATE_Press;
    const bool shiftHeld = mods.testFlag(Qt::ShiftModifier)   || shift_key == KEY_STATE_Press;

    if(numDegrees > 0) //向上滚动
    {
        if(ctrlHeld)
        {
            /*
            x1 += x0;
            x2 -= x0;
            customplot->xAxis->setRange(x1,x2);
            */

            int xa = event->pos().x();
            double x = customplot->xAxis->pixelToCoord(xa);
            double x3 = x - x1;
            double x4 = x2 - x;
            double xrang1 = x2-x1;
            double xrang2 =  xrang1 - 2 * x0;
            double lv = xrang2 / xrang1;
            x3 *= lv;
            x4 *= lv;

            x1 = x-x3;
            x2 = x + x4;
            customplot->xAxis->setRange(x1,x2);
            //customplot->replot(QCustomPlot::rpQueuedReplot);

            //customplot->replot(QCustomPlot::rpQueuedReplot);
        }
        else if( shiftHeld)
        {
            y1 += y0;
            y2 -= y0;
            customplot->yAxis->setRange(y1,y2);
            //customplot->replot(QCustomPlot::rpQueuedReplot);
        }
        else
        {
            x1 += x0;
            x2 += x0;
            customplot->xAxis->setRange(x1,x2);
            //customplot->replot(QCustomPlot::rpQueuedReplot);
        }

    }
    else if(numDegrees < 0){ //向下滚动

        if(ctrlHeld)
        {
            //x1 -= x0;
            //x2 += x0;
            //customplot->xAxis->setRange(x1,x2);
            //customplot->replot(QCustomPlot::rpQueuedReplot);

            int xa = event->pos().x();
            double x = customplot->xAxis->pixelToCoord(xa);
            double x3 = x - x1;
            double x4 = x2 - x;
            double xrang1 = x2-x1;
            double xrang2 =  xrang1 + 2 * x0;
            double lv = xrang2 / xrang1;
            x3 *= lv;
            x4 *= lv;

            x1 = x-x3;
            x2 = x + x4;
            customplot->xAxis->setRange(x1,x2);

        }
        else if( shiftHeld)
        {
            y1 -= y0;
            y2 += y0;
            customplot->yAxis->setRange(y1,y2);
            //customplot->replot(QCustomPlot::rpQueuedReplot);
        }
        else
        {
            x1 -= x0;
            x2 -= x0;
            customplot->xAxis->setRange(x1,x2);
            //customplot->replot(QCustomPlot::rpQueuedReplot);
        }

    }
    customplot->replot(QCustomPlot::rpQueuedReplot);
    event->accept();
}


void WavePlot::newWavePlot()
{
  DisplayLabs(ui->wg2);
}


void WavePlot::DisplayLabs(QCustomPlot *plot)
{

    SetTimeLablePos(plot,m_nAixType);
    double step = plot->xAxis->range().size();
    step /= 20;
#if PLOT_WAVE_01
    intTicker->setTickStep(step);
    plot->xAxis->setTicker( intTicker ) ;
#endif

#if PLOT_WAVE_02
    //timeTicker->setTickStep(step);
    plot->xAxis->setTicker( timeTicker ) ;
#endif

    //step = plot->xAxis->range().size();
    //step /= 20;
    QString str ="";
    if(m_nDisplayUnit < 7)
    {
        /*
        if(step<0.01)
            str = QString().sprintf("%0.0fms/div",step * 1000.0f);
        else if(step<0.2)
                str = QString().sprintf("%0.0fms/div",step * 1000.0f);
        else if(step<1)
                str = QString().sprintf("%0.2fms/div",step);
        else
            str = QString().sprintf("%dms/div",(int)step);
            */

        str = QString().sprintf("%dms/div",(int)(step * 1000.0f));

    }
    else
    {
        if(step<0.01)
            //str = QString().sprintf("%0.4fs/div",step);
            str = QString().sprintf("%dms/div",(int)(step * 1000.0f));
        else if(step<0.2)
           //str = QString().sprintf("%0.3fs/div",step);
            str = QString().sprintf("%dms/div",(int)(step * 1000.0f));
        else if(step<1)
                //str = QString().sprintf("%0.2fs/div",step);
            str = QString().sprintf("%dms/div",(int)(step * 1000.0f));
        else
            str = QString().sprintf("%ds/div",(int)step);
    }
    plot->xAxis->setLabel(str);
    plot->replot(QCustomPlot::rpQueuedReplot);
}



void WavePlot::Trace_AddX1()
{
    int ntrace = 0;
    m_istrace[ntrace] = true;
    m_istracemove[ntrace] = true;


    if(m_xnTracer[ntrace])
        m_xnTracer[ntrace]->setVisible(m_istrace[ntrace] );
    //if(m_linetn[ntrace])
    //    m_linetn[ntrace]->setVisible(m_istrace[ntrace]);

    //if(m_xnTracer[0])
    //    m_xnTracer[0]->setVisible(true);
    //if(m_linetn[0])
    //   m_linetn[0]->setVisible(true);

    /*
    if(m_xnTracer[ntrace])
        m_xnTracer[ntrace]->setVisible(m_istrace[ntrace] );
    if(m_linetn[ntrace])
        m_linetn[ntrace]->setVisible(m_istrace[ntrace]);
        */


}
void WavePlot::Trace_AddX2()
{
    int ntrace = 1;
    m_istrace[ntrace] = true;
    m_istracemove[ntrace] = true;
    if(m_xnTracer[ntrace])
        m_xnTracer[ntrace]->setVisible(m_istrace[ntrace] );

    //if(m_linetn[ntrace])
    //    m_linetn[ntrace]->setVisible(m_istrace[ntrace]);

}

void WavePlot::Trace_AddY1()
{
    int ntrace = 2;
    m_istrace[ntrace] = true;
    m_istracemove[ntrace] = true;
    if(m_xnTracer[ntrace])
        m_xnTracer[ntrace]->setVisible(m_istrace[ntrace] );
    //if(m_linetn[ntrace])
    //    m_linetn[ntrace]->setVisible(m_istrace[ntrace]);
}

void WavePlot::Trace_AddY2()
{
    int ntrace = 3;
    m_istrace[ntrace] = true;
    m_istracemove[ntrace] = true;
    if(m_xnTracer[ntrace])
        m_xnTracer[ntrace]->setVisible(m_istrace[ntrace] );


   // if(m_linetn[ntrace])
   //     m_linetn[ntrace]->setVisible(m_istrace[ntrace]);
}

void WavePlot::Trace_HideX1X2()
{
    int ntrace = 0;
    m_istrace[ntrace] = false;
    m_istracemove[ntrace] = false;
    if(m_xnTracer[ntrace])
      m_xnTracer[ntrace]->setVisible(m_istrace[ntrace] );

    //if(m_linetn[ntrace])
    //    m_linetn[ntrace]->setVisible(m_istrace[ntrace]);




    ntrace = 1;
    m_istrace[ntrace] = false;
    m_istracemove[ntrace] = false;
    if(m_xnTracer[ntrace])
        m_xnTracer[ntrace]->setVisible(m_istrace[ntrace] );
    //if(m_linetn[ntrace])
    //    m_linetn[ntrace]->setVisible(m_istrace[ntrace]);

    x_lastval[0] = 0x00;
    y_lastval[0] = 0x00;
    x_lastval[1] = 0x00;
    y_lastval[1] = 0x00;

}

void WavePlot::Trace_HideY1Y2()
{
    int ntrace = 2;
    m_istrace[ntrace] = false;
    m_istracemove[ntrace] = false;
    if(m_xnTracer[ntrace])
      m_xnTracer[ntrace]->setVisible(m_istrace[ntrace] );
    //if(m_linetn[ntrace])
     //   m_linetn[ntrace]->setVisible(m_istrace[ntrace]);

    ntrace = 3;
    m_istrace[ntrace] = false;
    m_istracemove[ntrace] = false;
    if(m_xnTracer[ntrace])
        m_xnTracer[ntrace]->setVisible(m_istrace[ntrace] );
    //if(m_linetn[ntrace])
    //    m_linetn[ntrace]->setVisible(m_istrace[ntrace]);

    x_lastval[2] = 0x00;
    y_lastval[2] = 0x00;
    x_lastval[3] = 0x00;
    y_lastval[3] = 0x00;



}

void WavePlot::clearwave(QLineEdit* pEdit,int n)
{
    pEdit->setText("");
    pEdit->setToolTip("");
    m_chbox[n]->setChecked(false);

    SetPlotLine(n);
    g_plot_para[n] = nullptr;
    m_plotpara[n].pPara = nullptr;
}

void WavePlot::initPlotparaColor()
{
    //int i = 0;
    SetButtonColor(ui->pBtn_Ch_1,m_plotpara[0].color);
    SetButtonColor(ui->pBtn_Ch_2,m_plotpara[1].color);
    SetButtonColor(ui->pBtn_Ch_3,m_plotpara[2].color);
    SetButtonColor(ui->pBtn_Ch_4,m_plotpara[3].color);
    SetButtonColor(ui->pBtn_Ch_5,m_plotpara[4].color);
    SetButtonColor(ui->pBtn_Ch_6,m_plotpara[5].color);
    SetButtonColor(ui->pBtn_Ch_7,m_plotpara[6].color);
    SetButtonColor(ui->pBtn_Ch_8,m_plotpara[7].color);
    SetButtonColor(ui->pBtn_Ch_9,m_plotpara[8].color);
    SetButtonColor(ui->pBtn_Ch_10,m_plotpara[9].color);
    SetButtonColor(ui->pBtn_Ch_11,m_plotpara[10].color);
    SetButtonColor(ui->pBtn_Ch_12,m_plotpara[11].color);

}

void WavePlot::InitPlotLine(int index)
{
    if(index<0||index>=MAX_WAVE_NUM)
        return;

    m_plotpara[index].pgraph = customplot->addGraph();
    customplot->replot();
    m_plotpara[index].pgraph->setVisible(false);
    QCPGraph *pgraph = m_plotpara[index].pgraph;
    if(pgraph)
    {
        QPen pen = pgraph->pen();
        pen.setColor(m_plotpara[index].color);
        customplot->legend->setVisible(true);
        if(m_pBthit[index])
            pen.setWidth(4);
        else
            pen.setWidth(1);
        pgraph->setPen(pen);
        QPen pen2 = pgraph->selectionDecorator()->pen();;
        pen2.setColor(m_plotpara[index].color);
        pgraph->selectionDecorator()->setPen(pen2);
        pgraph->setName(QString().sprintf("CH%02d×% 4.2f+% 4.2f",index+1,m_plotpara[index].lv,m_plotpara[index].offset));
        customplot->replot();
    }

}
/*
void WavePlot::SetButtonColor(QPushButton *button,QColor color)
{

    button->setStyleSheet(QString("background-color: rgb(%1, %2, %3);")
                          .arg(color.red()).arg(color.green()).arg(color.blue()));
}*/

void WavePlot::ChangePlotPara(int index)
{
    //ChangePlot(1);
    Dlg_Plot *plot = new Dlg_Plot();
    plot->m_para = m_plotpara[index];
    plot->m_para.color.setRgb(m_plotpara[index].color.red(),
                              m_plotpara[index].color.green(),
                              m_plotpara[index].color.blue());
    plot->SetPara(&plot->m_para);

    double spanx;
    double div;
    GetAixXSpan(spanx,div, m_nDisplayUnit);
    if(plot->exec() == QDialog::Accepted)
    {
        m_plotpara[index] = plot->m_para;
        m_plotpara[index].color.setRgb(plot->m_para.color.red(),
                                       plot->m_para.color.green(),
                                       plot->m_para.color.blue());

        m_plotpara[index].offset = plot->m_para.offset;
        m_plotpara[index].lv     = plot->m_para.lv;
        /*
        qDebug()<<"RGB:  "<<plot->m_para.color.red()<<plot->m_para.color.green()<<plot->m_para.color.blue()<<"\noffset："<<m_plotpara[index].offset<<m_plotpara[index].lv;
        //g_plot_para
        for(int i=0;i<m_plotpara[index].y1.count();i++)
        {
            m_plotpara[index].y1[i] = m_plotpara[index].y[i] * m_plotpara[index].lv + m_plotpara[index].offset;
            m_plotpara[index].x1[i] = m_plotpara[index].x[i] / spanx;
        }
        */
        SaveColorCfg();
        initPlotparaColor();
        SetPlotLine(index);

#if  PLOT_WAVE_01
        MakePlot_Hash2();
#endif

#if  PLOT_WAVE_02
        MakePlot_Hash3();
#endif

    }


}

void WavePlot::on_pBtn_run_clicked()
{
    QDateTime tm = QDateTime::currentDateTime();

    for(int i=0;i<MAX_WAVE_NUM;i++)
    {
        m_plotpara[i].tStart = tm;
        m_plotpara[i].tLast  = tm;
        m_plotpara[i].x.clear();
        m_plotpara[i].y.clear();
        m_plotpara[i].x1.clear();
        m_plotpara[i].y1.clear();
        /*
        m_plotpara[i].x20s.clear();
        m_plotpara[i].y20s1.clear();
        m_plotpara[i].y20s2.clear();
        m_plotpara[i].xrd.clear();
        m_plotpara[i].yrd.clear();
        */
    }
    m_nRecordCount=0;
    m_nSaveCnt = 0;
    //m_bAutoRecording = false;
    m_luboTime1 = tm;
    m_luboTime2 = tm;
    m_waveTime1 = tm;
    m_waveTime2 = tm;
    InitButtonStyleSheet(ui->pBtn_run,new QColor(255, 170, 0));
    if(m_bAutoRecording)
        InitButtonStyleSheet(ui->pBtn_lubo,new QColor(255, 170, 0));
    else
        InitButtonStyleSheet(ui->pBtn_lubo,nullptr);

    if(SavePlotChannel())
    {
        emit SetWaves("自定义波形",II_WAVE_SET,1000);
        m_plotrtdata.restart();
    }

    SaveColorCfg();

    SetAixX(0,m_nDisplayUnit);

    ui->pBtn_run->setEnabled(false);



}

void WavePlot::on_pBtn_stop_clicked()
{
    emit SetWaves("停止波形",II_WAVE_STOP,200);
    if(m_bAutoRecording)
    {
        Slot_AutoRecord();
        m_nRecordCount=0;
        m_nSaveCnt = 0;
    }

    if(m_bAutoRecording)
    {
        m_bAutoRecording = false;
        Slot_AutoRecord();
    }


    //ui->lb_lubotime->setText("00:00:00");
    ui->pBtn_lubo->setText("录播");
    //ui->pBtn_run->setText(">");
     ui->pBtn_run->setText("");
    InitButtonStyleSheet(ui->pBtn_run,nullptr);
    InitButtonStyleSheet(ui->pBtn_lubo,nullptr);
    ui->pBtn_run->setEnabled(true);    

}

void WavePlot::SetPlotLine(int index)
{
    if(index<0||index>=MAX_WAVE_NUM)
        return;

    if(m_chbox[index]->isChecked())
    {
        if(g_plot_para[index])
        {
            if(!m_plotpara[index].pgraph)
            {
                m_plotpara[index].pgraph = customplot->addGraph();
                customplot->replot(QCustomPlot::rpQueuedReplot);
            }
            else
                m_plotpara[index].pgraph->setVisible(true);
        }
    }
    else
    {
        if(m_plotpara[index].pgraph)
        {
            m_plotpara[index].pgraph->setVisible(false);
            customplot->replot(QCustomPlot::rpQueuedReplot);
        }
    }
    customplot->legend->item(index)->setTextColor(m_plotpara[index].color);
    customplot->legend->item(index)->setSelectable(true);


    QCPGraph *pgraph = m_plotpara[index].pgraph;
    if(pgraph)
    {
        QPen pen = pgraph->pen();
        pen.setColor(m_plotpara[index].color);
        customplot->legend->setVisible(true);
        if(m_bHit[index])
            pen.setWidth(4);
        else
            pen.setWidth(1);
        pgraph->setPen(pen);
        QPen pen2 = pgraph->selectionDecorator()->pen();
        pen2.setColor(m_plotpara[index].color);
        pgraph->selectionDecorator()->setPen(pen2);
        pgraph->setName(QString().sprintf("CH%02d×% 4.2f+% 4.2f",index+1,m_plotpara[index].lv ,m_plotpara[index].offset));

        customplot->replot(QCustomPlot::rpQueuedReplot);
    }
}


void WavePlot::OncbxChanged()
{
    QCheckBox * ckbox = (QCheckBox*)sender();
    int index  = ckbox->objectName().right(ckbox->objectName().length()-6).toInt();
    index = index-1;
    SetPlotLine(index);
    OnpHitLine(index,m_bHit[index]);
}

void WavePlot::OnpBtnDeleteClick()
{
    QPushButton * pbtn = (QPushButton*)sender();
    int index  = pbtn->objectName().right(pbtn->objectName().length()-9).toInt();
    clearwave(m_ledit[index-1],index-1);
    SetPlotLine(index-1);
}

void WavePlot::OnpBtnChPara()
{
    QPushButton * pbtn = (QPushButton*)sender();
    int index  = pbtn->objectName().right(pbtn->objectName().length()-8).toInt();
     ChangePlotPara(index-1);
     UpdateButtonColor();

}

void WavePlot::Init_Plot(QCustomPlot *customPlot)
{
    customplot = customPlot;
    customplot->plotLayout()->insertRow(0);
    customplot->plotLayout()->addElement(0, 0, customplot->legend);

    customplot->legend->setFillOrder(QCPLayoutGrid::foColumnsFirst);
    customplot->legend->setMargins(QMargins(30,15,30,1));
    customplot->legend->setWrap(6);    //
    customplot->legend->setVisible(true);
    customplot->plotLayout()->setRowStretchFactor(0,0.001);    //
    customplot->legend->setBorderPen(Qt::NoPen);
    customplot->legend->setBrush(QBrush(QColor(238,249,223)));

    customplot->legend->setRowSpacing(5);
    customplot->axisRect()->setupFullAxesBox();
    //#EEF7DF
    customplot->axisRect()->setBackground(QBrush(QColor(240,249,223)));//背景黑色
    customplot->xAxis->grid()->setPen(QPen(QColor(180, 180, 180), 1, Qt::PenStyle::DashLine));//网格白色虚线
    customplot->yAxis->grid()->setPen(QPen(QColor(180, 180, 180), 1, Qt::PenStyle::DashLine));//网格白色虚线
    customplot->xAxis->grid()->setSubGridPen(QPen(QColor(50, 50, 50), 1, Qt::DotLine));//网格浅色点线
    customplot->yAxis->grid()->setSubGridPen(QPen(QColor(50, 50, 50), 1, Qt::DotLine));//网格浅色点线
    customplot->xAxis->grid()->setSubGridVisible(false);//显示x轴子网格线
    customplot->yAxis->grid()->setSubGridVisible(false);//显示要轴子网格线
    customplot->xAxis->grid()->setZeroLinePen(QPen(Qt::black));//x轴0线颜色白色
    customplot->yAxis->grid()->setZeroLinePen(QPen(Qt::black));//y轴0线颜色白色
    customplot->setBackground(QBrush(QColor(240,249,223)));

    intTicker = QSharedPointer<QCPAxisTickerFixed> (new QCPAxisTickerFixed);
    //设置刻度之间的步长为1
    intTicker->setTickStep(1);
    //设置缩放策略
    intTicker->setScaleStrategy( QCPAxisTickerFixed::ssMultiples );
    //应用自定义整形ticker
#if PLOT_WAVE_01
    customplot->xAxis->setTicker( intTicker ) ;
#endif

#if PLOT_WAVE_02
    //QSharedPointer<QCPAxisTickerTime> timeTicker(new QCPAxisTickerTime);
    timeTicker = QSharedPointer<QCPAxisTickerTime> (new QCPAxisTickerTime);
    timeTicker->setTimeFormat("%h:%m:%s");
    customplot->xAxis->setTicker(timeTicker);
#endif

    customplot->xAxis2->ticker()->setTickCount(Tick_XAix_COUNT);//主刻度
    customplot->xAxis2->ticker()->setTickStepStrategy(QCPAxisTicker::tssReadability);//可读性优于设置
    customplot->xAxis->ticker()->setTickCount(Tick_XAix_COUNT);//主刻度
    customplot->xAxis->ticker()->setTickStepStrategy(QCPAxisTicker::tssReadability);//可读性优于设置
    customplot->yAxis->ticker()->setTickCount(Tick_YAix_COUNT);//主刻度
    customplot->yAxis->ticker()->setTickStepStrategy(QCPAxisTicker::tssReadability);//可读性优于设置

    customplot->xAxis->setTickPen(QPen(QColor(240,249,223)));
    customplot->xAxis->setLabel("5ms/div");

    connect(customplot->xAxis, SIGNAL(rangeChanged(QCPRange)), customplot->xAxis2, SLOT(setRange(QCPRange)));
    connect(customplot->yAxis, SIGNAL(rangeChanged(QCPRange)), customplot->yAxis2, SLOT(setRange(QCPRange)));

    //设置基本坐标轴（左侧Y轴和下方X轴）可拖动、可缩放、曲线可选、legend可选、设置伸缩比例，使所有图例可见
    /*
    customplot->setInteractions(QCP::iRangeDrag|QCP::iRangeZoom| QCP::iSelectAxes |
                                      QCP::iSelectLegend | QCP::iSelectPlottables);
                                      */
    //设置legend只能选择图例
    customplot->legend->setSelectableParts(QCPLegend::spItems);
    customplot->legend->setFont(QFont("微软雅黑", 11));

    //信号连接槽函数
    connect(customplot, SIGNAL(mousePress(QMouseEvent*)), this, SLOT(mousePress(QMouseEvent*)));
    connect(customplot, SIGNAL(mouseDoubleClick(QMouseEvent*)), this, SLOT(mouseDoubleClick(QMouseEvent*)));
    connect(customplot, SIGNAL(mouseMove(QMouseEvent*)), this, SLOT(mouseMove(QMouseEvent*)));
    connect(customplot, SIGNAL(mouseRelease(QMouseEvent*)), this, SLOT(mouseRelease(QMouseEvent*)));
    connect(customplot, SIGNAL(mouseWheel(QWheelEvent *)), this, SLOT(mouseWheel(QWheelEvent*)));
    connect(customplot, SIGNAL(selectionChangedByUser()), this, SLOT(selectionChanged()));
    customplot->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(customplot, SIGNAL(customContextMenuRequested(QPoint)), this, SLOT(contextMenuRequest(QPoint)));
    /*
    bTracer1 = false;
    bTracer2 = false;
    //构造游标1
    tracer1 = new QCPItemTracer(customplot);
    tracer1->setPen(QPen(Qt::DashDotLine)); //实线游标
    tracer1->pen().setColor(Qt::red);
    tracer1->setStyle(QCPItemTracer::tsCrosshair);//十字星线
    tracer1->setSize(2.0);
    tracer1->setVisible(bTracer1);
   // tracer1->setPen(QPen(Qt::magenta));

    //构建游标2
    tracer2 = new QCPItemTracer(customplot);
    tracer2->setPen(QPen(Qt::DashDotLine)); //实线游标
    tracer1->pen().setColor(Qt::red);
    tracer2->setStyle(QCPItemTracer::tsCrosshair);//十字星线
    tracer2->setSize(2.0);
    tracer2->setVisible(bTracer2);
    //tracer1->setPen(QPen(Qt::green));

    */

    m_labelleft = new QCPItemText(customplot);
    m_labelleft->setLayer("overlay");
    m_labelleft->setClipToAxisRect(false);
   // m_label->setPadding(QMargins(5, 5, 5, 5));
    //m_labelleft->setBrush(brushDefault);
    //m_labelleft->setPen(penDefault);
    //m_labelleft->position->setParentAnchor(m_tracer->position);
    m_labelleft->setFont(QFont("Arial", 8));
    //m_label->setColor(clrDefault);
    //m_labelleft->setColor(*clor);
    m_labelleft->setText("");
    m_labelleft->setTextAlignment(Qt::AlignLeft);
    m_labelleft->setPositionAlignment(Qt::AlignLeft|Qt::AlignBaseline);



    m_labelright = new QCPItemText(customplot);
    m_labelright->setLayer("overlay");
    m_labelright->setClipToAxisRect(false);
   // m_label->setPadding(QMargins(5, 5, 5, 5));
    //m_labelright->setBrush(brushDefault);
    //m_labelright->setPen(penDefault);
    //m_labelleft->position->setParentAnchor(m_tracer->position);
    m_labelright->setFont(QFont("Arial", 8));
    //m_label->setColor(clrDefault);
    //m_labelright->setColor(*clor);
    m_labelright->setText("");
    m_labelright->setTextAlignment(Qt::AlignLeft);
    m_labelright->setPositionAlignment(Qt::AlignLeft|Qt::AlignBaseline);
    SetTimeLablePos(customplot,m_nAixType);
    customplot->xAxis->setTickLabels(false);
    //customplot->xAxis->setTickLabelSide(QCPAxis::LabelSide::lsInside);//显示在内部

    customplot->setInteractions( QCP::iRangeZoom);
    customplot->yAxis2->setVisible(true);//显示y轴2
    customplot->xAxis2->setVisible(true);//显示x轴2
#if PLOT_WAVE_02
    customplot->xAxis->setTickLabels(true);
#endif
    //customplot->xAxis->setTickLengthOut(10);//主刻度向外延伸10
    customplot->replot(QCustomPlot::rpQueuedReplot);


}

void WavePlot::contextMenuRequest(QPoint pos)
{
    QMenu *menu = new QMenu(this);

    menu->setAttribute(Qt::WA_DeleteOnClose);
    QString  str ="QMenu{font: 10pt '微软雅黑';background:rgba(227,248,198,1); border:none;}\
    QMenu::item{padding:3px 32px; color:rgba(51,51,51,1);font-size:12px; }\
    QMenu::item:hover{ background-color:#409CE1;}\
    QMenu::item:selected{background-color:#409CE1;}";

    menu->setStyleSheet(str);

    if (customplot->legend->selectTest(pos, false) >= 0) // context menu on legend requested
    {
        menu->addAction("Move to top left", this, SLOT(moveLegend()))->setData((int)(Qt::AlignTop | Qt::AlignLeft));
        menu->addAction("Move to top center", this, SLOT(moveLegend()))->setData((int)(Qt::AlignTop | Qt::AlignHCenter));
        menu->addAction("Move to top right", this, SLOT(moveLegend()))->setData((int)(Qt::AlignTop | Qt::AlignRight));
        menu->addAction("Move to bottom right", this, SLOT(moveLegend()))->setData((int)(Qt::AlignBottom | Qt::AlignRight));
        menu->addAction("Move to bottom left", this, SLOT(moveLegend()))->setData((int)(Qt::AlignBottom | Qt::AlignLeft));
    }
    else
    {

        menu->addAction("设置测量光标X1", this, SLOT(Trace_AddX1()));
        menu->addAction("设置测量光标X2", this, SLOT(Trace_AddX2()));
        menu->addAction("隐藏测量光标X1X2", this, SLOT(Trace_HideX1X2()));
        menu->addSeparator();
        menu->addAction("设置测量光标Y1", this, SLOT(Trace_AddY1()));
        menu->addAction("设置测量光标Y2", this, SLOT(Trace_AddY2()));
        menu->addAction("隐藏测量光标Y1Y2", this, SLOT(Trace_HideY1Y2()));

        menu->addSeparator();
        menu->addAction("保存当前数据为图片", this, SLOT(Save_Picture()));
        menu->addAction("打开图片目录", this, SLOT(Open_PicDir()));
        menu->addSeparator();
        menu->addAction("保存当前数据(20S)", this, SLOT(Save_Data20S()));
        menu->addAction("保存全部波形", this, SLOT(Save_Data()));
        menu->addSeparator();
        menu->addSeparator();
        menu->addAction("自动录波", this, SLOT(AutoRecording()));
        menu->addAction("停止录波", this, SLOT(StopRecording()));
        menu->addAction("打开录波目录", this, SLOT(RecordPath()));
        menu->addSeparator();
        //menu->addSeparator();
        //menu->addAction("放大", this, SLOT(AixXAdd()));
        //menu->addAction("缩小", this, SLOT(AixXSub()));
        menu->addAction("相对坐标", this, SLOT(AixType1()));
        menu->addAction("绝对坐标", this, SLOT(AixType2()));
        menu->addSeparator();
        menu->addAction("复位坐标", this, SLOT(Trace_ResetZoom()));
        menu->setStyleSheet(str);        

    }

    menu->popup(customplot->mapToGlobal(pos));
}

void WavePlot::moveLegend()
{
     // make sure this slot is really called by a context menu action, so it carries the data we need
    if (QAction* contextAction = qobject_cast<QAction*>(sender()))
    {
        bool ok;
        int dataInt = contextAction->data().toInt(&ok);
        if (ok)
        {
            customplot->axisRect()->insetLayout()->setInsetAlignment(0, (Qt::Alignment)dataInt);
            customplot->replot(QCustomPlot::rpQueuedReplot);
        }
    }
}


void WavePlot::Trace_ResetZoom()
{
    SetAixY();
    SetAixX(0,m_nDisplayUnit);
}

void WavePlot::Open_PicDir()
{
    QString strFilePath = "file:///" + GetRtWavePicPath();
    QDesktopServices::openUrl(QUrl(strFilePath));
}

void WavePlot::Save_Picture()
{
    QDesktopWidget *desk = QApplication::desktop();
    QScreen * screen = QGuiApplication::primaryScreen();
    QPixmap p = screen->grabWindow(desk->winId());

    QString file1 = GetRtWavePicPath() + "/Wave_"+QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss.jpg");

    QString filename = QFileDialog::getSaveFileName(this,"保存文件",file1,tr("图像 (*.png);;图像 (*.bmp);;图像 (*.jpg);;图像 (*.pdf)"));
    p.save(filename);
    return ;

    if( filename == "" ){
        //QMessageBox::information(this,"fail","保存失败");
         return ;
     }
     if( filename.endsWith(".png") ){
         QMessageBox::information(this,"系统信息","成功保存文件");
         customplot->savePng( filename, customplot->width(), customplot->height() );
         return ;

     }
     if( filename.endsWith(".jpg")||filename.endsWith(".jpeg") ){
         QMessageBox::information(this,"系统信息","成功保存文件");
         customplot->saveJpg( filename, customplot->width(), customplot->height() );
         return ;

     }
     if( filename.endsWith(".bmp") ){
         QMessageBox::information(this,"系统信息","成功保存文件");
         customplot->saveBmp( filename, customplot->width(), customplot->height() );
         return ;

     }
     if( filename.endsWith(".pdf") ){
         QMessageBox::information(this,"系统信息","成功保存文件");
         customplot->savePdf( filename, customplot->width(), customplot->height() );
         return ;

     }
    else{
     //否则追加后缀名为.png保存文件
         QMessageBox::information(this,"系统信息","保存成功,已默认保存为png文件");
     customplot->savePng(filename.append(".png"), customplot->width(), customplot->height() );
     return ;

     }
}

void WavePlot::Save_Data20S()
{
    QDateTime tm = QDateTime::currentDateTime();
   QString path = GetRtWavePath();
   QString filename1 = QString().sprintf("RTW_20S_%04d%02d%02d_%02d%02d%02d.csv",
                                        tm.date().year(),
                                        tm.date().month(),
                                        tm.date().day(),
                                        tm.time().hour(),
                                        tm.time().minute(),
                                        tm.time().second());
   QString filename2 = path +"/" + filename1;

    QString filename = QFileDialog::getSaveFileName(this,"保存文件",filename2,tr("数据 (*.csv);;"));
    if( filename == "" ){
        //QMessageBox::information(this,"fail","保存失败");
        return ;

    }
    if( filename.endsWith(".csv") ){

        Save_scvData20S(filename);
        //QMessageBox::information(this,"系统信息","正在开发 ......");
        //customplot->savePdf( filename, customplot->width(), customplot->height() );

        return ;

    }

}

void WavePlot::AutoRecording()
{
    if(m_bAutoRecording)
        return;

    QDateTime tm = QDateTime::currentDateTime();
    m_sRecord = QString().sprintf("%04d%02d%02d_%02d%02d%02d",
                                  tm.date().year(),
                                  tm.date().month(),
                                  tm.date().day(),
                                  tm.time().hour(),
                                  tm.time().minute(),
                                  tm.time().second());
    m_nSaveCnt = 0;
    m_bAutoRecording = true;    
    ui->pBtn_lubo->setText("停止录波");
    m_luboTime1 = QDateTime::currentDateTime();
    m_luboTime2 = m_luboTime1;
    ui->lb_lubotime->setStyleSheet("background-color: rgb(85, 255, 0);");
    InitButtonStyleSheet(ui->pBtn_lubo,new QColor(255, 170, 0));

}

void WavePlot::StopRecording()
{
    if(!m_bAutoRecording)
        return;
    m_bAutoRecording = false;
    m_luboTime2 = QDateTime::currentDateTime();
    ui->pBtn_lubo->setText("录波");
    ui->lb_lubotime->setStyleSheet("");
    InitButtonStyleSheet(ui->pBtn_lubo,nullptr);

    Slot_AutoRecord();

}

void WavePlot::RecordPath()
{
    QString strFilePath = "file:///" + GetRecordPath();
    QDesktopServices::openUrl(QUrl(strFilePath));
}

void WavePlot::AixType1()
{
   //customplot->xAxis->setTickLabels(true);
   //m_labelleft->setVisible(false);
    m_nAixType = 0;
    MakePlot_Hash2();
}
void WavePlot::AixType2()
{
   //customplot->xAxis->setTickLabels(false);
   //m_labelleft->setVisible(true);
    m_nAixType = 1;
    MakePlot_Hash2();
}



void WavePlot::Slot_AutoRecord()
{

    ui->lEdit_AutoRecord->setText(QString("%1  自动录播. ").arg(m_nSaveCnt++));
    QString path = GetRecordPath();
    path = path + "/" + m_sRecord;
    QDir dir;
    dir.mkdir(path);

    QDateTime tm = QDateTime::currentDateTime();

   QString filename1 = QString("Record_20S_%1.csv").arg(m_nSaveCnt);
   QString filename2 = path +"/" + filename1;

    Save_RecordData20S(filename2);

}

void WavePlot::Save_Data()
{

    QDateTime tm = QDateTime::currentDateTime();
   QString path = GetRtWavePath();
   QString filename1 = QString().sprintf("RTW_%04d%02d%02d_%02d%02d%02d.csv",
                                        tm.date().year(),
                                        tm.date().month(),
                                        tm.date().day(),
                                        tm.time().hour(),
                                        tm.time().minute(),
                                        tm.time().second());
   QString filename2 = path +"/" + filename1;

    QString filename = QFileDialog::getSaveFileName(this,"保存文件",filename2,tr("数据 (*.csv);;数据 (*.json);;数据 (*.xml)"));

    if( filename == "" ){
        //QMessageBox::information(this,"fail","保存失败");
         return ;
     }

    if( filename.endsWith(".json") ){
        QMessageBox::information(this,"系统信息","正在开发 ......");
        //customplot->savePdf( filename, customplot->width(), customplot->height() );

        return ;

    }
    if( filename.endsWith(".xml") ){
        QMessageBox::information(this,"系统信息","正在开发 ......");
        //customplot->savePdf( filename, customplot->width(), customplot->height() );

        return ;

    }
    if( filename.endsWith(".csv") ){

        Save_scvData(filename);
        //QMessageBox::information(this,"系统信息","正在开发 ......");
        //customplot->savePdf( filename, customplot->width(), customplot->height() );

        return ;

    }
}



void WavePlot::Init_XAix()
{
    PLOTX* aix = new PLOTX();
#if PLOT_WAVE_01
    aix->div = 1;
    aix->span = 1;
#endif
#if PLOT_WAVE_02
    aix->span = 1;
    aix->div = 0.1;
#endif
    aix->xTitle = "1ms/div";
    m_aix.push_back(aix);

    aix = new PLOTX();
#if PLOT_WAVE_01
    aix->span =2;
    aix->div = 2;
#endif
#if PLOT_WAVE_02
    aix->span = 2;
    aix->div  = 0.1;
#endif
    aix->xTitle = "2ms/div";
    m_aix.push_back(aix);
    aix = new PLOTX();

#if PLOT_WAVE_01
    aix->span = 5;
    aix->div  = 5;
#endif
#if PLOT_WAVE_02
    aix->span = 5;
    aix->div  = 0.1;
#endif
    aix->xTitle = "5ms/div";
    m_aix.push_back(aix);

    aix = new PLOTX();

#if PLOT_WAVE_01
    aix->span = 10;
    aix->div  = 10;
#endif
#if PLOT_WAVE_02
    aix->span = 10;
    aix->div  = 0.1;
#endif
    aix->xTitle = "10ms/div";
    m_aix.push_back(aix);
    aix = new PLOTX();

#if PLOT_WAVE_01
    aix->span = 20;
    aix->div  = 20;
#endif
#if PLOT_WAVE_02
    aix->span = 20;
    aix->div  = 0.1;
#endif
    aix->xTitle = "20ms/div";
    m_aix.push_back(aix);
    aix = new PLOTX();

#if PLOT_WAVE_01
    aix->span = 50;
    aix->div  = 50;
#endif
#if PLOT_WAVE_02
    aix->span = 50;
    aix->div  = 0.1;
#endif
    aix->xTitle = "50ms/div";
    m_aix.push_back(aix);

    aix = new PLOTX();    
#if PLOT_WAVE_01
    aix->span = 100;
    aix->div  = 100;
#endif
#if PLOT_WAVE_02
    aix->span = 100;
    aix->div  = 0.1;
#endif
    aix->xTitle = "100ms/div";
    m_aix.push_back(aix);

    aix = new PLOTX();    
#if PLOT_WAVE_01
    aix->span = 200;
    aix->div  = 200;
#endif
#if PLOT_WAVE_02
    aix->span = 200;
    aix->div  = 0.1;
#endif
    aix->xTitle = "0.2s/div";
    m_aix.push_back(aix);

    aix = new PLOTX();
#if PLOT_WAVE_01
    aix->span = 500;
    aix->div = 500;
#endif
#if PLOT_WAVE_02
    aix->span = 500;
    aix->div  = 0.1;
#endif
    aix->xTitle = "0.5s/div";
    m_aix.push_back(aix);

    aix = new PLOTX();
#if PLOT_WAVE_01
    aix->div = 1000;
    aix->span = 1000;
#endif
#if PLOT_WAVE_02
    aix->div = 1;
    aix->span = 1000;
#endif
    aix->xTitle = "1s/div";
    m_aix.push_back(aix);

    aix = new PLOTX();    
#if PLOT_WAVE_01
    aix->span = 2000;
    aix->div = 2000;
#endif
#if PLOT_WAVE_02
    aix->span = 2000;
    aix->div  = 1;
#endif
    aix->xTitle = "2s/div";
    m_aix.push_back(aix);

    aix = new PLOTX();    
#if PLOT_WAVE_01
    aix->span = 5000;
    aix->div  = 5000;
#endif
#if PLOT_WAVE_02
    aix->span = 5000;
    aix->div  = 1;
#endif
    aix->xTitle = "5s/div";
    m_aix.push_back(aix);

    aix = new PLOTX();
#if PLOT_WAVE_01
    aix->span = 10000;
    aix->div = 10000;
#endif
#if PLOT_WAVE_02
    aix->span = 10000;
    aix->div  = 1;
#endif
    aix->xTitle = "10s/div";
    m_aix.push_back(aix);

    aix = new PLOTX();
#if PLOT_WAVE_01
    aix->span = 20000;
    aix->div = 20000;
#endif
#if PLOT_WAVE_02
    aix->span = 20000;
    aix->div  = 1;
#endif
    aix->xTitle = "20s/div";
    m_aix.push_back(aix);

    return ;

    aix = new PLOTX();
    aix->div = 30000;
    aix->span = 30000;
    aix->xTitle = "30s/div";
    m_aix.push_back(aix);

    aix = new PLOTX();
    aix->div = 60000;
    aix->span = 60000;
    aix->xTitle = "1min/div";
    m_aix.push_back(aix);

    aix = new PLOTX();
    aix->div = 120000;
    aix->span = 120000;
    aix->xTitle = "2min/div";
    m_aix.push_back(aix);


    aix = new PLOTX();
    aix->div = 300000;
    aix->span = 300000;
    aix->xTitle = "5min/div";
    m_aix.push_back(aix);

    aix = new PLOTX();
    aix->div = 600000;
    aix->span = 600000;
    aix->xTitle = "10min/div";
    m_aix.push_back(aix);
    aix = new PLOTX();
    aix->div = 1800000;
    aix->span = 1800000;
    aix->xTitle = "30min/div";
    m_aix.push_back(aix);

    aix = new PLOTX();
    aix->div = 3600000;
    aix->span = 3600000;
    aix->xTitle = "1H/div";
    m_aix.push_back(aix);


}

QString WavePlot::GetAixXSpan(double& span, double& div, int& nDisplayUnit)
{
    if(nDisplayUnit<0 )
        nDisplayUnit = 0;

    if(nDisplayUnit>=m_aix.count())
        nDisplayUnit = m_aix.count()-1;

    PLOTX* aix = m_aix.at(nDisplayUnit);
    span = aix->span;
    div = aix->div;
    return aix->xTitle;


}

void WavePlot::on_pBtn_Zoom_min_clicked()
{
    AixXSub();
#if  PLOT_WAVE_01
        MakePlot_Hash2();
#endif

#if  PLOT_WAVE_02
        MakePlot_Hash3();
#endif
}

void WavePlot::on_pBtn_Zoom_Large_clicked()
{
    AixXAdd();
#if  PLOT_WAVE_01
        MakePlot_Hash2();
#endif

#if  PLOT_WAVE_02
        MakePlot_Hash3();
#endif
}


void WavePlot::AixXAdd()
{
    SetAixX(0,++m_nDisplayUnit);
}

void WavePlot::AixXSub()
{
    SetAixX(0,--m_nDisplayUnit);
}

void WavePlot::setWavePlot(Conv_PARA *para, int nChannal)
{
    if(!para)
        return;
    m_chbox[nChannal-1]->setChecked(true);
    m_ledit[nChannal-1]->setText(para->sUUID + " "+ para->VName);
    m_ledit[nChannal-1]->setToolTip(para->sUUID + " "+para->VName);
    m_plotpara[nChannal-1].pPara = para;
    g_plot_para[nChannal-1]=para;

    SetPlotLine(nChannal-1);
}




Conv_PARA* WavePlot::GetIniPara(QString tag,QString Net,QString NetID,QString No,QString VName)
{

    SYS_CONVX* g_cox;
    Conv_PARA* para = nullptr;
    CONVX* convx = nullptr;
    bool bfind = false;
    if(g_convx.count() < 3)
        return para;

    if(Net=="A")
    {
        g_cox = g_convx.at(0);
    }
    else if(Net=="B")
    {
        g_cox = g_convx.at(1);
    }
    else if( Net=="C")
    {
        g_cox = g_convx.at(2);
    }
    else
    {
        return nullptr;
    }

    for(int i=0;i<g_cox->ConvX.count();i++)
    {
        convx = g_cox->ConvX.at(i);
        for(int j=0; j< convx->listPara.count();j++)
        {
            para = convx->listPara.at(j);
            if(para->No == No && NetID ==para->NetID && para->Net == Net)
            {
                return para;
            }
            para= nullptr;
        }
    }
    return nullptr;
}

void WavePlot::on_pBtn_Zoom_right_clicked()
{
#if  PLOT_WAVE_01
        MakePlot_Hash2();
#endif

#if  PLOT_WAVE_02
        MakePlot_Hash3();
#endif

    double x1 = customplot->xAxis->range().lower;
    double x2 = customplot->xAxis->range().upper;

    double xn = x2-x1;
    xn = xn/20.0;
    x1 = x1-xn;
    x2 = x2-xn;
    customplot->xAxis->setRange(x1,x2);
    SetTimeLablePos(ui->wg2,m_nAixType);
    customplot->replot(QCustomPlot::rpQueuedReplot);
}
void WavePlot::on_pBtn_Zoom_left_clicked()
{
    //example1();

#if  PLOT_WAVE_01
        MakePlot_Hash2();
#endif

#if  PLOT_WAVE_02
        MakePlot_Hash3();
#endif

    double x1 = customplot->xAxis->range().lower;
    double x2 = customplot->xAxis->range().upper;
    double xn = x2-x1;
    xn = xn/20.0;
    x1 = x1+xn;
    x2 = x2+xn;
    customplot->xAxis->setRange(x1,x2);
    SetTimeLablePos(ui->wg2,m_nAixType);
    customplot->replot(QCustomPlot::rpQueuedReplot);

}


void WavePlot::slotWaveState(int nstate)
{

    return ;

}


/*
void WavePlot::SetXWaveRangeSpan(int nDisplayUnit, int& x1, int& x2, int nspan, QCustomPlot* plot)
{
    int x01 = x1 / nspan;
    int x02 = x2 / nspan;
    x01 *= nspan;
    x02 *= nspan;
    //x01+= 200;
    //x02+= 200;
   plot->xAxis->setRange(x01,x02);
   plot->xAxis2->setRange(x01,x02);
}
*/

int nlast = 0;

double WavePlot::GetAixdiv(int nDisplayUnit)
{
    double div = 1000.0;
    if(nDisplayUnit <6)
        div = 100.0;

    div = 1000.0;
    return div;
}

void WavePlot::SetAixX(double span,int& nDisplayUnit)
{

    customplot = ui->wg2;
    double tspan;
    double span1;
    double div;
    QString stitle =  GetAixXSpan(span1,div,nDisplayUnit);
    customplot->xAxis->setLabel(stitle);
    GetAixXSpan(span1,div,m_nDisplayUnit);
    tspan = 20 * span1;
    m_nSpan2 = tspan;

    double div1 =  GetAixdiv(m_nDisplayUnit);

    double xv0,xv1,xv2,xv3;
    double x1=0,x2=0,x3=0,x4=0;

#if PLOT_WAVE_01
    xv0 = tspan / 2  * (-1.0f);
    xv1 = tspan / 2;
#endif

#if PLOT_WAVE_02
    xv0 = 0;
    xv1 = tspan;
#endif


    xv0 /= div1;
    xv1 /= div1;


    customplot->xAxis->setRange(xv0,xv1);

    SetTimeLablePos(customplot,m_nAixType);
    SetTickStep();
    customplot->replot(QCustomPlot::rpQueuedReplot);


    /*
    customplot = ui->wg2;
    double tspan;
    double span1;
    double div;
    QString stitle =  GetAixXSpan(span1,div,nDisplayUnit);
    customplot->xAxis->setLabel(stitle);
    GetAixXSpan(span1,div,m_nDisplayUnit);
    tspan = 20 * span1;

    double xv0,xv1,xv2,xv3;
    double x1=0,x2=0,x3=0,x4=0;

    //xv0 = tspan / 2  * (-1.0f);
    //xv1 = tspan / 2;
    //xv0 /= 1000.0f;
    //xv1 /= 1000.0f;

    xv0 = 0;
    xv1 = tspan;
    customplot->xAxis->setRange(xv0,xv1);

    SetTimeLablePos(customplot);
    SetTickStep();
    customplot->replot(QCustomPlot::rpQueuedReplot);
    */



}

void WavePlot::SetTickStep()
{

     QCustomPlot* plot = ui->wg2;

    double xv0 = plot->xAxis->range().lower;
    double xv1 = plot->xAxis->range().upper;

    double xv2 = xv1 - xv0;
    xv2 /= 40;
#if PLOT_WAVE_01
    intTicker->setTickStep(xv2);
    plot->xAxis->setTicker( intTicker ) ;
#endif

#if PLOT_WAVE_02
    //timeTicker->setTickStep(xv2);
    plot->xAxis->setTicker( timeTicker ) ;
#endif

}

void WavePlot::SetTimeLablePos(QCustomPlot* plot,int xlable)
{
    m_labelleft->position->setCoords(customplot->xAxis->range().lower,customplot->yAxis->range().lower);
    if(xlable)
    {
        double wid = customplot->xAxis->range().lower  + customplot->xAxis->range().size() * 0.9;
        m_labelright->position->setCoords(wid,customplot->yAxis->range().lower);
    }
    else
    {
        double wid = customplot->xAxis->range().lower  + customplot->xAxis->range().size() * 0.96;
        m_labelright->position->setCoords(wid,customplot->yAxis->range().lower);
    }

}

void WavePlot::MakePlot_Time(QDateTime tm0, QDateTime tmStart, QDateTime tmLast, int nwide, int timemode)
{

    double spanx,div;
    GetAixXSpan(spanx,div,m_nDisplayUnit);
    QDateTime tm2 =  tmLast;
    QDateTime tm1 =   tm2.addMSecs((-1) * nwide);

    if(timemode)
    {
        m_labelleft->setText(tm1.toString("yyyy-MM-dd hh:mm:ss.zzz"));
        m_labelright->setText(tm2.toString("yyyy-MM-dd hh:mm:ss.zzz"));
    }
    else
    {
        qint64 nTime1 = tm0.secsTo(tmStart); //求时间差
        qint64 nTime2 = tm0.secsTo(tmLast);  //求时间差
        int hour,minute,second;
        hour   = nTime1 / 3600;
        minute = nTime1 / 60 - hour * 60;
        second = nTime1 % 60;
        m_labelleft->setText(QString().sprintf("%02d:%02d:%02d",hour,minute,second));
        hour   = nTime2 / 3600;
        minute = nTime2 / 60 - hour * 60;
        second = nTime2 % 60;
        m_labelright->setText(QString().sprintf("%02d:%02d:%02d",hour,minute,second));
    }
    SetTimeLablePos(ui->wg2,timemode);

}

void WavePlot::MakePlot_Hash4(QVariant vx, QVariant vy, int nwave, int npoint)
{
    QVector<float> D1 = vx.value< QVector<float> >();
    QVector<float> D2 = vy.value< QVector<float> >();


    double spanx,div,div1;
    GetAixXSpan(spanx,div,m_nDisplayUnit);

    QCPGraph * pgraphy;
    for(int i=0;i<MAX_WAVE_NUM;i++)
    {
        m_pwave[i] = m_pWave[i];
    }
    static long nstep = 0;

    double fx=0.0f;
    double fx1=0.0f;
    double fy=0.0f;
    double fy1=0.0f;
    for(int i=0;i<npoint;i++)
    {
        fx = D1.at(i);
        nstep++;
        fx = nstep;
        fx1 /= 1000.0f;
        //fx /= div;
        for(int j=0;j<nwave;j++)
        {
            if(m_pwave[j])
            {
                fy = D2.at(i*nwave+j);
                m_pwave[j]->hzx.push_back(fx);
                m_pwave[j]->hzy.push_back(fy);
                fy1 = fy * m_pwave[j]->lv + m_pwave[j]->offset;
                m_pwave[j]->hxp.push_back(fx1);
                m_pwave[j]->hyp.push_back(fy1);
            }

        }
    }

    customPlot = ui->wg3;
    double x1 =0;
    double x2 = 0;
    double nsize = 2000000;
    double nx;

    for(int j=0;j<nwave;j++)
    {
        if(m_pwave[j])
        {
            pgraphy =  m_pwave[j]->pgraph;
            nx = m_pwave[j]->hxp.size();
            nx = nx - nsize;
            if(nx > 2)
            {
                m_pwave[j]->hzx.remove(0,nx);
                m_pwave[j]->hzy.remove(0,nx);
                m_pwave[j]->hxp.remove(0,nx);
                m_pwave[j]->hyp.remove(0,nx);
            }
            if(spanx >=1000)
            {
                x1 = m_pwave[j]->hxp.at(0);
                x2 = m_pwave[j]->hxp.at(m_pwave[j]->hxp.size()-1);
                pgraphy->setData(m_pwave[j]->hxp,m_pwave[j]->hyp);
            }
            else
            {
                x1 = m_pwave[j]->hzx.at(0);
                x2 = m_pwave[j]->hzx.at(m_pwave[j]->hzx.size()-1);
                pgraphy->setData(m_pwave[j]->hzx,m_pwave[j]->hyp);
            }

        }
    }



    QCustomPlot* plot = ui->wg2;

    //double div1 =  GetAixdiv(m_nDisplayUnit);
    //ax0 = wide/2;
    //ax0 /= 1000.0f;
    //ax0 *= (-1.0f);
    //ax1 = wide/2;
    //ax1 /= 1000.0f;

    div1 = spanx * 20;
    long div2;
    //div1/=1000.0;
    x1 =x2 - div1;
    long ax0 = x2;
    ax0 /= div1;
    if(ax0==0)
        ax0 = 1;
    x2 = ax0 * div1;
    x1 = x2 - div1;
    //x2 -= div1;
    plot->xAxis->setRange(x1,x2);
    customplot->xAxis->setTickLabels(false);
    double step = plot->xAxis->range().size();
    step /= 20;
    intTicker->setTickStep(step);
    customplot->xAxis->setTicker( intTicker ) ;
    plot->replot(QCustomPlot::rpQueuedReplot);

}

void WavePlot::MakePlot_Hash3()
{
    double fy;
    double fx1;
    double fy1;


    long nlen = 0;
    long px0 = 0;


     QCustomPlot* plot = ui->wg2;

     double ax0 = plot->xAxis->range().lower;
     double ax1 = plot->xAxis->range().upper;

     double wide = ax1 - ax0;

     double tspan;
     double span1;
     double div;

     QString stitle =  GetAixXSpan(span1,div,m_nDisplayUnit);
     customplot->xAxis->setLabel(stitle);
     double div1 =  GetAixdiv(m_nDisplayUnit);
     wide *= div1;
     // wide *= 1000.0;
     int nP0 = 0;
     int nP1 = 0;

     int nwide2=wide;

     QDateTime tm1 = QDateTime::currentDateTime();
     QDateTime tm2 = tm1;
     QCPGraph * pgraphy;
     for(int i=0;i<MAX_WAVE_NUM;i++)
     {
         m_pwave[i] = m_pWave[i];
     }


    for(int i=0;i<MAX_WAVE_NUM;i++)
    {
        pgraphy = nullptr;
        if(m_pWave[i])
        {
            m_pWave[i]->xp.clear();
            m_pWave[i]->yp.clear();
            //计算起始坐标点
            nlen = m_pWave[i]->y.count();
            px0 = 0;
            if(nlen >= wide)
            {
                px0 = nlen - wide;
                nlen = wide;

            }
            else {
            }
            tm1 = m_pWave[i]->tStart;
            tm2 = m_pWave[i]->tLast;
            nwide2=nlen;

            for(int j =0;j<nlen; j++ )
            {
                fx1 = j;// - wide/2;
                //fx1 /= 1000.0;
                fx1 /= div1;
                fy = m_pWave[i]->y[px0+j];
                fy1 = fy * m_pWave[i]->lv + m_pWave[i]->offset;
                m_pWave[i]->xp.push_back(fx1);
                m_pWave[i]->yp.push_back(fy1);
            }
            pgraphy =  m_pWave[i]->pgraph;
            pgraphy->setData(m_pWave[i]->xp,m_pWave[i]->yp);
            nP1 = m_pWave[i]->yp.count();
            nP0 = m_pWave[i]->y.count();
        }

    }


    ui->lEdit_Point->setText(QString("显示点数： %1,共  %2秒.").arg(nP1).arg(nP0 / 1000));
    customplot->xAxis->setRange(ax0,ax1);
    SetTickStep();
    //MakePlot_Time(tm1,tm2,nwide2);
    plot->replot(QCustomPlot::rpQueuedReplot);
}

void WavePlot::MakePlot_Hash2()
{

    double fy;
    double fx1;
    double fy1;


    long nlen = 0;
    long px0 = 0;


     QCustomPlot* plot = ui->wg2;

     double ax0 = plot->xAxis->range().lower;
     double ax1 = plot->xAxis->range().upper;

     double wide = ax1 - ax0;
     wide *= 1000;


     ax0 = wide/2;
     ax0 /= 1000.0f;
     ax0 *= (-1.0f);
     ax1 = wide/2;
     ax1 /= 1000.0f;

     int nP0 = 0;
     int nP1 = 0;

     int nwide2=wide;

     QDateTime tm0 = QDateTime::currentDateTime();
     QDateTime tm1 = tm0;
     QDateTime tm2 = tm0;
     QCPGraph * pgraphy;
    for(int i=0;i<MAX_WAVE_NUM;i++)
    {
        pgraphy = nullptr;
        if(m_pWave[i])
        {
            m_pWave[i]->xp.clear();
            m_pWave[i]->yp.clear();
            //计算起始坐标点
            nlen = m_pWave[i]->y.count();
            px0 = 0;
            if(nlen >= wide)
            {
                px0 = nlen - wide;
                nlen = wide;

            }
            else {
            }
            tm0 = m_pWave[i]->tStart;
            tm1 = m_pWave[i]->tStart.addMSecs(px0);
            tm2 = m_pWave[i]->tLast;
            nwide2=nlen;

            for(int j =0;j<nlen; j++ )
            {
                fx1 = j - wide/2;
                fx1 /= 1000.0;
                fy = m_pWave[i]->y[px0+j];
                fy1 = fy * m_pWave[i]->lv + m_pWave[i]->offset;
                m_pWave[i]->xp.push_back(fx1);
                m_pWave[i]->yp.push_back(fy1);
            }
            pgraphy =  m_pWave[i]->pgraph;
            pgraphy->setData(m_pWave[i]->xp,m_pWave[i]->yp);
            nP1 = m_pWave[i]->yp.count();
            nP0 = m_pWave[i]->y.count();
        }
    }

    ui->lEdit_Point->setText(QString("显示点数： %1,共  %2秒.").arg(nP1).arg(nP0 / 1000));
    customplot->xAxis->setRange(ax0,ax1);
    SetTickStep();
    MakePlot_Time(tm0,tm1,tm2,nwide2,m_nAixType);
    plot->replot(QCustomPlot::rpQueuedReplot);
}

void WavePlot::slot_WaveData_V1(QVariant vx, QVariant vy, int nwave, int npoint)
{
    QVector<float> D1 = vx.value< QVector<float> >();
    QVector<float> D2 = vy.value< QVector<float> >();

    ///获取已经读存在波形数量
    long nx = 0;  //波形缓冲池中记录数量
    for(int i=0;i<npoint;i++)
    {
        if(m_pWave[i])
        {
            nx = m_pWave[i]->x.count();
            break;
        }
    }

    ///添加记录到波形缓冲区
    double fx;
    double fy;
    for(int i=0;i<npoint;i++)
    {
        nx = nx +1;
        fx = D1.at(i);
        for(int j=0;j<nwave;j++)
        {
            if(m_pWave[j]->x.count()==0)
            {
               m_pWave[j]->ntick = 0;
               QDateTime tm = QDateTime::currentDateTime();
               m_pWave[j]->tStart = tm.addMSecs((-1)*npoint);
               m_pWave[j]->tLast  = tm;
            }
            fy = D2.at(i*nwave+j);
            m_pWave[j]->x.push_back(m_pWave[j]->ntick++);
            m_pWave[j]->y.push_back(fy);
        }
        //自动录播处理
        if(m_bAutoRecording)
        {
            m_nRecordCount++;
            if(m_nRecordCount == 20000)
            {
                m_nRecordCount = 0;
                //处理数据缓冲池 并且自动存数据
                emit sig_AutoRecord();

            }

        }
    }

    //录播时间处理
    PlotWaveTime();
    ///记录数大于100万条后 自动删除新加的 并且调整时间戳
    long npop=0;
    for(int j=0;j<nwave;j++)
    {
        if(m_pWave[j]->x.count() > II_MAXPOINT_WVAE)
        {
            npop = m_pWave[j]->x.count() - II_MAXPOINT_WVAE;
            m_pWave[j]->tStart = m_pWave[j]->tStart.addMSecs(npop);
            m_pWave[j]->tLast  = m_pWave[j]->tLast.addMSecs(npop);
            m_pWave[j]->x.remove(0,npop);
            m_pWave[j]->y.remove(0,npop);
        }
        else {
           m_pWave[j]->tLast =  m_pWave[j]->tLast.addMSecs(npoint);
        }
    }

    ///生成波形显示区域

    //MakePlot_Hash2();

    D1.clear();
    D2.clear();
}

void WavePlot::slot_WaveData_V2(QVariant vx, QVariant vy, int nwave, int npoint)
{
   m_plotrtdata.PushData(vx,vy,nwave,npoint);
#if PLOT_WAVE_02
   realtimeDataSlot();
#endif
}

void WavePlot::slot_WaveData1(QVariant vx, QVariant vy, int nwave, int npoint)
{
#if  PLOT_WAVE_01
        slot_WaveData_V1(vx,vy,nwave,npoint);
        MakePlot_Hash2();
#endif

#if  PLOT_WAVE_02
        slot_WaveData_V1(vx,vy,nwave,npoint);
        slot_WaveData_V2(vx,vy,nwave,npoint);
        //MakePlot_Hash3();
        MakePlot_Hash4(vx,vy,nwave,npoint);
#endif
}

void WavePlot::slot_WaveData(QVariant vx, QVariant vy, int nwave, int npoint)
{
    slot_WaveData1(vx,vy,nwave,npoint);
}

void WavePlot::selectionChanged()
{
    customplot = ui->wg2;


  // make top and bottom axes be selected synchronously, and handle axis and tick labels as one selectable object:
  if (customplot->xAxis->selectedParts().testFlag(QCPAxis::spAxis) || customplot->xAxis->selectedParts().testFlag(QCPAxis::spTickLabels) ||
      customplot->xAxis2->selectedParts().testFlag(QCPAxis::spAxis) || customplot->xAxis2->selectedParts().testFlag(QCPAxis::spTickLabels))
  {
    customplot->xAxis2->setSelectedParts(QCPAxis::spAxis|QCPAxis::spTickLabels);
    customplot->xAxis->setSelectedParts(QCPAxis::spAxis|QCPAxis::spTickLabels);
  }
  // make left and right axes be selected synchronously, and handle axis and tick labels as one selectable object:
  if (customplot->yAxis->selectedParts().testFlag(QCPAxis::spAxis) || customplot->yAxis->selectedParts().testFlag(QCPAxis::spTickLabels) ||
      customplot->yAxis2->selectedParts().testFlag(QCPAxis::spAxis) || customplot->yAxis2->selectedParts().testFlag(QCPAxis::spTickLabels))
  {
    customplot->yAxis2->setSelectedParts(QCPAxis::spAxis|QCPAxis::spTickLabels);
    customplot->yAxis->setSelectedParts(QCPAxis::spAxis|QCPAxis::spTickLabels);
  }

  // synchronize selection of graphs with selection of corresponding legend items:
  for (int i=0; i<customplot->graphCount(); ++i)
  {
    QCPGraph *graph = customplot->graph(i);
    QCPPlottableLegendItem *item = customplot->legend->itemWithPlottable(graph);
    if (item->selected() || graph->selected())
    {
      item->setSelected(true);
      //注意：这句需要Qcustomplot2.0系列版本
      graph->setSelection(QCPDataSelection(graph->data()->dataRange()));
      //这句1.0系列版本即可
      //graph->setSelected(true);

    }
  }

}

void WavePlot::Save_RecordData20S(QString filename)
{
    /*
     QDateTime tm = QDateTime::currentDateTime();
    QString path = GetRtWavePath();
    QString filename = QString().sprintf("RTW_%04d%02d%02d_%02d%02d%02d.csv",
                                         tm.date().year(),
                                         tm.date().month(),
                                         tm.date().day(),
                                         tm.time().hour(),
                                         tm.time().minute(),
                                         tm.time().second());
    QString filename = path +"/" + filename;
    qDebug()<<"realtime wave csv file： "<<filename;
    */

    QFile file(filename);//创建文件对象
    bool ret = file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text);//写内容到文件中
    if(!ret)
    {
        file.close();
        return;
    }

    QString scode;
    QTextStream in(&file);
    QString shead = "CONV.A Realtime WAVE data";
    in<<shead<< '\n'<< '\n';

    //显示相关信息
     int ncount =0;
    for(int i=0;i<MAX_WAVE_NUM;i++)
    {
        if(m_pWave[i])
        {
            ncount = m_pWave[i]->y.count();
            break;
        }
    }
    if(ncount<1)
    {
        file.close();
        return ;
    }
    QString info = ui->pErrorDesc->toPlainText().trimmed();

    info = "备注信息,"+info;
    in<<info<< '\n'<< '\n';

    shead = "通道,参数ID,名称,放大倍数,偏移";
    in<<shead<< '\n';
    //通道信息
    QString tag;
    Conv_PARA* para;
    for(int i=0;i<MAX_WAVE_NUM;i++)
    {
        shead = QString("CH%1").arg(i);

        if(m_pWave[i])
        {
            para = m_pWave[i]->pPara;
            tag=para->Net+QString().sprintf("-%02d:%02d",para->NetID.toInt(),para->No.toInt());
            shead = shead+","+tag+","+para->VName;
            tag = QString().sprintf("%0.3f,%0.3f",m_pWave[i]->lv,m_pWave[i]->offset);
            shead = shead + ","+tag;
        }
        else
        {
            shead = shead + ",,,,,";

        }
        in<<shead<< '\n';
    }



    QString scount = QString("记录数,%1").arg(ncount);
    in<<scount<< '\n'<< '\n';

    scode="序号";
    for(int i=0;i<12;i++)
    {
        scode = scode + ","+QString().sprintf("CH%02d",i+1);
    }
    in<<scode<< '\n';

    int n0 = 0;
    int nlong = 20000;  //20秒 * 1000
    if(ncount> nlong)
        n0 = ncount-nlong;
    else if(ncount< nlong)
        nlong = ncount;

    for(int i=0;i<nlong;i++)
    {
        scode = QString("%1").arg(i);
        for(int j=0;j<MAX_WAVE_NUM;j++)
        {
            if(m_pWave[j])
            {
               scode += QString().sprintf(",%0.3f", m_pWave[j]->y[i+n0]);

            }
            else
            {
                scode +=",0.0";
            }
        }
        in<<scode<< '\n';
    }

    file.close();

}

void WavePlot::Save_scvData20S(QString filename)
{
    /*
     QDateTime tm = QDateTime::currentDateTime();
    QString path = GetRtWavePath();
    QString filename = QString().sprintf("RTW_%04d%02d%02d_%02d%02d%02d.csv",
                                         tm.date().year(),
                                         tm.date().month(),
                                         tm.date().day(),
                                         tm.time().hour(),
                                         tm.time().minute(),
                                         tm.time().second());
    QString filename = path +"/" + filename;
    qDebug()<<"realtime wave csv file： "<<filename;
    */

    QFile file(filename);//创建文件对象
    bool ret = file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text);//写内容到文件中
    if(!ret)
    {
        file.close();
        return;
    }

    QString scode;
    QTextStream in(&file);
    QString shead = "CONV.A Realtime WAVE data";
    in<<shead<< '\n'<< '\n';

    //显示相关信息
     int ncount =0;
    for(int i=0;i<MAX_WAVE_NUM;i++)
    {
        if(m_pWave[i])
        {
            ncount = m_pWave[i]->y.count();
            break;
        }
    }
    if(ncount<1)
    {
        file.close();
        return ;
    }
    QString info = ui->pErrorDesc->toPlainText().trimmed();

    info = "Remarks,"+info;
    in<<info<< '\n'<< '\n';

    shead = "channel,ID,name,Magnification,offset";
    in<<shead<< '\n';
    //通道信息
    QString tag;
    Conv_PARA* para;
    for(int i=0;i<MAX_WAVE_NUM;i++)
    {
        shead = QString("CH%1").arg(i);

        if(m_pWave[i])
        {
            para = m_pWave[i]->pPara;
            tag=para->Net+QString().sprintf("-%02d:%02d",para->NetID.toInt(),para->No.toInt());
            shead = shead+","+tag+","+para->VName;
            tag = QString().sprintf("%0.3f,%0.3f",m_pWave[i]->lv,m_pWave[i]->offset);
            shead = shead + ","+tag;
        }
        else
        {
            shead = shead + ",,,,,";

        }
        in<<shead<< '\n';
    }



    QString scount = QString("Rows,%1").arg(ncount);
    in<<scount<< '\n'<< '\n';

    scode="Index";
    for(int i=0;i<12;i++)
    {
        scode = scode + ","+QString().sprintf("CH%02d",i+1);
    }
    in<<scode<< '\n';

    int n0 = 0;
    int nlong = 20000;  //20秒 * 1000
    if(ncount > nlong)
        n0 = ncount-nlong;
    else if(ncount < nlong)
        nlong = ncount;


    for(int i=0;i<nlong;i++)
    {
        scode = QString("%1").arg(i+1);
        for(int j=0;j<MAX_WAVE_NUM;j++)
        {
            if(m_pWave[j])
            {
               scode += QString().sprintf(",%0.3f", m_pWave[j]->y[i+n0]);

            }
            else
            {
                scode +=",0.0";
            }
        }
        in<<scode<< '\n';
    }

    file.close();

    qDebug()<<"\n---------------------------Save_scvData -------------------------------------";
    QMessageBox::information(this,"系统信息","成功导出CSV波形文件！");
}

void WavePlot::Save_scvData(QString filename)
{

    /*
     QDateTime tm = QDateTime::currentDateTime();
    QString path = GetRtWavePath();
    QString filename = QString().sprintf("RTW_%04d%02d%02d_%02d%02d%02d.csv",
                                         tm.date().year(),
                                         tm.date().month(),
                                         tm.date().day(),
                                         tm.time().hour(),
                                         tm.time().minute(),
                                         tm.time().second());
    QString filename = path +"/" + filename;
    qDebug()<<"realtime wave csv file： "<<filename;
    */

    QFile file(filename);//创建文件对象
    bool ret = file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text);//写内容到文件中
    if(!ret)
    {
        file.close();
        return;
    }

    QString scode;
    QTextStream in(&file);
    QString shead = "CONV.A Realtime WAVE data";
    in<<shead<< '\n'<< '\n';

    //显示相关信息
     int ncount =0;
    for(int i=0;i<MAX_WAVE_NUM;i++)
    {
        if(m_pWave[i])
        {
            ncount = m_pWave[i]->y.count();
            break;
        }
    }
    if(ncount<1)
    {
        file.close();
        return ;
    }
    QString info = ui->pErrorDesc->toPlainText().trimmed();

    info = "Remarks,"+info;
    in<<info<< '\n'<< '\n';

    shead = "channel,ID,name,Magnification,offset";
    in<<shead<< '\n';
    //通道信息
    QString tag;
    Conv_PARA* para;
    for(int i=0;i<MAX_WAVE_NUM;i++)
    {
        shead = QString("CH%1").arg(i+1);

        if(m_pWave[i])
        {
            para = m_pWave[i]->pPara;
            tag=para->Net+QString().sprintf("-%02d:%02d",para->NetID.toInt(),para->No.toInt());
            shead = shead+","+tag+","+para->VName;
            tag = QString().sprintf("%0.3f,%0.3f",m_pWave[i]->lv,m_pWave[i]->offset);
            shead = shead + ","+tag;
        }
        else
        {
            shead = shead + ",,,,,";

        }
        in<<shead<< '\n';
    }



    QString scount = QString("Rows,%1").arg(ncount);
    in<<scount<< '\n'<< '\n';

    scode="Index";
    for(int i=0;i<12;i++)
    {
        scode = scode + ","+QString().sprintf("CH%02d",i+1);
    }
    in<<scode<< '\n';

    for(int i=0;i<ncount;i++)
    {
        scode = QString("%1").arg(i);
        for(int j=0;j<MAX_WAVE_NUM;j++)
        {
            if(m_pWave[j])
            {
               scode += QString().sprintf(",%0.3f", m_pWave[j]->y[i]);

            }
            else
            {
                scode +=",0.0";
            }
        }
        in<<scode<< '\n';
    }

    file.close();

    qDebug()<<"\n---------------------------Save_scvData -------------------------------------";
    QMessageBox::information(this,"系统信息","成功导出CSV波形文件！");

}


void WavePlot::on_pButton_Save_clicked()
{
    Save_Data();
}

void WavePlot::on_cmdBox_line_currentIndexChanged(int index)
{
    m_nAixType = index;
    SetTimeLablePos(ui->wg2,m_nAixType);
}

void WavePlot::on_pBtn_lubo_clicked()
{
    m_bAutoRecording = !m_bAutoRecording;
    if(m_bAutoRecording)
    {
        QDateTime tm = QDateTime::currentDateTime();
        m_sRecord = QString().sprintf("%04d%02d%02d_%02d%02d%02d",
                                      tm.date().year(),
                                      tm.date().month(),
                                      tm.date().day(),
                                      tm.time().hour(),
                                      tm.time().minute(),
                                      tm.time().second());

        //ui->pBtn_lubo->setText("停止录波");
        m_luboTime1 = tm;
        m_luboTime2 = tm;
        ui->lb_lubotime->setText("00:00:00");
        InitButtonStyleSheet(ui->pBtn_lubo,new QColor(255, 170, 0));
    }
    else
    {
         m_luboTime2 = QDateTime::currentDateTime();
         //ui->pBtn_lubo->setText("录波");
         InitButtonStyleSheet(ui->pBtn_lubo,nullptr);

         Slot_AutoRecord();
    }

}


QString WavePlot::GetLuboState(bool &bstate)
{
    QString sRet = "录波状态";
    if(m_bAutoRecording)
    {
        sRet = m_srocordstate + "   录波中      ";
    }
    else
    {
        sRet = m_srocordstate + "   录波停止   ";
    }

    bstate = m_bAutoRecording;
    return sRet;
}

void WavePlot::PlotWaveTime()
{
    QDateTime tm = QDateTime::currentDateTime();
    m_waveTime2 = tm;
    QString stime1;
    long tspan,nhour,nminute,nsecond;
    //录播时间处理
    if(m_bAutoRecording)
    {
        m_luboTime2 = tm;
        tspan = m_luboTime1.secsTo(m_luboTime2);
        nhour = tspan/3600;
        nminute = (tspan - nhour * 3600) /60;
        nsecond = tspan % 60;
        stime1 = QString().sprintf(" %02d:%02d:%02d ",nhour,nminute,nsecond);
        ui->lb_lubotime->setText(stime1);
        m_srocordstate = stime1;

    }
     tspan = m_waveTime1.secsTo(m_waveTime2);
     nhour = tspan/3600;
     nminute = (tspan - nhour * 3600) /60;
     nsecond = tspan % 60;
     //stime1 = QString().sprintf(">\n\n %02d:%02d:%02d ",nhour,nminute,nsecond);

     if(ui->pBtn_run->isEnabled())
         stime1 ="";
     else
         stime1 = QString().sprintf("%02d:%02d:%02d ",nhour,nminute,nsecond);
     ui->pBtn_run->setText(stime1);
}

