#include "wavefaultplot.h"
#include "ui_wavefaultplot.h"
#include "para.h"
#include <QSettings>
#include <QVector>
#include <QTimer>
#include <QTime>
#include <chconfig.h>
#include "dlgfaultmsg.h"
#include "dlg_faultch.h"
#include "globalpara.h"

QList<FW_POINT*> m_FaultWaveList;

WaveFaultPlot::WaveFaultPlot(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::WaveFaultPlot)
{
    ui->setupUi(this);
    this->setWindowIcon(QIcon(":/img/Ltd1"));

    setFocusPolicy(Qt::StrongFocus);
    installEventFilter(this);

    LoadPlotChannel();
    Init_XAix();
    LoadColorCfg();
    Init_Plot(ui->wg2);

    for(int i=0;i<MAX_WAVE_NUM;i++)
    {
        InitPlotLine(i);
    }
    SetCtrlPtr();
    SetAixX();

    initChannel();

    hidwg();

    Init_Aix();

    for(int i=0;i<MAX_WAVE_NUM;i++)
    {
       PLOT_PARA* plot_data = new PLOT_PARA();
       m_RtWave[i] = plot_data;
    }
    //m_nWaveType = WAVE_FAULT;
    SetDisplay(WAVE_FAULT);

    ui->pButton_LoadLB->hide();
    InitStyleSheet();
    UpdateButtonColor();

    mouse_pos.bzoom = false;
    mouse_pos.fx1 = 0;
    mouse_pos.fx2 = 1000;
    mouse_pos.fy1 = -2000;
    mouse_pos.fy2 = 2000;
    m_AixPos.push_back(mouse_pos);

    ui->pPosInfo->hide();
    ui->hScrollBarPlot->hide();

    SetAixX();
    SetAixY();

    /*
    InitButtonStyleSheet(ui->pBtn_run,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_stop,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_Zoom_min,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_Zoom_Large,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_Zoom_left,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_Zoom_right,new QColor(0, 170, 0));

    InitButtonStyleSheet(ui->pBtn_Load,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pButton_Load,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_SetAixY,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_SetAixX,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_SetPlot,new QColor(0, 170, 0));
    */

    InitIcon();


}

void WaveFaultPlot::InitStyleSheet()
{
    InitButtonStyleSheet(ui->pBtn_run,nullptr);
    InitButtonStyleSheet(ui->pBtn_stop,nullptr);
    InitButtonStyleSheet(ui->pBtn_Zoom_min,nullptr);
    InitButtonStyleSheet(ui->pBtn_Zoom_Large,nullptr);
    InitButtonStyleSheet(ui->pBtn_Zoom_left,nullptr);
    InitButtonStyleSheet(ui->pBtn_Zoom_right,nullptr);
    InitButtonStyleSheet(ui->pBtn_Load,nullptr);
    InitButtonStyleSheet(ui->pButton_Load,nullptr);
    InitButtonStyleSheet(ui->pBtn_SetAixY,nullptr);
    InitButtonStyleSheet(ui->pBtn_SetAixX,nullptr);
    InitButtonStyleSheet(ui->pBtn_SetPlot,nullptr);

    InitEditStyleSheet(ui->lEdit_Ymin);
    InitEditStyleSheet(ui->lEdit_Ymax);
    InitEditStyleSheet(ui->lEdit_Xmin);
    InitEditStyleSheet(ui->lEdit_Xmax);

    QFont font("微软雅黑",10); //使用微软雅黑字体，大小为14，加粗并斜体
    font.setBold(true);
    ui->pBtn_run->setFont(font);
    ui->pBtn_stop->setFont(font);
    ui->pBtn_Zoom_min->setFont(font);
    ui->pBtn_Zoom_Large->setFont(font);
    ui->pBtn_Zoom_left->setFont(font);
    ui->pBtn_Zoom_right->setFont(font);
    ui->lEdit_Xmin->setFont(font);
    ui->lEdit_Xmax->setFont(font);
    ui->pButton_Save->setFont(font);
    ui->lEdit_Ymin->setFont(font);
    ui->lEdit_Ymax->setFont(font);

    ui->pBtn_SetAixX->setFont(font);
    ui->pBtn_SetAixY->setFont(font);
}

void WaveFaultPlot::InitIcon()
{
    /*
    QIcon icon_start;
    QIcon icon_stop;
    QIcon icon_add;
    QIcon icon_sub;
    QIcon icon_left;
    QIcon icon_right;
     */
    icon_start.addPixmap(QPixmap(":/img/wavedown"));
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

    ui->pBtn_run->setText("");
    ui->pBtn_stop->setText("");
    ui->pBtn_Zoom_min->setText("");
    ui->pBtn_Zoom_Large->setText("");
    ui->pBtn_Zoom_left->setText("");
    ui->pBtn_Zoom_right->setText("");


}


void WaveFaultPlot::Init_Aix()
{
    ui->lEdit_Xmin->setText(QString("%1").arg(m_aixrang.x1));
    ui->lEdit_Xmax->setText(QString("%1").arg(m_aixrang.x2));
    ui->lEdit_Ymin->setText(QString("%1").arg(m_aixrang.y1));
    ui->lEdit_Ymax->setText(QString("%1").arg(m_aixrang.y2));

    SetAixX();
    SetAixY();
}

WaveFaultPlot::~WaveFaultPlot()
{
    delete ui;
}

void WaveFaultPlot::Init_Plot(QCustomPlot *customPlot)
{
    customplot = customPlot;

    customplot->setContextMenuPolicy(Qt::CustomContextMenu);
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

    //customplot->axisRect()->setupFullAxesBox();
    customplot->axisRect()->setRangeDrag(Qt::Horizontal|Qt::Vertical);
    //customplot->axisRect()->setRangeDrag(Qt::Horizontal);
    //#EEF7DF
    customplot->axisRect()->setBackground(QBrush(QColor(240,249,223)));//背景颜色色
    customplot->xAxis->grid()->setPen(QPen(QColor(180, 180, 180), 1, Qt::PenStyle::DashLine));//网格白色虚线
    customplot->yAxis->grid()->setPen(QPen(QColor(180, 180, 180), 1, Qt::PenStyle::DashLine));//网格白色虚线
    customplot->xAxis->grid()->setSubGridPen(QPen(QColor(50, 50, 50), 1, Qt::DotLine));//网格浅色点线
    customplot->yAxis->grid()->setSubGridPen(QPen(QColor(50, 50, 50), 1, Qt::DotLine));//网格浅色点线
    customplot->xAxis->grid()->setSubGridVisible(false);//显示x轴子网格线
    customplot->yAxis->grid()->setSubGridVisible(false);//显示要轴子网格线
    customplot->xAxis->grid()->setZeroLinePen(QPen(Qt::black));//x轴0线颜色白色
    customplot->yAxis->grid()->setZeroLinePen(QPen(Qt::black));//y轴0线颜色白色
    customplot->setBackground(QBrush(QColor(240,249,223)));


    QSharedPointer<QCPAxisTickerFixed> intTicker( new QCPAxisTickerFixed );
    //设置刻度之间的步长为1
    intTicker->setTickStep(10);
    //设置缩放策略
    intTicker->setScaleStrategy( QCPAxisTickerFixed::ssMultiples );
    //应用自定义整形ticker
    customplot->xAxis->setTicker( intTicker ) ;

    customplot->xAxis2->ticker()->setTickCount(Tick_XAix_COUNT);//主刻度
    customplot->xAxis2->ticker()->setTickStepStrategy(QCPAxisTicker::tssReadability);//可读性优于设置
    customplot->xAxis->ticker()->setTickCount(Tick_XAix_COUNT);//主刻度
    customplot->xAxis->ticker()->setTickStepStrategy(QCPAxisTicker::tssReadability);//可读性优于设置
    customplot->yAxis->ticker()->setTickCount(Tick_YAix_COUNT);//主刻度
    customplot->yAxis->ticker()->setTickStepStrategy(QCPAxisTicker::tssReadability);//可读性优于设置



    customplot->xAxis->setLabel("5ms/div");

    connect(customplot->xAxis, SIGNAL(rangeChanged(QCPRange)), customplot->xAxis2, SLOT(setRange(QCPRange)));
    connect(customplot->yAxis, SIGNAL(rangeChanged(QCPRange)), customplot->yAxis2, SLOT(setRange(QCPRange)));

    //设置基本坐标轴（左侧Y轴和下方X轴）可拖动、可缩放、曲线可选、legend可选、设置伸缩比例，使所有图例可见
    //customplot->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectPlottables);
    // customplot->setInteractions(QCP::iRangeDrag|QCP::iRangeZoom| QCP::iSelectAxes |
    //                                  QCP::iSelectLegend | QCP::iSelectPlottables);
    //设置基本坐标轴（左侧Y轴和下方X轴）可拖动、可缩放、曲线可选、legend可选、设置伸缩比例，使所有图例可见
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

    connect(customplot, SIGNAL(customContextMenuRequested(QPoint)), this, SLOT(contextMenuRequest(QPoint)));

    //0 起始位置
    moveReset();
    //SetAixY();
    customplot->setInteractions( QCP::iRangeZoom);
    /*
    customPlot->selectionRect()->setPen(QPen(Qt::black,1,Qt::DashLine));//虚线
    customPlot->selectionRect()->setBrush(QBrush(QColor(255,0,100,50)));//半透明浅蓝
    customPlot->setSelectionRectMode(QCP::SelectionRectMode::srmZoom);//模式：框选放大
    customPlot->setInteraction(QCP::iRangeDrag,true);//使能拖动
    */
    customplot->yAxis2->setVisible(false);//显示y轴2
    customplot->xAxis2->setVisible(false);//显示x轴2
    customplot->replot(QCustomPlot::rpQueuedReplot);
}

void WaveFaultPlot::Trace_ResetZoom()
{
    SetAixY();
    SetAixX();
    m_AixPos.clear();
}

void WaveFaultPlot::Trace_NextZoom()
{
    customplot = ui->wg2;
    aix_index++;
    if(aix_index < m_AixPos.count())
        ;
    else
        aix_index = m_AixPos.count() -1;

    mouse_pos = m_AixPos.at(aix_index);
    customplot->xAxis->setRange(mouse_pos.xlower,mouse_pos.xupper);
    customplot->yAxis->setRange(mouse_pos.ylower,mouse_pos.yupper);
    customplot->replot();



}
void WaveFaultPlot::Trace_LastZoom()
{
    customplot = ui->wg2;

    if(aix_index)
        aix_index--;
    if(aix_index < m_AixPos.count())
    {
        AIX_POS pos2 = m_AixPos.at(aix_index);
        customplot->xAxis->setRange(pos2.xlower,pos2.xupper);
        customplot->yAxis->setRange(pos2.ylower,pos2.yupper);
        customplot->replot();
        ui->pPosInfo->setText(QString("3-> rang [x(%1,%2),y(%3,%4)]").arg(pos2.xlower).arg(pos2.xupper).arg(pos2.ylower).arg(pos2.yupper));
    }

    //记录最后一次坐标
    if(aix_zoom_direction != MOUSE_DIRECION_LEFT)
    {
        m_AixPos.push_back(aix_lastpos);
        aix_zoom_direction = MOUSE_DIRECION_LEFT;
    }

}

