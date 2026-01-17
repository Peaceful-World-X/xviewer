#ifndef WAVEPLOT_H
#define WAVEPLOT_H

#include <QWidget>
#include "qcustomplot.h"
#include "para.h"
#include "dlg_plot.h"
#include "cplotrtdata.h"

#include "XxwTracer.h"
#include <QObject>
#include <QList>

#include <QMetaType>
#include <QVariant>

#define WVAE_MODE_VERION_01   1
#define WVAE_MODE_VERION_02   1

//Q_DECLARE_METATYPE(QVector<float>)



extern PLOT_PARA m_plotpara[MAX_WAVE_NUM];

namespace Ui {
class WavePlot;
}

class WavePlot : public QWidget
{
    Q_OBJECT

public:
    explicit WavePlot(QWidget *parent = 0);
    ~WavePlot();

private slots:
    void mousePress(QMouseEvent* e);
    void mouseDoubleClick(QMouseEvent* e);
    void mouseMove(QMouseEvent *e);
    void mouseRelease(QMouseEvent *e);
    void keyPressEvent(QKeyEvent *event);
    void keyReleaseEvent(QKeyEvent *event);
    void mouseWheel(QWheelEvent *event);

    void on_pBtn_SetAix_clicked();
    void on_pBtn_Zoom_right_clicked();
    void on_pBtn_run_clicked();
    void on_pBtn_stop_clicked();
    void on_pBtn_Zoom_left_clicked();
    void on_pBtn_Zoom_min_clicked();
    void on_pBtn_Zoom_Large_clicked();
    void selectionChanged();
    void on_pButton_Save_clicked();
    void AixType1();
    void AixType2();
    void on_cmdBox_line_currentIndexChanged(int index);
    void on_pBtn_lubo_clicked();

public:

signals:
    void SetWaves(QString sValue, int state,int tSpan);
    void sig_AutoRecord();

public slots:
    void setWavePlot(Conv_PARA* para,int nChannal);
    void ChangePlotPara(int index);
    void LoadColorCfg();
    void SaveColorCfg();
    void newWavePlot();
    void OncbxChanged();
    void OnpBtnDeleteClick();
    void OnpBtnChPara();
    void slotWaveState(int nstate);
    void slot_WaveData(QVariant vx, QVariant vy, int nwave, int npoint);  //波形数量   单条波形点数npoint
    void contextMenuRequest(QPoint pos);
    void moveLegend();

    //游标菜单处理
    void AixXAdd();
    void AixXSub();
    void Trace_ResetZoom();
    void Trace_AddX1();
    void Trace_AddX2();
    void Trace_AddY1();
    void Trace_AddY2();
    void Trace_HideX1X2();
    void Trace_HideY1Y2();
    void Save_Picture();
    void Save_Data();

    void slot_WaveData1(QVariant vx, QVariant vy, int nwave, int npoint);
    void slot_WaveData_V1(QVariant vx, QVariant vy, int nwave, int npoint);
    void slot_WaveData_V2(QVariant vx, QVariant vy, int nwave, int npoint);

    void Open_PicDir();

    void Save_scvData20S(QString filename);
    void Save_scvData(QString filename);
    void Save_Data20S();
    void AutoRecording();
    void StopRecording();
    void Slot_AutoRecord();
    void Save_RecordData20S(QString filename);
    void RecordPath();
    void OnpBtnChHit();
    void SetButtonTextColor(QPushButton *button, QColor color, bool bhit);

    void realtimeDataSlot();
    void inti_realtime_plot();
    void realtimepop();
    QString GetLuboState(bool &bstate);
    void on_bgGroup_toggled(int id, bool state);
private:
    Ui::WavePlot *ui;

public:
    QTimer  m_tm;
    QTimer dataTimer;
    QStatusBar *statusBar;
    PLOT_PARA* m_pwave[MAX_WAVE_NUM];
    QButtonGroup* m_customGroup;
    QRadioButton *m_RdTime1,*m_RdTime2;

    QCustomPlot* customplot;
    QCustomPlot* customPlot;
    CPlotData    m_plotrtdata;
    AIX_RANGE     m_aixrang;
    QSharedPointer<QCPAxisTickerFixed> intTicker;
    QSharedPointer<QCPAxisTickerTime>  timeTicker;
    QCPItemText *m_labelleft = nullptr;//显示的数值
    QCPItemText *m_labelright = nullptr;//显示的数值
    bool m_bAutoRecording  = false;
    int  m_nRecordCount = 0;
    int  m_nSaveCnt = 0;
    int ctrl_key  = KEY_STATE_Release;
    int shift_key =KEY_STATE_Release;
    QString m_sRecord;
    long m_nSpan2 = 20;
    int  m_nAixType = 1;



