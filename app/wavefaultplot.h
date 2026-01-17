#ifndef WAVEFAULTPLOT_H
#define WAVEFAULTPLOT_H

#include <QWidget>
#include "qcustomplot.h"
#include "para.h"
#include "dlg_plot.h"

#include "XxwTracer.h"
#include <QObject>
#include <QList>
#include <QDataStream>
#include <QMetaType>
#include <QVariant>
#include <QMap>


extern PLOT_PARA m_cplotpara[MAX_WAVE_NUM];
namespace Ui {
class WaveFaultPlot;
}
#pragma execution_character_set("utf-8")

class WaveFaultPlot : public QWidget
{
    Q_OBJECT

public:
    explicit WaveFaultPlot(QWidget *parent = 0);
    ~WaveFaultPlot();

    void Init_Plot(QCustomPlot *customPlot);

signals:
    //void SetFaultWaves(QString sValue, int state);
    void SetFaultWaves(QString sValue, int state, int tspan,int channel);
    void UpdateWinTitile(QString title,int nPage);
private slots:
    void on_pBtn_run_clicked();
    void on_pBtn_SetAixX_clicked();
    void on_pBtn_SetAixY_clicked();
    void on_pBtn_stop_clicked();
    void on_pButton_Save_clicked();
    void on_pButton_Load_clicked();
    void on_pBtn_Load_clicked();
    void on_pBtn_SetPlot_clicked();
    void on_pBtn_Zoom_min_clicked();
    void on_pBtn_Zoom_Large_clicked();
    void on_pBtn_Zoom_left_clicked();
    void on_pBtn_Zoom_right_clicked();
    void on_pButton_LoadLB_clicked();

    void keyPressEvent(QKeyEvent *event);
    void keyReleaseEvent(QKeyEvent *event);

public slots:
    void OncbxChanged();
    void OnpBtnDeleteClick();
    void OnpBtnChPara();
    void OnpBtnChHit();
    void mousePress(QMouseEvent *e);
    void mouseDoubleClick(QMouseEvent *e);
    void mouseMove(QMouseEvent *e);
    void mouseRelease(QMouseEvent *e);    
    void mouseWheel(QWheelEvent *event);
    void moveReset();
    void SetAixY();
    void SetAixX();
    void slotFaultWavesEnd(int state);
    void ShowFaultWaves(FW_POINT *pfaultwave);
    void ShowFaultError(FW_POINT *pfaultwave);
    void contextMenuRequest(QPoint pos);
    void Trace_ResetZoom();
    void Trace_NextZoom();
    void Trace_LastZoom();
    void Trace_AddX1();
    void Trace_AddX2();
    void Trace_AddY1();
    void Trace_AddY2();
    void Trace_HideX1X2();
    void Trace_HideY1Y2();
    void Trace_line(QMouseEvent *e, int x_pos, int y_pos, QCustomPlot *plot);

    void Save_Data(bool bquest);
    void Save_scvData();
    bool Read_Data();
    void Read_Record();
    void OnMenuChan();
    void initChannel();
    void Menu_CHConfig();
    void ReadDeviceWave();
    void Dispay_Errors();
    void Channel_Select();
    void Open_PicDir();
    void WaveRecordRead(QString fileName, QString stype);
    void Open_DataDir();
    void Save_RtPicture();
    void Save_FaultPicture();
    void Open_RtPicDir();
    void Open_RtDataDir();
    void ReadFaultWave();
    void Save_Data2();
    void Save_Data1();
    void Save_WavePic();
    void Save_FaultData();
    void SetFileToolTips(QString tips);
private:
    Ui::WaveFaultPlot *ui;

public:
    QList<PLOTX*> m_aix;
    AIX_RANGE     m_aixrang;
    //PLOT_PARA m_cplotpara[MAX_WAVE_NUM];

    QPushButton *m_pBthit[MAX_WAVE_NUM];
    QCheckBox *m_chbox[MAX_WAVE_NUM];
    QLineEdit *m_ledit[MAX_WAVE_NUM];
    QPushButton* m_pBtnDele[MAX_WAVE_NUM];
    QPushButton* m_pBtnChPara[MAX_WAVE_NUM];
    double num[MAX_WAVE_NUM];
    bool m_bHit[MAX_WAVE_NUM] = {false};

public:
    QCustomPlot* customplot;
    QTimer  m_tm;
    QTimer dataTimer;
    FW_POINT* m_pfaultwave = nullptr;
    QString m_sfaultwave;
    QString m_sfaultpath;

    int m_nDisplayUnit = 3;
    int m_ncnt = 0;
    int clickNum = 0; //用于判断是偶数双击还是单数双击
    int ctrl_key  = KEY_STATE_Release;
    int shift_key =KEY_STATE_Release;
    int mousemid_key =KEY_STATE_Release;

    QList<XxwTracer *> m_dataTracers;//
    XxwTraceLine  *m_lineTracer = nullptr;//直线
    XxwTraceLine  *m_linetn[4] = {nullptr};//直线
    XxwTracer     *m_xnTracer[4] = {nullptr};//x轴

    QList<AIX_POS> m_AixPos;//
    int aix_index = 0;
    AIX_POS mouse_pos;
    AIX_POS aix_lastpos;
    int aix_zoom_direction  = 0;

    bool m_istrace[4] = {false};
    bool m_istracemove[4] = {false};
    float x_lastval[4];
    float y_lastval[4];

    int Displaych[12];
    QString Displaychstr[12];
    QString chstrPara[56];
    QString chstrName[56];
    Conv_PARA* chParaPtr[56];
    Conv_PARA* DisplayPtr[12];

     PLOT_PARA* m_RtWave[MAX_WAVE_NUM]={nullptr};  //存波形配置参数
    void Init_XAix();
    void LoadColorCfg();
    void SaveColorCfg();
    void SetCtrlPtr();
    void SetPlotLine(int index);
    void clearwave(QLineEdit *pEdit, int n);
    void ChangePlotPara(int index);
    void UpdateButtonColor();
    void SetButtonColor(QPushButton *button, QColor color);
    void SetButtonTextColor(QPushButton *button, QColor color, bool bhit);
    QString GetAixXSpan(double &span, double &div, int &nDisplayUnit);

    void InitPlotLine(int index);
    void OnpHitLine(int index, int bhit);
    int SavePlotChannel();
    void LoadPlotChannel();
    void hidwg();
    QString Getfilenames();
    QStringList GetErrorText(FW_POINT *pfaultwave);
    QString GetFaultWaveTime(FW_POINT *pfaultwave);
    void Init_Aix();

    int m_nWaveType = 0;  //#define WAVE_FAULT      0  #define WAVE_RECORD     1
    void SetDisplay(int nType);
    void ShowRtWaves();
    void ShowFaultWaves();
    void LoadLvCfg();
    void InitStyleSheet();

    QIcon icon_start;
    QIcon icon_stop;
    QIcon icon_add;
    QIcon icon_sub;
    QIcon icon_left;
    QIcon icon_right;
    QIcon icon_record;
    void InitIcon();
};

#endif // WAVEFAULTPLOT_H