void WaveFaultPlot::Menu_CHConfig()
{
  ChConfig *dlg =new ChConfig(this);
  if(dlg->exec() == QDialog::Accepted)
  {
     LoadPlotChannel();
  }

}



void WaveFaultPlot::contextMenuRequest(QPoint pos)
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
        /*
        menu->addAction("Move to top left", this, SLOT(moveLegend()))->setData((int)(Qt::AlignTop | Qt::AlignLeft));
        menu->addAction("Move to top center", this, SLOT(moveLegend()))->setData((int)(Qt::AlignTop | Qt::AlignHCenter));
        menu->addAction("Move to top right", this, SLOT(moveLegend()))->setData((int)(Qt::AlignTop | Qt::AlignRight));
        menu->addAction("Move to bottom right", this, SLOT(moveLegend()))->setData((int)(Qt::AlignBottom | Qt::AlignRight));
        menu->addAction("Move to bottom left", this, SLOT(moveLegend()))->setData((int)(Qt::AlignBottom | Qt::AlignLeft));
        */
    }
    else
    {
         QMenu* menu1 = new QMenu("曲线通道设置");
         QAction *pAction;
         QString str1;
         QString str2;
         int ndata;
        for(int i=0;i<12;i++)
        {
            QMenu* menu2 = new QMenu(QString().sprintf("CH%02d",i+1));
            for(int j=0;j<50;j++)
            {
                //菜单名称
                str2 = chstrName[j].trimmed();
                if(str2.length()<1)
                    str2 = QString().sprintf("参数%02d",j+1);

                ndata = i*100+ j;
                menu2->addAction(str2,this,SLOT(OnMenuChan()))->setData(ndata);
            }
            menu1->addMenu(menu2);

        }
        menu->addAction("设置测量光标X1", this, SLOT(Trace_AddX1()));
        menu->addAction("设置测量光标X2", this, SLOT(Trace_AddX2()));
        menu->addAction("隐藏测量光标X1X2", this, SLOT(Trace_HideX1X2()));
        menu->addSeparator();
        menu->addAction("设置测量光标Y1", this, SLOT(Trace_AddY1()));
        menu->addAction("设置测量光标Y2", this, SLOT(Trace_AddY2()));
        menu->addAction("隐藏测量光标Y1Y2", this, SLOT(Trace_HideY1Y2()));
        menu->addSeparator();
        menu->addAction("保存图片", this, SLOT(Save_WavePic()));
        /*
        menu->addAction("保存故障波形图片", this, SLOT(Save_Picture()));
        menu->addAction("打开图片目录", this, SLOT(Open_PicDir()));
        menu->addSeparator();
        menu->addAction("保存实时波形图片", this, SLOT(Save_RtPicture()));
        menu->addAction("打开图片目录", this, SLOT(Open_RtPicDir()));
        menu->addSeparator();

        menu->addAction("保存故障波形文件(fw)", this, SLOT(Save_Data2()));
        menu->addAction("导出故障波形文件(csv)", this, SLOT(Save_scvData()));
        menu->addAction("打开故障波形目录", this, SLOT(Open_DataDir()));
         */
        menu->addAction("保存故障波形", this, SLOT(Save_FaultData()));
        menu->addSeparator();
        //menu->addAction("读设备故障", this, SLOT(ReadFaultWave()));
        menu->addAction("故障信息分析", this, SLOT(Dispay_Errors()));
        menu->addSeparator();
        if(RoleConfigPermit())
            menu->addAction("故障通道配置", this, SLOT(Menu_CHConfig()));
        menu->addSeparator();
        menu->addAction("缩放 上一步", this, SLOT(Trace_LastZoom()));
        menu->addAction("缩放 下一步", this, SLOT(Trace_NextZoom()));
        menu->addAction("复位坐标", this, SLOT(Trace_ResetZoom()));




        /*
        QMenu menu;
        QAction *moveAction = menu.addAction("move back");
        menu.addAction("move back1");
        menu.addAction("move back2");
        */
        /*
        menu->addSeparator();
        menu->addAction("复位", this, SLOT(moveReset()));
        menu->addAction("左移", this, SLOT(moveLeft()));
        menu->addAction("右移", this, SLOT(moveRight()));
        menu->addAction("上移", this, SLOT(moveUp()));
        menu->addAction("下移", this, SLOT(moveDown()));
        */
    }
    menu->popup(customplot->mapToGlobal(pos));
}



void WaveFaultPlot::on_pBtn_SetPlot_clicked()
{
    if(m_nWaveType == WAVE_FAULT)
        Channel_Select();
}


void WaveFaultPlot::Init_XAix()
{
    PLOTX* aix = new PLOTX();
    aix->span = 1;
    aix->div = 1;
    aix->xTitle = "1ms/div";
    m_aix.push_back(aix);
    aix = new PLOTX();
    aix->span = 2;
    aix->div = 2;
    aix->xTitle = "2ms/div";
    m_aix.push_back(aix);
    aix = new PLOTX();
    aix->div = 5;
    aix->span = 5;
    aix->xTitle = "5ms/div";
    m_aix.push_back(aix);

    aix = new PLOTX();
    aix->div = 10;
    aix->span = 10;
    aix->xTitle = "10ms/div";
    m_aix.push_back(aix);
    aix = new PLOTX();
    aix->div = 20;
    aix->span = 20;
    aix->xTitle = "20ms/div";
    m_aix.push_back(aix);
    aix = new PLOTX();
    aix->div = 50;
    aix->span = 50;
    aix->xTitle = "50ms/div";
    m_aix.push_back(aix);

    aix = new PLOTX();
    aix->div = 100;
    aix->span = 100;
    aix->xTitle = "100ms/div";
    m_aix.push_back(aix);
    aix = new PLOTX();
    aix->div = 200;
    aix->span = 200;
    aix->xTitle = "200ms/div";
    m_aix.push_back(aix);
    aix = new PLOTX();
    aix->div = 500;
    aix->span = 500;
    aix->xTitle = "500ms/div";
    m_aix.push_back(aix);

    aix = new PLOTX();
    aix->div = 1000;
    aix->span = 1000;
    aix->xTitle = "1s/div";
    m_aix.push_back(aix);
    aix = new PLOTX();
    aix->div = 2000;
    aix->span = 2000;
    aix->xTitle = "2s/div";
    m_aix.push_back(aix);
    aix = new PLOTX();
    aix->div = 5000;
    aix->span = 5000;
    aix->xTitle = "5s/div";
    m_aix.push_back(aix);
    aix = new PLOTX();
    aix->div = 10000;
    aix->span = 10000;
    aix->xTitle = "10s/div";
    m_aix.push_back(aix);
    aix = new PLOTX();
    aix->div = 20000;
    aix->span = 20000;
    aix->xTitle = "20s/div";
    m_aix.push_back(aix);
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

void WaveFaultPlot::LoadLvCfg()
{
    QString sfile = GetConfigPath()+"/FaultWaveColor.ini";
    QSettings settings(sfile, QSettings::IniFormat);

    int r,g,b;
    for(int i=0;i<12;i++)
    {
        m_cplotpara[i].lv = settings.value(QString("Para/PLOT/lv_%1").arg(i),"1.00").toDouble();
        m_cplotpara[i].offset = settings.value(QString("Para/PLOT/offset_%1").arg(i),"0.00").toDouble();
    }
}

void WaveFaultPlot::LoadColorCfg()
{

    QString sfile = GetConfigPath()+"/FaultWaveColor.ini";
    QSettings settings(sfile, QSettings::IniFormat);

    int r,g,b;
    for(int i=0;i<12;i++)
    {
        m_cplotpara[i].lv = settings.value(QString("Para/PLOT/lv_%1").arg(i),"1.00").toDouble();
        m_cplotpara[i].offset = settings.value(QString("Para/PLOT/offset_%1").arg(i),"0.00").toDouble();
        r = settings.value(QString("Color/PLOT/red_%1").arg(i),"0").toInt();
        g = settings.value(QString("Color/PLOT/green_%1").arg(i),"0").toInt();
        b = settings.value(QString("Color/PLOT/blue_%1").arg(i),"0").toInt();
        m_cplotpara[i].color.setRgb(r,g,b);
    }

    m_aixrang.x1 = settings.value(QString("AIX/PLOT/x1"),"0").toDouble();
    m_aixrang.x2 = settings.value(QString("AIX/PLOT/x2"),"1000").toDouble();
    m_aixrang.y1 = settings.value(QString("AIX/PLOT/y1"),"-2000").toDouble();
    m_aixrang.y2 = settings.value(QString("AIX/PLOT/y2"),"2000").toDouble();


}

void WaveFaultPlot::SaveColorCfg()
{
    QString sfile = GetConfigPath()+"/FaultWaveColor.ini";

    qDebug()<<"path: "<< sfile;
    QSettings settings(sfile,QSettings::IniFormat);

    for(int i=0;i<12;i++)
    {
        settings.setValue(QString("Para/PLOT/lv_%1").arg(i),QString("%1").arg(m_cplotpara[i].lv));
        settings.setValue(QString("Para/PLOT/offset_%1").arg(i),QString("%1").arg(m_cplotpara[i].offset));
        settings.setValue(QString("Color/PLOT/red_%1").arg(i),QString("%1").arg(m_cplotpara[i].color.red()));
        settings.setValue(QString("Color/PLOT/green_%1").arg(i),QString("%1").arg(m_cplotpara[i].color.green()));
        settings.setValue(QString("Color/PLOT/blue_%1").arg(i),QString("%1").arg(m_cplotpara[i].color.blue()));
    }

    m_aixrang.x1 = ui->lEdit_Xmin->text().toDouble();
    m_aixrang.x2 = ui->lEdit_Xmax->text().toDouble();
    m_aixrang.y1 = ui->lEdit_Ymin->text().toDouble();
    m_aixrang.y2 = ui->lEdit_Ymax->text().toDouble();

    settings.setValue(QString("AIX/PLOT/x1"),QString("%1").arg(m_aixrang.x1));
    settings.setValue(QString("AIX/PLOT/x2"),QString("%1").arg(m_aixrang.x2));
    settings.setValue(QString("AIX/PLOT/y1"),QString("%1").arg(m_aixrang.y1));
    settings.setValue(QString("AIX/PLOT/y2"),QString("%1").arg(m_aixrang.y2));

}


void WaveFaultPlot::OnpBtnChPara()
{
    //颜色设置
    QPushButton * pbtn = (QPushButton*)sender();
    int index  = pbtn->objectName().right(pbtn->objectName().length()-8).toInt();
    index = index-1;
     ChangePlotPara(index);

     LoadPlotChannel();
     if(m_nWaveType == WAVE_FAULT)
         ShowFaultWaves(m_pfaultwave);
     else
         ShowRtWaves();

}

void WaveFaultPlot::OnpHitLine(int index,int bhit)
{
    QCPGraph *pgraph = m_cplotpara[index].pgraph;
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
}

void WaveFaultPlot::OnpBtnChHit()
{
    //颜色设置
    QPushButton * pbtn = (QPushButton*)sender();
    int index  = pbtn->objectName().right(pbtn->objectName().length()-11).toInt();
    index = index-1;

    if(m_bHit[index])
        m_bHit[index] = false;
    else
        m_bHit[index] = true;

    SetButtonTextColor(m_pBthit[index],m_cplotpara[index].color,m_bHit[index]);
    OnpHitLine(index,m_bHit[index]);

}

void WaveFaultPlot::UpdateButtonColor()
{

    for(int i=0;i<12;i++)
    {
        SetButtonColor(m_pBtnChPara[i],m_cplotpara[i].color);
        SetButtonTextColor(m_pBthit[i],m_cplotpara[i].color,m_bHit[i]);
    }
}


void WaveFaultPlot::SetCtrlPtr()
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
          m_ledit[i]->setFont(QFont("微软雅黑",9));
     }
     for(int i=0;i<MAX_WAVE_NUM;i++)
     {
         m_chbox[i]->setText("");
     }

}