    /*
    QCPItemTracer* tracer1;
    QCPItemTracer* tracer2;
    bool    bTracer1;
    bool    bTracer2;

    QCPItemLine* linex1;
    QCPItemLine* linex2;
    QCPItemLine* liney1;
    QCPItemLine* liney2;
    */

    QList<PLOTX*> m_aix;
    void initPlotparaColor();
    void clearwave(QLineEdit *pEdit, int n);
    void Init_Plot(QCustomPlot *customPlot);
    void Init_XAix();
    void SetButtonColor(QPushButton *button, QColor color);
    int SavePlotChannel();
    void LoadPlotChannel();

public:
    QCheckBox *m_chbox[MAX_WAVE_NUM];
    QLineEdit *m_ledit[MAX_WAVE_NUM];
    QPushButton* m_pBtnDele[MAX_WAVE_NUM];
    QPushButton* m_pBtnChPara[MAX_WAVE_NUM];
    QPushButton *m_pBthit[MAX_WAVE_NUM];

    double num[MAX_WAVE_NUM];
    bool m_bHit[MAX_WAVE_NUM] = {false};

    //int n;

    double num2[MAX_WAVE_PLOT]={0};
    void init2();
    int nx1 =0;
    void Wave_Show(QCustomPlot *customPlot);

    int m_nDisplayUnit = 3;
    int m_ncnt = 0;
    int clickNum = 0; //用于判断是偶数双击还是单数双击

    void SetPlotLine(int index);
    void SetAixY();
    void SetCtrlPtr();

    void SetAixX(double span, int &nDisplayUnit);
    QString GetAixXSpan(double &span, double &div, int &nDisplayUnit);

    Conv_PARA *GetIniPara(QString tag, QString Net, QString NetID, QString No, QString VName);
    //void SetXWaveRangeSpan(int nDisplayUnit, int &x1, int &x2, int nspan, QCustomPlot *plot);

public:
    bool m_isShowTracer = true;//是否显示追踪器（鼠标在图中移动，显示对应的值）
    //XxwTracer *m_xTracer = nullptr;//x轴
    //XxwTracer *m_yTracer = nullptr;//y轴
    QList<XxwTracer *> m_dataTracers;//
    XxwTraceLine  *m_lineTracer = nullptr;//直线
    XxwTraceLine  *m_linetn[4] = {nullptr};//直线
    XxwTracer     *m_xnTracer[4] = {nullptr};//x轴

    bool m_istrace[4] = {false};
    bool m_istracemove[4] = {false};
    float x_lastval[4];
    float y_lastval[4];

    QDateTime m_luboTime1;
    QDateTime m_luboTime2;
    QDateTime m_waveTime1;
    QDateTime m_waveTime2;

public:
    ///
    /// \brief 设置是否显示鼠标追踪器
    /// \param show:是否显示
    ///
    void showTracer(bool show)
    {
        /*
        m_isShowTracer = show;
        if(m_xTracer)
            m_xTracer->setVisible(m_isShowTracer);
        foreach (XxwTracer *tracer, m_dataTracers)
        {
            if(tracer)
                tracer->setVisible(m_isShowTracer);
        }
        if(m_lineTracer)
            m_lineTracer->setVisible(m_isShowTracer);
            */
    }

    ///
    /// \brief 是否显示鼠标追踪器
    /// \return
    ///
    bool isShowTracer(){return m_isShowTracer;}
    void Trace_line(QMouseEvent *e, int x_pos, int y_pos, QCustomPlot *plot);
    void InitPlotLine(int index);
    void initYAix();
    void SetTimeLablePos(QCustomPlot *plot, int xlable);
    void SetTickStep();
    void DisplayLabs(QCustomPlot *plot);

    void MakePlot_Hash2();
    void MakePlot_Hash3();
    void MakePlot_Time(QDateTime tm0,QDateTime tmStart, QDateTime tmLast, int nwide, int timemode);
    void InitStyleSheet();
    void OnpHitLine(int index, int bhit);
    void UpdateButtonColor();

    void GetHisData();

    long xmid = 0;
    double GetAixdiv(int nDisplayUnit);
    void MakePlot_Hash4(QVariant vx, QVariant vy, int nwave, int npoint);
    void PlotWaveTime();

    QIcon icon_start;
    QIcon icon_stop;
    QIcon icon_add;
    QIcon icon_sub;
    QIcon icon_left;
    QIcon icon_right;
    QIcon icon_record;
    QString m_srocordstate = " 00:00:00";

    void InitIcon();
};

#endif // WAVEPLOT_H