void WaveFaultPlot::SetButtonColor(QPushButton *button,QColor color)
{

    QString str1 = QString("background-color: rgb(%1, %2, %3);").arg(color.red()).arg(color.green()).arg(color.blue());
    QString str2 = QString("QPushButton{%1;border:1px groove gray;border-radius:4px;padding:1px 4px;border-style: outset;} \
                           QPushButton:hover{background-color:rgb(229, 241, 251); color: black;}\
                           QPushButton:pressed{background-color:rgb(204, 228, 247);border-style: inset;}").arg(str1);



                           button->setStyleSheet(str2);;;
    button->setMinimumSize(30,25);
}

void WaveFaultPlot::SetButtonTextColor(QPushButton *button,QColor color,bool bhit)
{

    if(bhit)
    {
        QString str1 = QString("background-color: rgb(%1, %2, %3);").arg(color.red()).arg(color.green()).arg(color.blue());
        QString str2 = QString("QPushButton{font: 75 10pt '微软雅黑';%1;border:1px groove gray;border-radius:4px;padding:1px 4px;border-style: outset;} \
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

void WaveFaultPlot::OncbxChanged()
{
    //是否隐藏曲线
    QCheckBox * ckbox = (QCheckBox*)sender();

    int index  = ckbox->objectName().right(ckbox->objectName().length()-6).toInt();
    index = index -1;
    SetPlotLine(index);
    LoadPlotChannel();
    if(m_nWaveType == WAVE_FAULT)
        ShowFaultWaves(m_pfaultwave);
    else
        ShowRtWaves();

    OnpHitLine(index,m_bHit[index]);
}

void WaveFaultPlot::OnpBtnDeleteClick()
{
    //删除
    QPushButton * pbtn = (QPushButton*)sender();
    QString str1 = pbtn->objectName();
    int index  = pbtn->objectName().right(pbtn->objectName().length()-9).toInt();
    index = index - 1;
    clearwave(m_ledit[index],index);
    Displaychstr[index] ="";
    Displaych[index] = -1;
    SetPlotLine(index);
    SavePlotChannel();
    LoadPlotChannel();
    if(m_nWaveType == WAVE_FAULT)
        ShowFaultWaves(m_pfaultwave);
    else
        ShowRtWaves();
}


void WaveFaultPlot::clearwave(QLineEdit* pEdit,int n)
{
    pEdit->setText("");
    pEdit->setToolTip("");
    m_chbox[n]->setChecked(false);
    SetPlotLine(n);

}

void WaveFaultPlot::SetPlotLine(int index)
{
    if(index<0||index>=MAX_WAVE_NUM)
        return;

    if(m_chbox[index]->isChecked())
    {
        if(!m_cplotpara[index].pgraph)
        {
            m_cplotpara[index].pgraph = customplot->addGraph();
            customplot->replot(QCustomPlot::rpQueuedReplot);
        }
        else
            m_cplotpara[index].pgraph->setVisible(true);

    }
    else
    {
        if(m_cplotpara[index].pgraph)
        {
            m_cplotpara[index].pgraph->setVisible(false);
            customplot->replot(QCustomPlot::rpQueuedReplot);
        }
      //return ;
    }
    customplot->legend->item(index)->setTextColor(m_cplotpara[index].color);
    customplot->legend->item(index)->setSelectable(true);


    QCPGraph *pgraph = m_cplotpara[index].pgraph;
    if(pgraph)
    {
        QPen pen = pgraph->pen();
        pen.setColor(m_cplotpara[index].color);
        customplot->legend->setVisible(true);
        pgraph->setPen(pen);
        QPen pen2 = pgraph->selectionDecorator()->pen();
        pen2.setColor(m_cplotpara[index].color);
        pgraph->selectionDecorator()->setPen(pen2);
        pgraph->setName(QString().sprintf("CH%02d×% 4.2f+% 4.2f",index+1,m_cplotpara[index].lv,m_cplotpara[index].offset));
        customplot->replot(QCustomPlot::rpQueuedReplot);
    }
}


void WaveFaultPlot::InitPlotLine(int index)
{
    if(index<0||index>=MAX_WAVE_NUM)
        return;

    m_cplotpara[index].pgraph = customplot->addGraph();
    customplot->replot(QCustomPlot::rpQueuedReplot);
    m_cplotpara[index].pgraph->setVisible(true);
    QCPGraph *pgraph = m_cplotpara[index].pgraph;
    if(pgraph)
    {
        QPen pen = pgraph->pen();
        pen.setColor(m_cplotpara[index].color);
        customplot->legend->setVisible(true);
        pgraph->setPen(pen);
        QPen pen2 = pgraph->selectionDecorator()->pen();
        pen2.setColor(m_cplotpara[index].color);
        //pen2.setWidth(2);
        pgraph->selectionDecorator()->setPen(pen2);
        pgraph->setName(QString().sprintf("CH%02d×% 4.2f+% 4.2f",index+1,m_cplotpara[index].offset,m_cplotpara[index].lv));
        customplot->replot(QCustomPlot::rpQueuedReplot);
    }

}

void WaveFaultPlot::ChangePlotPara(int index)
{
    //ChangePlot(1);
    Dlg_Plot *plot = new Dlg_Plot();
    plot->m_para = m_cplotpara[index];
    plot->m_para.color.setRgb(m_cplotpara[index].color.red(),
                              m_cplotpara[index].color.green(),
                              m_cplotpara[index].color.blue());
    plot->SetPara(&plot->m_para);

    double spanx;
    double div;
    GetAixXSpan(spanx,div, m_nDisplayUnit);
    if(plot->exec() == QDialog::Accepted)
    {
        m_cplotpara[index] = plot->m_para;
        m_cplotpara[index].color.setRgb(plot->m_para.color.red(),
                                       plot->m_para.color.green(),
                                       plot->m_para.color.blue());

        m_cplotpara[index].offset = plot->m_para.offset;
        m_cplotpara[index].lv     = plot->m_para.lv;

        qDebug()<<"RGB:  "<<plot->m_para.color.red()<<plot->m_para.color.green()<<plot->m_para.color.blue()<<"\noffset："<<m_cplotpara[index].offset<<m_cplotpara[index].lv;

        //g_plot_para
        for(int i=0;i<m_cplotpara[index].y.count();i++)
        {
            m_cplotpara[index].y1[i] = m_cplotpara[index].y[i] * m_cplotpara[index].lv + m_cplotpara[index].offset;
            m_cplotpara[index].x1[i] = m_cplotpara[index].x[i] / spanx;
        }
        UpdateButtonColor();

        SaveColorCfg();

        SetPlotLine(index);

        ShowFaultWaves(m_pfaultwave);

    }

}



QString WaveFaultPlot::GetAixXSpan(double& span, double& div, int& nDisplayUnit)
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




/**
* @brief 鼠标双击事件
* @param e
*/
void WaveFaultPlot::mouseDoubleClick(QMouseEvent* e)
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

void WaveFaultPlot::Trace_line(QMouseEvent *e,int x_pos,int y_pos,QCustomPlot *plot)
{

    //像素坐标转成实际的x,y轴的坐标
    float x_val = plot->xAxis->pixelToCoord(x_pos);
    float y_val = plot->yAxis->pixelToCoord(y_pos);
    float xlower = plot->xAxis->range().lower;
    float xupper = plot->xAxis->range().upper;

    int ntrace=0;
    if(m_istrace[ntrace])
    {
        if(Q_NULLPTR == m_xnTracer[ntrace])
        {
            m_xnTracer[ntrace] = new XxwTracer(plot, XxwTracer::XAxisTracer,false);//x1轴
        }
        if(m_istracemove[ntrace])
        {
            m_xnTracer[ntrace]->updatePosition(x_val, y_val,0,0,false,xlower,xupper,1.0f);
            x_lastval[ntrace] = x_val;
            y_lastval[ntrace] = y_val;
            if(m_xnTracer[ntrace+1])
                m_xnTracer[ntrace+1]->updatePosition(x_lastval[ntrace+1],x_lastval[ntrace+1],x_val, y_val,true,xlower,xupper,1.0f);
        }
    }

    ntrace=1;
   if(m_istrace[ntrace])
   {
       if(Q_NULLPTR == m_xnTracer[ntrace])
       {
           m_xnTracer[ntrace] = new XxwTracer(plot, XxwTracer::XAxisTracer,true);//x2轴
       }
       if(m_istracemove[ntrace])
       {
           m_xnTracer[ntrace]->updatePosition(x_val, y_val,x_lastval[ntrace-1],x_lastval[ntrace-1],true,xlower,xupper,1.0f);
           x_lastval[ntrace] = x_val;
           y_lastval[ntrace] = y_val;
       }
   }
   ntrace=2;
  if(m_istrace[ntrace])
  {
      if(Q_NULLPTR == m_xnTracer[ntrace])
      {
          m_xnTracer[ntrace] = new XxwTracer(plot, XxwTracer::YAxisTracer,false);//y1轴
      }
      if(m_istracemove[ntrace])
      {
          m_xnTracer[ntrace]->updatePosition(x_val, y_val,0,0,false,xlower,xupper,1.0f);
          x_lastval[ntrace] = x_val;
          y_lastval[ntrace] = y_val;
          if(m_xnTracer[ntrace+1])
              m_xnTracer[ntrace+1]->updatePosition(y_lastval[ntrace+1],y_lastval[ntrace+1],x_val, y_val,true,xlower,xupper,1.0f);
      }
  }
  ntrace=3;
 if(m_istrace[ntrace])
 {
     if(Q_NULLPTR == m_xnTracer[ntrace])
     {
         m_xnTracer[ntrace] = new XxwTracer(plot, XxwTracer::YAxisTracer,true);//y2轴
     }
     if(m_istracemove[ntrace])
     {
         m_xnTracer[ntrace]->updatePosition(x_val, y_val,y_lastval[ntrace-1],y_lastval[ntrace-1],true,xlower,xupper,1.0f);
         x_lastval[ntrace] = x_val;
         y_lastval[ntrace] = y_val;
     }
 }

    if(Q_NULLPTR == m_linetn[0])
    {
        m_linetn[0] = new XxwTraceLine(plot,false,XxwTraceLine::VerticalLine);//直线
        m_linetn[1] = new XxwTraceLine(plot,true,XxwTraceLine::VerticalLine);//直线
        m_linetn[2] = new XxwTraceLine(plot,false,XxwTraceLine::HorizonLine);//直线
        m_linetn[3] = new XxwTraceLine(plot,true,XxwTraceLine::HorizonLine);//直线
    }

    m_linetn[0]->updatePosition(x_lastval[0], y_lastval[0]);
    m_linetn[1]->updatePosition(x_lastval[1], y_lastval[1]);
    m_linetn[2]->updatePosition(x_lastval[2], y_lastval[2]);
    m_linetn[3]->updatePosition(x_lastval[3], y_lastval[3]);

    plot->replot();//曲线重绘
}

/**
* @brief 鼠标移动事件
* @param e
*/
void WaveFaultPlot::mouseMove(QMouseEvent *e)
{
   QCustomPlot *plot = qobject_cast<QCustomPlot *>(sender());
   if(plot == customplot)
   {
       int x_pos = e->pos().x();
       int y_pos = e->pos().y();
       Trace_line(e,x_pos,y_pos,plot);
   }
   if(e->button() == Qt::MidButton)
   {

   }
}

/**
* @brief 鼠标单机
* @param e
*/
//int clickNum = 0; //用于判断是偶数双击还是单数双击
void WaveFaultPlot::mousePress(QMouseEvent* e)
{

    QCustomPlot *plot = qobject_cast<QCustomPlot *>(sender());
    if(plot == customplot)
    {
        m_istracemove[0] = false;
        m_istracemove[1] = false;
        m_istracemove[2] = false;
        m_istracemove[3] = false;

    }

    //if(m_AixPos.count()<1)
    //   Init_Range0();

    if(e->button() == Qt::MiddleButton)
    {
      mousemid_key = KEY_STATE_Press;
    }

    if(plot == customplot)
    {

     double x_pos = e->pos().x();
     double y_pos = e->pos().y();
     //像素坐标转成实际的x,y轴的坐标
     double x_val = plot->xAxis->pixelToCoord(x_pos);
     double y_val = plot->yAxis->pixelToCoord(y_pos);
     if(e->button() == Qt::LeftButton)
     {
         mouse_pos.fx1 = x_val;
         mouse_pos.fy1 = y_val;
         mouse_pos.bzoom = true;
         mouse_pos.xlower = plot->xAxis->range().lower;
         mouse_pos.xupper = plot->xAxis->range().upper;
         mouse_pos.ylower = plot->yAxis->range().lower;
         mouse_pos.yupper = plot->yAxis->range().upper;

         aix_lastpos = mouse_pos;
         ui->pPosInfo->setText(QString("1-> rang [x(%1,%2),y(%3,%4)]").arg(aix_lastpos.xlower).arg(aix_lastpos.xupper).arg(aix_lastpos.ylower).arg(aix_lastpos.yupper));
     }
     else
     {
         mouse_pos.bzoom = false;
     }

    }

    /*
    QList<AIX_POS> m_AixPos;//
    int aix_index = 0;
    AIX_POS mouse_pos;
     */

}

/**
* @brief 鼠标移动事件
* @param e
*/
void WaveFaultPlot::mouseRelease(QMouseEvent *e)
{
   QCustomPlot *plot = qobject_cast<QCustomPlot *>(sender());
   if(plot == customplot)
   {

    double x_pos = e->pos().x();
    double y_pos = e->pos().y();
    //像素坐标转成实际的x,y轴的坐标
    double x_val = plot->xAxis->pixelToCoord(x_pos);
    double y_val = plot->yAxis->pixelToCoord(y_pos);

    if(e->button() == Qt::MiddleButton)
    {
      mousemid_key = KEY_STATE_Release;
    }
    else if(e->button() == Qt::LeftButton)
    {
        if(mouse_pos.bzoom)
        {
            mouse_pos.fx2 = x_val;
            mouse_pos.fy2 = y_val;
            mouse_pos.bzoom = false;
            if(m_AixPos.count()> 10)
            {
                m_AixPos.removeAt(1);
            }
            //#define MOUSE_DIRECION_LEFT    0
            //#define MOUSE_DIRECION_RIGHT   1

            if(mouse_pos.fx2 - mouse_pos.fx1 >=1 )
            {
                m_AixPos.push_back(aix_lastpos);
                aix_index = m_AixPos.count();
                aix_zoom_direction = MOUSE_DIRECION_RIGHT;

                ui->pPosInfo->setText(QString("2-> rang [x(%1,%2),y(%3,%4)]").arg(aix_lastpos.xlower).arg(aix_lastpos.xupper).arg(aix_lastpos.ylower).arg(aix_lastpos.yupper));
            }
            else if(mouse_pos.fx2 - mouse_pos.fx1  <  0  /*-10*/)
            {
                Trace_LastZoom();
             }
            //QString str1 = QString().sprintf("x2 - x1: %0.4f - %0.4f = %0.4f  zoom \nindex %d\t hash %d\n",mouse_pos.fx2,mouse_pos.fx1,mouse_pos.fx2 - mouse_pos.fx1) + "\n" + QString().sprintf("y2 - y1: %0.4f - %0.4f = %0.4f",mouse_pos.fy2,mouse_pos.fy1,mouse_pos.fy2 - mouse_pos.fy1,aix_index,m_AixPos.count());
            //ui->pPosInfo->setText(str1);
        }
    }
    else
    {
        mouse_pos.bzoom = false;
    }

   }
   e->accept();

}

void WaveFaultPlot::mouseWheel(QWheelEvent *event)
{
    int numDegrees = event->delta();
    numDegrees /= 8;
    int nStep = 50;

    double x = event->x();
    double y = event->y();

    double x1 = customplot->xAxis->range().lower;
    double x2 = customplot->xAxis->range().upper;

    //double x3 = customplot->xAxis->pixelToCoord(x);
    //double y3 = customplot->yAxis->pixelToCoord(y);

    //ui->pPosInfo->setText(QString("x1=%1,x2=%2;mouse x= %3[%5],y=%4[%6]").arg(x1).arg(x2).arg(x).arg(y).arg(x3).arg(y3));
    double x0 = x2-x1;
    x0 /= nStep;

    double y1 = customplot->yAxis->range().lower;
    double y2 = customplot->yAxis->range().upper;
    double y0 = y2-y1;
    y0 /= nStep;

    if(x0 <1)
        x0 = 1;
    if(y0 <1)
        y0 = 1;

    if(numDegrees > 0) //向上滚动
    {
        if(ctrl_key == KEY_STATE_Press)
        {
            /*
            x1 += x0;
            x2 -= x0;
            if(x2-x1 > 0.5)
            {
              customplot->xAxis->setRange(x1,x2);
              customplot->replot(QCustomPlot::rpQueuedReplot);
            }*/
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
            customplot->replot(QCustomPlot::rpQueuedReplot);

        }
        else if( shift_key == KEY_STATE_Press)
        {
            y1 += y0;
            y2 -= y0;
            if(y2-y1 > 0.5)
            {
              customplot->yAxis->setRange(y1,y2);
              customplot->replot(QCustomPlot::rpQueuedReplot);
            }
        }
        else if(mousemid_key == KEY_STATE_Press)
        {
            y1 += y0;
            y2 += y0;

            customplot->yAxis->setRange(y1,y2);
            customplot->replot(QCustomPlot::rpQueuedReplot);
         }
        else
        {
            x1 += x0;
            x2 += x0;
            customplot->xAxis->setRange(x1,x2);
            customplot->replot(QCustomPlot::rpQueuedReplot);

        }

    }
    else if(numDegrees < 0){ //向下滚动

        if(ctrl_key == KEY_STATE_Press)
        {
            /*

            x1 -= x0;
            x2 += x0;
            //if(x2-x1 > 0.5)
            {
              customplot->xAxis->setRange(x1,x2);
              customplot->replot(QCustomPlot::rpQueuedReplot);
            }*/

            int xa = event->pos().x();
            double x = customplot->xAxis->pixelToCoord(xa);
            double x3 = x - x1;
            double x4 = x2 - x;
            double xrang1 = x2-x1;
            double xrang2 =  xrang1 + 2 * x0;
            double lv = xrang2 / xrang1;
            x3 *= lv;
            x4 *= lv;

            x1 = x - x3;
            x2 = x + x4;
            customplot->xAxis->setRange(x1,x2);
            customplot->replot(QCustomPlot::rpQueuedReplot);


        }
        else if( shift_key == KEY_STATE_Press)
        {
            y1 -= y0;
            y2 += y0;
            if(y2-y1 > 0.5)
            {
              customplot->yAxis->setRange(y1,y2);
              customplot->replot(QCustomPlot::rpQueuedReplot);
            }

        }
        else if(mousemid_key == KEY_STATE_Press)
        {
            y1 -= y0;
            y2 -= y0;

            customplot->yAxis->setRange(y1,y2);
            customplot->replot(QCustomPlot::rpQueuedReplot);
         }
        else
        {
            x1 -= x0;
            x2 -= x0;
            customplot->xAxis->setRange(x1,x2);
            customplot->replot(QCustomPlot::rpQueuedReplot);
        }

    }
    event->accept();
}

void WaveFaultPlot::Trace_AddX1()
{
    int ntrace = 0;
    m_istrace[ntrace] = true;
    m_istracemove[ntrace] = true;
    if(m_xnTracer[ntrace])
        m_xnTracer[ntrace]->setVisible(m_istrace[ntrace] );
    //if(m_linetn[ntrace])
    //    m_linetn[ntrace]->setVisible(m_istrace[ntrace]);


}
void WaveFaultPlot::Trace_AddX2()
{
    int ntrace = 1;
    m_istrace[ntrace] = true;
    m_istracemove[ntrace] = true;
    if(m_xnTracer[ntrace])
        m_xnTracer[ntrace]->setVisible(m_istrace[ntrace] );
    //if(m_linetn[ntrace])
    //    m_linetn[ntrace]->setVisible(m_istrace[ntrace]);

}

void WaveFaultPlot::Trace_AddY1()
{
    int ntrace = 2;
    m_istrace[ntrace] = true;
    m_istracemove[ntrace] = true;
    if(m_xnTracer[ntrace])
        m_xnTracer[ntrace]->setVisible(m_istrace[ntrace] );
    //if(m_linetn[ntrace])
    //    m_linetn[ntrace]->setVisible(m_istrace[ntrace]);
}

void WaveFaultPlot::Trace_AddY2()
{
    int ntrace = 3;
    m_istrace[ntrace] = true;
    m_istracemove[ntrace] = true;
    if(m_xnTracer[ntrace])
        m_xnTracer[ntrace]->setVisible(m_istrace[ntrace] );
    //if(m_linetn[ntrace])
    //    m_linetn[ntrace]->setVisible(m_istrace[ntrace]);
}

void WaveFaultPlot::Trace_HideX1X2()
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

void WaveFaultPlot::Trace_HideY1Y2()
{
    int ntrace = 2;
    m_istrace[ntrace] = false;
    m_istracemove[ntrace] = false;
    if(m_xnTracer[ntrace])
      m_xnTracer[ntrace]->setVisible(m_istrace[ntrace] );
    //if(m_linetn[ntrace])
    //    m_linetn[ntrace]->setVisible(m_istrace[ntrace]);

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

void WaveFaultPlot::Open_PicDir()
{
    QString strFilePath = "file:///" + GetFaultWavePicPath();
    QDesktopServices::openUrl(QUrl(strFilePath));
}

void WaveFaultPlot::Open_RtPicDir()
{
    QString strFilePath = "file:///" + GetRtWavePicPath();
    QDesktopServices::openUrl(QUrl(strFilePath));
}

void WaveFaultPlot::Open_DataDir()
{
    QString strFilePath = "file:///" + GetFaultWavePath();
    QDesktopServices::openUrl(QUrl(strFilePath));
}

void WaveFaultPlot::Open_RtDataDir()
{
    QString strFilePath = "file:///" + GetRecordPath();
    QDesktopServices::openUrl(QUrl(strFilePath));
}

void WaveFaultPlot::Save_WavePic()
{
    if(m_nWaveType == WAVE_RECORD)
    {
        Save_RtPicture();
    }
    else
    {
        Save_FaultPicture();
    }

}

void WaveFaultPlot::Save_FaultPicture()
{

    QDesktopWidget *desk = QApplication::desktop();
    QScreen * screen = QGuiApplication::primaryScreen();
    QPixmap p = screen->grabWindow(desk->winId());

    QString file1 = GetFaultWavePicPath() + "/FaultWave_"+QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss.jpg");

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

void WaveFaultPlot::Save_RtPicture()
{

    QDesktopWidget *desk = QApplication::desktop();
    QScreen * screen = QGuiApplication::primaryScreen();
    QPixmap p = screen->grabWindow(desk->winId());

    QString file1 = GetRtWavePicPath() + "/RtWave_"+QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss.jpg");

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



void WaveFaultPlot::moveReset()
{
    SetAixY();
    long nx1 = 0;
    long nx2 = ui->lEdit_Xmax->text().toDouble();
    customplot->xAxis->setRange(nx1,nx2);

    double ymin,ymax;
    ymin = ui->lEdit_Ymin->text().toDouble();
    ymax = ui->lEdit_Ymax->text().toDouble();
    customplot->yAxis->setRange(ymin,ymax);
    customplot->replot(QCustomPlot::rpQueuedReplot);
    m_nDisplayUnit = 3;
}

void WaveFaultPlot::SetAixY()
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

void WaveFaultPlot::SetDisplay(int nType)
{
    m_nWaveType = nType;
    QCustomPlot *customplot = ui->wg2;
    if(m_nWaveType == WAVE_FAULT)
    {
        ui->lEdit_Xmin->setText("0");
        ui->lEdit_Xmax->setText("1000");
        ui->pBtn_SetPlot->setEnabled(true);
        customplot->xAxis->setLabel("5ms/div");
        ui->pBtn_SetPlot->show();

    }
    else
    {
        ui->lEdit_Xmin->setText("0");
        ui->lEdit_Xmax->setText("20000");
        ui->pBtn_SetPlot->setEnabled(false);
        customplot->xAxis->setLabel("1s/div");
        ui->pBtn_SetPlot->hide();
    }
    SetAixX();

}

void WaveFaultPlot::SetAixX()
{
    customplot = ui->wg2;
    double xmin,xmax;
    xmin = ui->lEdit_Xmin->text().toDouble();
    xmax = ui->lEdit_Xmax->text().toDouble();
    customplot->xAxis->setRange(xmin,xmax);
    customplot->replot(QCustomPlot::rpQueuedReplot);
}



int WaveFaultPlot::SavePlotChannel()
{
    QString sfile = GetConfigPath()+"/PlotFaultChannel.ini";
    QSettings settings(sfile,QSettings::IniFormat);

    int nReadCh = 0;
    Conv_PARA* para;
    QString tag;
    for(int i=0;i<56;i++)
    {
        //settings.setValue(QString("CH/NAME/VName_%1").arg(i),chstrName[i]);
        settings.setValue(QString("CH/Para/NetID_%1").arg(i),chstrPara[i]);
    }

    for(int i=0;i<12;i++)
    {
        settings.setValue(QString("CH/Display/n_%1").arg(i),QString("%1").arg(Displaych[i]));
        //settings.setValue(QString("CH/Display/str_%1").arg(i),Displaychstr[i]);
    }
    return nReadCh;

}

void WaveFaultPlot::LoadPlotChannel()
{

    QString sfile = GetConfigPath()+"/PlotFaultChannel.ini";
    QSettings settings(sfile, QSettings::IniFormat);

    QString tag,Net,NetID,No,VName;

    Conv_PARA* para;
    for(int i=0;i<56;i++)
    {
        chstrName[i] = "";
        chstrPara[i] =  settings.value(QString("CH/Para/NetID_%1").arg(i),"").toString();
        para = GetMap_ConvPara(chstrPara[i]);

        if(para)
        {
            chstrName[i]  = para->VName;
        }
        chParaPtr[i] = para;
    }

    for(int i=0;i<12;i++)
    {

        Displaych[i] =  settings.value(QString("CH/Display/n_%1").arg(i),"-1").toInt();
        DisplayPtr[i] = nullptr;
        Displaychstr[i] = "";
        if(Displaych[i] >=0 && Displaych[i] <=56)
        {
            //para = GetMap_ConvPara(chstrPara[Displaych[i]] );
            para = chParaPtr[Displaych[i]] ;
            if(para)
            {
                Displaychstr[i] = para->VName;
                DisplayPtr[i] = para;
            }
        }
    }
}



void WaveFaultPlot::ReadDeviceWave()
{
    int channel = ui->cmdBox_line->currentIndex()+1;
     emit SetFaultWaves("故障波形",II_FAULTWAVE_SET,1500,channel);

    SavePlotChannel();

    //ui->pBtn_Load->setEnabled(false);
    ui->pBtn_run->setEnabled(false);

}

void WaveFaultPlot::on_pBtn_SetAixX_clicked()
{
    SetAixX();
    SaveColorCfg();
}
void WaveFaultPlot::on_pBtn_SetAixY_clicked()
{
    SetAixY();



    SaveColorCfg();
}

void WaveFaultPlot::on_pBtn_stop_clicked()
{
    emit SetFaultWaves("停止故障波形",II_WAVE_NULL,300,0);

    ui->pBtn_run->setEnabled(true);
    //ui->pBtn_Load->setEnabled(true);
}

void WaveFaultPlot::slotFaultWavesEnd(int state)
{
    m_pfaultwave = nullptr;
    if(m_FaultWaveList.count()>0)
        m_pfaultwave = m_FaultWaveList.at(m_FaultWaveList.count()-1);
    ShowFaultWaves(m_pfaultwave);

    //ui->pBtn_Load->setEnabled(true);
    ui->pBtn_run->setEnabled(true);

    Save_Data(0);
}


void WaveFaultPlot::ShowFaultWaves(FW_POINT* pfaultwave)
{
    if(!pfaultwave)
        return;
    //int d1 = D1[0];
    int npoint = 1000;

    double fx;
    double fy;

    double spanx;
    double div;
    GetAixXSpan(spanx,div,m_nDisplayUnit);

    double fx1;
    double fy1;
    //获取时间序号

    int nwave = 12;
    for(int index=0;index<nwave;index++)
    {
      m_cplotpara[index].x.clear();
      m_cplotpara[index].x1.clear();
      m_cplotpara[index].y.clear();
      m_cplotpara[index].y1.clear();
    }

    int nch = 0;

    //bool ParseValue1(Conv_PARA *vpara,double& fv,int& nv,shht sht)

    Conv_PARA *vpara;
    shht sht;
    int nv;

    for(int i=0;i<npoint;i++)
    {
        //显示12个通道数值
        for(int ch = 0;ch < 12;ch++)
        {
            fx = i;
            fx1 = fx;
            nch = Displaych[ch];
            if(nch<0||nch>=50)
                nch = 0;
            //fy = pfaultwave->faultpv[i].fw_ch.shval[ch];
            sht.short_v =  pfaultwave->faultpv[i].fw_ch.shval[nch];
            vpara = DisplayPtr[ch];
            //转换到实际对应的数值
            ParseValue1(vpara,fy,nv,sht);
            //fy = sht.short_v ;
            fy1 =  fy * m_cplotpara[ch].lv + m_cplotpara[ch].offset;

            m_cplotpara[ch].x.push_back(fx);
            m_cplotpara[ch].y.push_back(fy);
            m_cplotpara[ch].x1.push_back(fx1);
            m_cplotpara[ch].y1.push_back(fy1);
            //m_cplotpara[ch].y1.push_back(fy);
        }
    }


    QCPGraph * pgraphy;
    for(int ch=0;ch<MAX_WAVE_NUM;ch++)
    {
        if(m_cplotpara[ch].pgraph)
        {
            pgraphy=m_cplotpara[ch].pgraph;
            pgraphy->setData(m_cplotpara[ch].x1,m_cplotpara[ch].y1);
        }
    }

   customplot = ui->wg2;
   customplot->replot(QCustomPlot::rpQueuedReplot);

   ShowFaultError(pfaultwave);

}

void WaveFaultPlot::ShowFaultError(FW_POINT *pfaultwave)
{
    Conv_PARA* para;
    int flag1;
    int flag2;

    QString infoA = QString().sprintf("DateTime：%04d%02d%02d %02d%02d%02d    \nFaultCode::%04x %04x %04x %04x %04x %04x",
                                         m_pfaultwave->head.year+2000,
                                         m_pfaultwave->head.month,
                                         m_pfaultwave->head.day,
                                         m_pfaultwave->head.hour,
                                         m_pfaultwave->head.minute,
                                         m_pfaultwave->head.second,
                                         m_pfaultwave->head.code[0],
            m_pfaultwave->head.code[1],
            m_pfaultwave->head.code[2],
            m_pfaultwave->head.code[3],
            m_pfaultwave->head.code[4],
            m_pfaultwave->head.code[5] );

    QString infoB="";
    for(int i=0;i<6;i++)
    {
        para = chParaPtr[50+i];
        flag1 = pfaultwave->head.code[i];
        flag2 = 1;
        if(!para)
            continue;

        for(int j=0;j<16;j++)
        {
            if(flag2 & flag1)
            {
                infoB = infoB + para->xDesc[j] + "\n";
            }
            flag2 <<= 1;
        }
    }

    ui->pErrorInfo->setPlainText(infoA +"\n" + infoB);
    QString str1 = pfaultwave->logbuf;
    ui->pErrorDesc->setPlainText(str1);

}

void WaveFaultPlot::OnMenuChan()
{
    QAction * act1 = (QAction*)sender();
    QMenu* menu2 = (QMenu*)act1->parent();
    int nval = act1->data().toInt();
    int nch = nval / 100;
    int npt = nval % 100;

    //connect(m_chbox[i],SIGNAL(stateChanged(int)),this,SLOT(OncbxChanged()));
    //connect(m_pBtnDele[i],SIGNAL(clicked()),this,SLOT(OnpBtnDeleteClick()));
    //connect(m_pBtnChPara[i],SIGNAL(clicked()),this,SLOT(OnpBtnChPara()));

    m_chbox[nch]->setChecked(true);
    m_ledit[nch]->setText(act1->text());
    m_ledit[nch]->setToolTip(act1->text());

    Displaych[nch] = npt;
    Displaychstr[nch] = act1->text();
    SavePlotChannel();
    LoadPlotChannel();
    ShowFaultWaves(m_pfaultwave);
}

void WaveFaultPlot::initChannel()
{

    for(int nch=0;nch<12;nch++)
    {
        m_ledit[nch]->setText(chstrPara[nch]+ " "+ Displaychstr[nch] );
        m_ledit[nch]->setToolTip(chstrPara[nch]+ " "+ Displaychstr[nch]);
        if(Displaychstr[nch].length()>0)
        {
            m_chbox[nch]->setChecked(true);
            m_cplotpara[nch].pgraph->setVisible(true);
        }
        else {
            m_chbox[nch]->setChecked(false);
            m_cplotpara[nch].pgraph->setVisible(false);
        }
    }

    ui->cmdBox_line->clear();
    for(int nch=0;nch<50;nch++)
    {
        ui->cmdBox_line->addItem(QString().sprintf("%02d",nch+1));
    }
}
void WaveFaultPlot::Save_FaultData()
{
    if(m_nWaveType == WAVE_RECORD)
        return ;

    if(!m_pfaultwave)
        return ;

    QString path = GetFaultWavePath();
    QString filename = QString().sprintf("FW_%02d%02d%02d_%02d%02d%02d-%04x-%04x-%04x-%04x-%04x-%04x.fw",
                                         m_pfaultwave->head.year,
                                         m_pfaultwave->head.month,
                                         m_pfaultwave->head.day,
                                         m_pfaultwave->head.hour,
                                         m_pfaultwave->head.minute,
                                         m_pfaultwave->head.second,
                                         m_pfaultwave->head.code[0],
            m_pfaultwave->head.code[1],
            m_pfaultwave->head.code[2],
            m_pfaultwave->head.code[3],
            m_pfaultwave->head.code[4],
            m_pfaultwave->head.code[5] );

    if(m_sfaultpath!="")
        filename = m_sfaultpath +"/" + filename;
    else
        filename = path +"/"+ filename;

    bool bquest = true;
    if(bquest)
    {
        QString filename1 = QFileDialog::getSaveFileName(this, tr("保存故障波形"), filename, tr("故障波形文件( * fw);;故障波形文件( * csv)"));

        if(filename1.length() < 1)
            return;
        filename = filename1;
    }

    QStringList strList = filename.split(".");
    if(strList.count()>0)
    {
        QString sfix = strList.at(strList.count()-1);
        if(sfix=="csv")
        {
            //csv 文件
            QFile file(filename);//创建文件对象
            bool tag = file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text);//写内容到文件中
            if(!tag)
            {
                file.close();
                QMessageBox::information(this,"系统信息","保存失败！导出错误。");
                return;
            }

            QTextStream in(&file);
            QString shead = "CONV.A WAVE ERROSC";
            in<<shead<< '\n';
            QString stime = QString().sprintf("FaultTime:%02d-%02d-%02d %02d:%02d:%02d",
                                                   m_pfaultwave->head.year,
                      m_pfaultwave->head.month,
                      m_pfaultwave->head.day,
                      m_pfaultwave->head.hour,
                      m_pfaultwave->head.minute,
                      m_pfaultwave->head.second);
            in<<stime<< '\n';

            QString scode = QString().sprintf("FaultCode:%04x %04x %04x %04x %04x %04x",
                                               m_pfaultwave->head.code[0],
                  m_pfaultwave->head.code[1],
                  m_pfaultwave->head.code[2],
                  m_pfaultwave->head.code[3],
                  m_pfaultwave->head.code[4],
                  m_pfaultwave->head.code[5]);
            in<<scode<< '\n';

            scode="Index";
            for(int i=0;i<50;i++)
            {
                scode = scode + ","+QString().sprintf("CH%02d",i+1);
            }
            in<<scode<< '\n';

            for(int j=0;j<1000;j++)
            {
                scode=QString().sprintf("%d",j+1);
                for(int i=0;i<50;i++)
                {
                    scode = scode+ ","+QString().sprintf("%d",m_pfaultwave->faultpv[j].fw_ch.shval[i]);
                }
                in<<scode<< '\n';
            }
            scode="";

            QString str=ui->pErrorDesc->toPlainText().trimmed();
            in<<str<< '\n';
            file.close();
            QMessageBox::information(this,"系统信息","成功保存文件！");
        }
        else
        {
            //fw文件
            QFile file(filename);//创建文件对象
            bool tag = file.open(QIODevice::WriteOnly);//写内容到文件中
            if(!tag)
            {
                file.close();
                QMessageBox::information(this,"系统信息","保存失败！导出错误。");
                return;
            }
            //file.write((const char *)m_pfaultwave,sizeof(FW_POINT));//将text内容转化为字节数组

            //故障描述信息
            QString str=ui->pErrorDesc->toPlainText().trimmed();
            memset(m_pfaultwave->logbuf,0,200);
            memcpy(m_pfaultwave->logbuf,str.toUtf8(),str.toUtf8().length());
            long len1 = sizeof(FW_POINT);
            char* buf = new char[len1];
            memcpy(buf,m_pfaultwave,len1);

            file.write(buf,len1);
            delete buf;
            buf = nullptr;

            file.close();
            QMessageBox::information(this,"系统信息","成功保存文件！");
        }
    }

}



void WaveFaultPlot::Save_Data2()
{
    Save_Data(1);
}

void WaveFaultPlot::Save_Data1()
{
    Save_Data(0);
}

void WaveFaultPlot::Save_Data(bool bquest)
{
    if(m_nWaveType == WAVE_RECORD)
        return ;

    if(!m_pfaultwave)
        return ;

    QString path = GetFaultWavePath();
    QString filename = QString().sprintf("FW_%02d%02d%02d_%02d%02d%02d-%04x-%04x-%04x-%04x-%04x-%04x.fw",
                                         m_pfaultwave->head.year,
                                         m_pfaultwave->head.month,
                                         m_pfaultwave->head.day,
                                         m_pfaultwave->head.hour,
                                         m_pfaultwave->head.minute,
                                         m_pfaultwave->head.second,
                                         m_pfaultwave->head.code[0],
            m_pfaultwave->head.code[1],
            m_pfaultwave->head.code[2],
            m_pfaultwave->head.code[3],
            m_pfaultwave->head.code[4],
            m_pfaultwave->head.code[5] );    

    if(m_sfaultpath!="")
        filename = m_sfaultpath +"/" + filename;
    else
        filename = path +"/"+ filename;

    if(bquest)
    {
        QString filename1 = QFileDialog::getSaveFileName(this, tr("保存故障波形"), filename, tr("故障波形文件( * fw)"));

        if(filename1.length() < 1)
            return;
        filename = filename1;
    }

    //ui->lab_file->setText(filename);
    SetFileToolTips(filename);

    QFile file(filename);//创建文件对象
    bool tag = file.open(QIODevice::WriteOnly);//写内容到文件中
    if(!tag)
    {
        file.close();
        return;
    }
    //file.write((const char *)m_pfaultwave,sizeof(FW_POINT));//将text内容转化为字节数组

    //故障描述信息
    QString str=ui->pErrorDesc->toPlainText().trimmed();
    memset(m_pfaultwave->logbuf,0,200);
    memcpy(m_pfaultwave->logbuf,str.toUtf8(),str.toUtf8().length());
    long len1 = sizeof(FW_POINT);
    char* buf = new char[len1];
    memcpy(buf,m_pfaultwave,len1);

    file.write(buf,len1);
    delete buf;
    buf = nullptr;

    file.close();

    //QMessageBox::information(this,"系统信息","成功保存文件！")
}

void WaveFaultPlot::Save_scvData()
{

    if(m_nWaveType == WAVE_RECORD)
        return ;

    if(!m_pfaultwave)
        return ;

    QString path = GetFaultWavePath();
    QString filename = QString().sprintf("FW_%02d%02d%02d_%02d%02d%02d-%04x-%04x-%04x-%04x-%04x-%04x.csv",
                                         m_pfaultwave->head.year,
                                         m_pfaultwave->head.month,
                                         m_pfaultwave->head.day,
                                         m_pfaultwave->head.hour,
                                         m_pfaultwave->head.minute,
                                         m_pfaultwave->head.second,
                                         m_pfaultwave->head.code[0],
            m_pfaultwave->head.code[1],
            m_pfaultwave->head.code[2],
            m_pfaultwave->head.code[3],
            m_pfaultwave->head.code[4],
            m_pfaultwave->head.code[5] );

    if(m_sfaultpath!="")
        filename = m_sfaultpath +"/" + filename;
    else
        filename = path +"/" + filename;

    QString filename1 = QFileDialog::getSaveFileName(this, tr("保存故障波形"), filename, tr("故障波形文件( * csv)"));

    if(filename1.length() < 1)
        return;
    filename = filename1;


    qDebug()<<"wave csv file： "<<filename;

    QFile file(filename);//创建文件对象
    bool tag = file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text);//写内容到文件中
    if(!tag)
    {
        file.close();
        return;
    }

    QTextStream in(&file);
    QString shead = "CONV.A WAVE ERROSC";
    in<<shead<< '\n';
    QString stime = QString().sprintf("FaultTime:%02d-%02d-%02d %02d:%02d:%02d",
                                           m_pfaultwave->head.year,
              m_pfaultwave->head.month,
              m_pfaultwave->head.day,
              m_pfaultwave->head.hour,
              m_pfaultwave->head.minute,
              m_pfaultwave->head.second);
    in<<stime<< '\n';

    QString scode = QString().sprintf("FaultCode:%04x %04x %04x %04x %04x %04x",
                                       m_pfaultwave->head.code[0],
          m_pfaultwave->head.code[1],
          m_pfaultwave->head.code[2],
          m_pfaultwave->head.code[3],
          m_pfaultwave->head.code[4],
          m_pfaultwave->head.code[5]);
    in<<scode<< '\n';

    scode="Index";
    for(int i=0;i<50;i++)
    {
        scode = scode + ","+QString().sprintf("CH%02d",i+1);
    }
    in<<scode<< '\n';

    for(int j=0;j<1000;j++)
    {
        scode=QString().sprintf("%d",j+1);
        for(int i=0;i<50;i++)
        {
            scode = scode+ ","+QString().sprintf("%d",m_pfaultwave->faultpv[j].fw_ch.shval[i]);
        }
        in<<scode<< '\n';
    }
    scode="";

    QString str=ui->pErrorDesc->toPlainText().trimmed();
    in<<str<< '\n';
    file.close();

    qDebug()<<"\n---------------------------Save_scvData -------------------------------------";
    QMessageBox::information(this,"系统信息","成功导出CSV波形文件！");

}

bool WaveFaultPlot::Read_Data()
{    
    QString path = GetFaultWavePath();
    QString filename = QFileDialog::getOpenFileName(this, tr("读取波形文件"), path, tr("故障波形 (*.fw);;故障波形 (*.csv);;录波波形 (*.csv)"));

    QStringList list = filename.split('.');
    QStringList list1 = filename.split('/');
    int nPage = 5;

    if(list.count()>1)
    {
        QString subx = list.at(list.count()-1);
        if(subx == "csv")
        {
            WaveRecordRead(filename,"csv");
            //initChannel();
            emit UpdateWinTitile("波形文件:["+filename+"]",nPage);
            return true;
        }
        else
        {
            filename = filename.left(filename.length() - subx.length() );
            filename = filename+ "fw";
        }

    }
    if(filename.length() ==0)
        return false;
    //采用偷梁换柱的方法 把csv文件末尾换成fw 然后读取
    SetFileToolTips(filename);

    emit UpdateWinTitile("波形文件:["+filename+"]",nPage);

    QFileInfo fo(filename);

    if(!fo.isFile())
        return false;

    if(filename.length() != 0)
    {

        QFile file(filename);//创建文件对象
        bool tag = file.open(QIODevice::ReadOnly);//写内容到文件中
        if(!tag)
        {
            file.close();
            return false;
        }

        long len1 = sizeof(FW_POINT);
        char* buf = new char[len1];
        file.read(buf,len1);//将text内容转化为字节数组
        if(m_pfaultwave == nullptr)
            m_pfaultwave = new FW_POINT();
        memcpy(m_pfaultwave,buf,len1);
        delete buf;
        buf = nullptr;

        file.close();

        LoadPlotChannel();
        LoadLvCfg();
        initChannel();
        ShowFaultWaves(m_pfaultwave);
        SetDisplay(WAVE_FAULT);

        return true;
    }
    return false;
}

void WaveFaultPlot::SetFileToolTips(QString tips)
{
    ui->pButton_Load->setToolTip(tips);
}

void WaveFaultPlot::Read_Record()
{
    QString path = GetRecordPath();
    QString filename = QFileDialog::getOpenFileName(this, tr("读取文件"), path, tr( "录波波形文件 (*.csv);;故障波形文件 (*.csv)"));
    if(filename.trimmed().length()<1)
        return ;

    WaveRecordRead(filename,"csv");
}

void WaveFaultPlot::on_pButton_Save_clicked()
{
   Save_Data(1);
   //Save_scvData();
}

void WaveFaultPlot::on_pButton_Load_clicked()
{
    if(Read_Data())
    {
        SetAixX();
        SetAixY();
        m_AixPos.clear();

    }

}

void WaveFaultPlot::on_pBtn_Load_clicked()
{
   //ReadDeviceWave();
    ReadFaultWave();
}

void WaveFaultPlot::hidwg()
{
    ui->la_h1->setVisible(false);
    ui->pErrorInfo->setVisible(false);
    ui->pButton_Save->setVisible(false);
    ui->pErrorDesc->setVisible(false);
    ui->la_h1->setVisible(false);
    ui->pBtn_Load->setVisible(false);



}

QString WaveFaultPlot::Getfilenames()
{
    QString sfile;
    if(!m_pfaultwave)
    {
        sfile="";

    }
    else
    {

      sfile = QString().sprintf("FW_%02d%02d%02d_%02d%02d%02d-%04x-%04x-%04x-%04x-%04x-%04x",
                                         m_pfaultwave->head.year,
                                         m_pfaultwave->head.month,
                                         m_pfaultwave->head.day,
                                         m_pfaultwave->head.hour,
                                         m_pfaultwave->head.minute,
                                         m_pfaultwave->head.second,
                                         m_pfaultwave->head.code[0],
            m_pfaultwave->head.code[1],
            m_pfaultwave->head.code[2],
            m_pfaultwave->head.code[3],
            m_pfaultwave->head.code[4],
            m_pfaultwave->head.code[5] );
    }
     return sfile;
}

void WaveFaultPlot::Dispay_Errors()
{
  QString file;QString source; QString code; QString stime;QStringList list;
  file = Getfilenames();
  source = "CONV.A";
  if(m_pfaultwave)
  {
      code = QString().sprintf("%04x %04x %04x %04x %04x %04x",
                                              m_pfaultwave->head.code[0],
                 m_pfaultwave->head.code[1],
                 m_pfaultwave->head.code[2],
                 m_pfaultwave->head.code[3],
                 m_pfaultwave->head.code[4],
                 m_pfaultwave->head.code[5] );
  }

  list  = GetErrorText(m_pfaultwave);
  stime = GetFaultWaveTime(m_pfaultwave);
  DlgFaultMsg* dlg = new DlgFaultMsg(file,source,code,stime,list,this);
  dlg->exec();
}



QString WaveFaultPlot::GetFaultWaveTime(FW_POINT *pfaultwave)
{
    QString stime;
    if(pfaultwave)
    {

        stime = QString().sprintf("%04d-%02d-%02d %02d:%02d:%02d",
                                           m_pfaultwave->head.year+2000,
                                           m_pfaultwave->head.month,
                                           m_pfaultwave->head.day,
                                           m_pfaultwave->head.hour,
                                           m_pfaultwave->head.minute,
                                           m_pfaultwave->head.second);

    }

    return stime;

}

QStringList WaveFaultPlot::GetErrorText(FW_POINT *pfaultwave)
{
    QStringList list;

    if(pfaultwave)
    {
        Conv_PARA* para;
        int flag1;
        int flag2;

        QString infoB="";
        for(int i=0;i<6;i++)
        {
            para = chParaPtr[50+i];
            flag1 = pfaultwave->head.code[i];
            flag2 = 1;
            if(!para)
                continue;

            for(int j=0;j<16;j++)
            {
                if(flag2 & flag1)
                {
                    list.push_back(para->xDesc[j]);
                }
                flag2 <<= 1;
            }
        }
    }

    return list;
}

void WaveFaultPlot::Channel_Select()
{
    Dlg_Faultch* dlg = new Dlg_Faultch(this);
    if(dlg->exec() == QDialog::Accepted)
    {
       LoadPlotChannel();
       for(int i=0;i<MAX_WAVE_NUM;i++)
       {
           if(Displaych[i] >= 0)
           {
               m_chbox[i]->setChecked(true);
               m_ledit[i]->setText(chstrPara[i]+" "+Displaychstr[i]);
               m_ledit[i]->setToolTip(chstrPara[i]+" "+Displaychstr[i]);
           }
           else
           {
                m_chbox[i]->setChecked(false);
                m_ledit[i]->setText("");
                m_ledit[i]->setToolTip("");

           }

       }
       ShowFaultWaves(m_pfaultwave);
    }


}




void WaveFaultPlot::on_pBtn_Zoom_min_clicked()
{

    double x1 = customplot->xAxis->range().lower;
    double x2 = customplot->xAxis->range().upper;

    //if(x2-x1 > 40)

    x1 = x1+20;
    x2 = x2-20;

    customplot->xAxis->setRange(x1,x2);
    customplot->replot(QCustomPlot::rpQueuedReplot);

}

void WaveFaultPlot::on_pBtn_Zoom_Large_clicked()
{
    double x1 = customplot->xAxis->range().lower;
    double x2 = customplot->xAxis->range().upper;
    x1 = x1-20;
    x2 = x2+20;
    customplot->xAxis->setRange(x1,x2);
    customplot->replot(QCustomPlot::rpQueuedReplot);
}

void WaveFaultPlot::on_pBtn_Zoom_left_clicked()
{
    double x1 = customplot->xAxis->range().lower;
    double x2 = customplot->xAxis->range().upper;
    x1 = x1+20;
    x2 = x2+20;
    customplot->xAxis->setRange(x1,x2);
    customplot->replot(QCustomPlot::rpQueuedReplot);
}

void WaveFaultPlot::on_pBtn_Zoom_right_clicked()
{
    double x1 = customplot->xAxis->range().lower;
    double x2 = customplot->xAxis->range().upper;
    x1 = x1-20;
    x2 = x2-20;
    customplot->xAxis->setRange(x1,x2);
    customplot->replot(QCustomPlot::rpQueuedReplot);
}

void WaveFaultPlot::on_pBtn_run_clicked()
{
     ReadFaultWave();
}

void WaveFaultPlot::ReadFaultWave()
{

    m_sfaultpath ="";
    QString path = GetFaultWavePath();
    m_sfaultpath = QFileDialog::getExistingDirectory(this, tr("选择故障波形存储路径"), path,  QFileDialog::DontResolveSymlinks); //QFileDialog::ShowDirsOnly |
   if(m_sfaultpath != "")
   {
      ReadDeviceWave();
      SetDisplay(WAVE_FAULT);
   }
}



void WaveFaultPlot::WaveRecordRead(QString fileName,QString stype)
{
    static QMutex mutex;
    mutex.lock();
    QFile file(fileName);
    if (file.open(QIODevice::ReadOnly))
    {
        QTextStream out(&file);
        QStringList tempOption = out.readAll().split("\r\n");
        file.close();

        int i=0;
        Conv_PARA* para;
        QString tmp;
        if(tempOption.count()>0)
        {
            if(tempOption.at(i) == "CONV.A Realtime WAVE data")
            {
                for(int i=0;i<12;i++)
                {
                    m_RtWave[i]->x.clear();
                    m_RtWave[i]->y.clear();
                    m_RtWave[i]->x1.clear();
                    m_RtWave[i]->y1.clear();
                    DisplayPtr[i] = nullptr;
                    Displaychstr[i] = "";                    
                    m_ledit[i]->setText("");
                    m_ledit[i]->setToolTip("");
                    m_chbox[i]->setChecked(false);

                }

                for (int i = 5; i < tempOption.count(); i++)
                {
                    //第5-17行 通道信息
                    //通道	参数ID	名称	放大倍数	偏移
                    //CH0	A-02:05	电网B相电流有效值	10	0
                    if(i>=5 && i<17)
                    {
                        QStringList tempbar = tempOption.at(i).split(",");
                        if (tempbar.size() ==5)
                         {
                            Displaychstr[i-5] =  tempbar.at(1);
                            para = GetMap_ConvPara(Displaychstr[i-5]);
                            if(para)
                            {
                                DisplayPtr[i-5] = para;
                                Displaychstr[i-5] = para->VName;
                                m_ledit[i-5]->setText(para->sUUID +" "+ para->VName);
                                m_ledit[i-5]->setToolTip(para->sUUID +" "+ para->VName);
                                m_chbox[i-5]->setChecked(true);
                            }                         
                            tmp =  tempbar.at(3);
                            m_cplotpara[i-5].lv =tmp.toDouble();
                            tmp =  tempbar.at(4);
                            m_cplotpara[i-5].offset =tmp.toDouble();
                        }                       
                    }
                    else if(i>20)
                    {

                        QStringList tempbar = tempOption.at(i).split(",");
                        if (tempbar.size() ==13)
                         {
                            QString s1,s2;
                            for(int j=1;j<13;j++)
                            {
                                s1 = tempbar[0];
                                s2 = tempbar[j];
                                m_RtWave[j-1]->x.push_back( s1.toInt());
                                m_RtWave[j-1]->y.push_back( s2.toDouble());
                            }
                        }
                    }
                }
                ShowRtWaves();
                tempOption.clear();
                mutex.unlock();
                SetDisplay(WAVE_RECORD);
                return;
            }
            else if(tempOption.at(i) == "CONV.A WAVE ERROSC")
            {
                if(m_pfaultwave == nullptr)
                    m_pfaultwave = new FW_POINT();

                QString tmp1;
                for (int i = 1; i < tempOption.count(); i++)
                {
                    if(i==2) //故障码
                    {

                       QStringList temp1   = tempOption.at(i).split(":");
                       tmp1="";
                       if(temp1.count()>=2)
                           tmp1 = temp1.at(1);


                       QStringList tempbar = tmp1.split(" ");

                       if(tempbar.count() == 6)
                       {
                           bool ret ;
                           tmp1 = tempbar.at(0);
                           m_pfaultwave->head.code[0] = tmp1.toInt(&ret,16);
                           tmp1 = tempbar.at(1);
                           m_pfaultwave->head.code[1] = tmp1.toInt(&ret,16);
                           tmp1 = tempbar.at(2);
                           m_pfaultwave->head.code[2] = tmp1.toInt(&ret,16);
                           tmp1 = tempbar.at(3);
                           m_pfaultwave->head.code[3] = tmp1.toInt(&ret,16);
                           tmp1 = tempbar.at(4);
                           m_pfaultwave->head.code[4] = tmp1.toInt(&ret,16);
                           tmp1 = tempbar.at(5);
                           m_pfaultwave->head.code[5] = tmp1.toInt(&ret,16);
                       }


                    }
                    else if(i==1) //时间信息
                    {
                        ///QStringList tempbar = tempOption.at(i).split(":");
                        QString temp = tempOption.at(i);
                        if(temp.length()>10)
                        {
                            QString stime = temp.right(temp.length() - 10);
                            stime = "20"+stime;
                            QDateTime tm = QDateTime::fromString(stime,"yyyy-MM-dd hh:mm:ss");
                            m_pfaultwave->head.year=tm.date().year() - 2000;
                            m_pfaultwave->head.month=tm.date().month();
                            m_pfaultwave->head.day=tm.date().day();
                            m_pfaultwave->head.hour=tm.time().hour();
                            m_pfaultwave->head.minute=tm.time().minute();
                            m_pfaultwave->head.second=tm.time().second();

                        }
                        else
                        {
                            m_pfaultwave->head.year=0;
                            m_pfaultwave->head.month=0;
                            m_pfaultwave->head.day=0;
                            m_pfaultwave->head.hour=0;
                            m_pfaultwave->head.minute=0;
                            m_pfaultwave->head.second=0;
                            ;
                        }
                    }
                    else if(i>3)
                    {
                        QStringList tempbar = tempOption.at(i).split(",");
                        if(tempbar.count() == 51)
                        {
                            for(int j=0;j<50;j++)
                            {
                                tmp1 =  tempbar.at(j+1);
                                m_pfaultwave->faultpv[i-4].fw_ch.shval[j] = tmp1.toInt();
                            }

                        }
                    }
                }
                LoadPlotChannel();
                LoadLvCfg();
                initChannel();
                ShowFaultWaves(m_pfaultwave);
                tempOption.clear();
                mutex.unlock();
                SetDisplay(WAVE_FAULT);
                return;
            }

            tempOption.clear();
            mutex.unlock();
            //QMessageBox::information(this,"提示信息","事件记录文件错误，未知格式的文件。");
            return;
        }
    }
    mutex.unlock();
}

void WaveFaultPlot::ShowFaultWaves()
{
    SetDisplay(WAVE_RECORD);
}

void WaveFaultPlot::ShowRtWaves()
{
    int npoint = 0;

    double fx;
    double fy;

    double spanx;
    double div;
    GetAixXSpan(spanx,div,m_nDisplayUnit);

    double fx1;
    double fy1;
    //获取时间序号

    int nwave = 12;
    for(int index=0;index<nwave;index++)
    {
      m_cplotpara[index].x.clear();
      m_cplotpara[index].x1.clear();
      m_cplotpara[index].y.clear();
      m_cplotpara[index].y1.clear();
    }
    npoint = m_RtWave[0]->x.count();

    int nch = 0;

    Conv_PARA *vpara;
    shht sht;
    int nv;

    for(int i=0;i<npoint;i++)
    {
        //显示12个通道数值
        for(int ch = 0;ch < 12;ch++)
        {
            fx = m_RtWave[ch]->x.at(i);
            fx1 = fx;
            fy = m_RtWave[ch]->y.at(i);
            fy1 =  fy * m_cplotpara[ch].lv + m_cplotpara[ch].offset;

            m_cplotpara[ch].x.push_back(fx);
            m_cplotpara[ch].y.push_back(fy);
            m_cplotpara[ch].x1.push_back(fx1);
            m_cplotpara[ch].y1.push_back(fy1);
        }
    }


    QCPGraph * pgraphy;
    for(int ch=0;ch<MAX_WAVE_NUM;ch++)
    {
        if(m_cplotpara[ch].pgraph)
        {
            pgraphy=m_cplotpara[ch].pgraph;
            pgraphy->setData(m_cplotpara[ch].x1,m_cplotpara[ch].y1);
        }
    }

   customplot->xAxis->setRange(0,npoint);
   customplot = ui->wg2;
   customplot->replot(QCustomPlot::rpQueuedReplot);

   SetDisplay(WAVE_RECORD);
}

void WaveFaultPlot::on_pButton_LoadLB_clicked()
{
    Read_Record();
}
//int ctrl_key  = KEY_STATE_Release;
//int shift_key =KEY_STATE_Release;
void WaveFaultPlot::keyPressEvent(QKeyEvent *event)
{
    switch(event->key()){
    case Qt::Key_Shift:
        shift_key = KEY_STATE_Press;
        break;
    case Qt::Key_Control:
        ctrl_key = KEY_STATE_Press;
        break;
    }

}

void WaveFaultPlot::keyReleaseEvent(QKeyEvent *event)
{
    switch(event->key()){
    case Qt::Key_Shift:
        shift_key = KEY_STATE_Release;
        break;
    case Qt::Key_Control:
        ctrl_key = KEY_STATE_Release;
        break;
    }

}

/*******************
 * @author xxx
 * @method
 * @param
 * 鼠标抓取事件 点击曲线游标显示
*******************/

/*
void Integrate::mousePress(QMouseEvent *event)
{
    try {
        //定义鼠标距离游标的像素距离
        double distanceLV = m_lineLV->selectTest(event->pos(), false);
        double distanceRV = m_lineRV->selectTest(event->pos(), false);
        double distanceH  = m_lineH->selectTest(event->pos(), false);

        //定义游标标识，由上面的距离来决定移动那根游标
        if (event->button() == Qt::LeftButton && distanceLV <= 5 && customPlot->axisRect()->rect().contains(event->pos())){
            lLineV = true;
        }
        if (event->button() == Qt::LeftButton && distanceRV <= 5 && customPlot->axisRect()->rect().contains(event->pos())){
            rLineV = true;
        }
        if (event->button() == Qt::LeftButton && distanceH <= 5 && customPlot->axisRect()->rect().contains(event->pos())){
            bLineH = true;
        }
        //左右游标重合时，先移动右游标（非必须）
        if(event->button() == Qt::LeftButton){//鼠标左键判断
            if(customPlot->axisRect()->rect().contains(event->pos())){//鼠标点在图像内
                if(distanceLV <= 5 && distanceRV <= 5){//重合时
                    //这里获取曲线的最后一个值，以判断重合位置是否在末尾，如果是则先移动左游标，否则都先移动右游标
                    double end = tempXpoinLists[subscript].last();
                    double now = m_lineLV->point1->key();
                    if(now == end){
                        lLineV = true;
                        rLineV = false;
                    }else{
                        lLineV = false;
                        rLineV = true;
                    }
                }
                //三线重合时，先移动水平游标（非必须）
                if(distanceLV <= 5 && distanceRV <= 5 && distanceH <= 5){
                    lLineV = false;
                    rLineV = false;
                    bLineH = true;
                }
            }
        }
        customPlot->replot(QCustomPlot::rpQueuedReplot);
    } catch (...) {
        FERROR("系统发异常！");
    }
}

*/

/**
 * @brief Average::mouseRelease
 * @param e
 * 鼠标释放事件 关闭游标移动
 */

/*
void Integrate::mouseRelease(QMouseEvent *evet)
{
    lLineV = false;
    rLineV = false;
    bLineH = false;

}
*/
