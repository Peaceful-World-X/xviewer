#ifndef PARA_H
#define PARA_H

#include <QString>
#include <QList>
#include <QTreeWidgetItem>
#include <QTreeWidget>
#include "qcustomplot.h"
#pragma pack(1)

#define MAX_WAVE_PLOT 1000
#define MAX_WAVE_NUM  12
#define WAVE_FAULT      0
#define WAVE_RECORD     1

#define SHOW_BORDER  2 //显示边界
#define PARA_NUM   8 //显示数量

#define MAX_WAVE_HASH_NUM  10000    //
#define KEY_STATE_Press    1
#define KEY_STATE_Release  0

#define MOUSE_DIRECION_LEFT    0
#define MOUSE_DIRECION_RIGHT   1

#define SYS_STATE_INDEX    16
#define SYS_STATE_MODE     17

#define MAX_FAULTWAVE_PLOT 1000
#define MAX_FAULWAVE_NUM   50

#define  FAULWAVE_ASC_PACKECT      1


#define II_WAVE_NULL  0   //无波形
#define II_WAVE_SET   1   //波形设置
#define II_WAVE_READ  2  //读波形
#define II_WAVE_STOP  3   //停止波形
#define II_WAVE_NEW   4   //波形返回消息

#define Tick_XAix_COUNT   20
#define Tick_YAix_COUNT   20

#define II_FAULTWAVE_SET   5   //故障波形状态

#define FAULTWAVE_STEP_0   0    //读状态
#define FAULTWAVE_STEP_1   1    //读数据包
#define FAULTWAVE_STEP_2   2    //中间状态
#define FAULTWAVE_STEP_3   3    //结束状态

#define PLOT_WAVE_01     1
#define PLOT_WAVE_02     0


union shht{
    short short_v;
    unsigned short unshort_v;
    char  char_v[2];
};

typedef struct {
    unsigned short time;
    unsigned short reg ;
    int nChan;
    shht         value;
}W_POINT;

typedef struct {
    double fx1;
    double fx2;
    double fy1;
    double fy2;
    bool bzoom;

    double xlower;
    double xupper;
    double ylower;
    double yupper;
}AIX_POS;

typedef struct {
    short function[16]={0};
    short dateregion[8]={0};
    char  vision[50]={'\0'};
    char  pword1[50]={'\0'};
    char  pword2[50]={'\0'};
    short operate[16]={0};
    short state[16]={0};
    short nlevel;
}ROLE;
typedef struct {
    ROLE role[4];
}ROLES;

typedef struct {
    unsigned char year;
    unsigned char month;
    unsigned char day;
    unsigned char hour;
    unsigned char minute;
    unsigned char second;
    unsigned short code[6];
}FW_HEADER;

typedef struct {
    short index;
    short shval[MAX_FAULWAVE_NUM];
}FW_1;

union FW_DATA{
    unsigned char ch[102];
    FW_1 fw_ch;
};

typedef struct {
    FW_HEADER head;
    FW_DATA faultpv[MAX_FAULTWAVE_PLOT];
    int count =0;    
    char logbuf[200]={'\0'};
}FW_POINT;

typedef struct {
    unsigned char chType;
    unsigned char chYear;
    unsigned char chMonth;
    unsigned char chDay;
    unsigned char chHour;
    unsigned char chMinute;
    unsigned char chSecond;
    unsigned short ev_id;
    unsigned short ev_index;   

}EV_D1;

typedef struct {
    int  index;
    int  type;
    QString sname;
    QString sDesc;
    QString sType;
    void clear()
    {
      index = 1;
      type =  1;
      sname = "";
      sDesc = "";
      sType = "";
    }
}EVENT_INFO;

typedef struct {
    unsigned short ev_id;
    unsigned short ev_index;
    unsigned char chType;
    QString sname;
    QString sDesc;
    QString sType;
    QString sDate;
    QString sTime;
    void ParaseEvent(EVENT_INFO ev,EV_D1 d1){
        ev_id = d1.ev_id;
        ev_index = d1.ev_index;
        sname = ev.sname;
        sDesc = ev.sDesc;
        chType = d1.chType;
        //sType = ev.sType;
        sDate = QString().sprintf("%04d-%02d-%02d",d1.chYear + 2000,d1.chMonth,d1.chDay);
        sTime = QString().sprintf("%02d:%02d:%02d",d1.chHour ,d1.chMinute,d1.chSecond);;


        switch (d1.chType)
        {
            case 1:
            {
                sType = "F-故障";
                break;
            }
            case 2:
            {
                sType = "E-告警";
                break;
            }
            case 3:
            {
                sType = "S-事件";
                break;
            }
            case 4:
            {

                sType = "N-异常";
                break;
            }
            default:
            {
                sType = QString("%1").arg(d1.chType);
                break;
            }
        }

    }
}EVENT_Record;



typedef struct
{
    QString sUUID;
    QString NetID;
    QString VName;
    QString VType;
    QString Desc;
    QString No;
    QString Net;
    QString Unit;
    QString Bit;
    QString VTState;
    QString LCUP;
    QString LCDW;
    QString LSUP;
    QString LSDW;
    QString WRState;
    QString nReg;
    QString nCMD;
    QString RType;
    QString sArea;
    int     nArea;
    //QString nRegin;
    QString xMin;
    QString xMax;
    QString Desc1;
    QString Desc2;
    QString Desc3;
    QString Desc4;
    QString Desc5;
    QString Desc6;
    QString Desc7;
    QString Desc8;
    QString Desc9;
    QString Desc10;
    QString Desc11;
    QString Desc12;
    QString Desc13;
    QString Desc14;
    QString Desc15;
    QString Desc16;    
    QString xDesc[16];
    float fValue;
    int nValue;
    QString sValue;
    QString sValue0;
    QString sDefaultValue;
    QString sValueWt;
}Conv_PARA;

typedef struct
{
    Conv_PARA* pPara;
    QString   sValue;
    QString   sTag;
    QString   sType;
    int       nType;
}Conv_Para_Sys;

typedef struct {
    QList<Conv_PARA*> listPara;
    QList<Conv_PARA*> listShow[4];
    int id;
    QString name;
    QString abbreviation;
    QTreeWidgetItem* treenode;
    QTreeWidgetItem* parentnode;
}CONVX;

typedef struct {
    double span;
    double div;
    QString xTitle;
}PLOTX;

typedef struct {
    double x1;
    double x2;
    double y1;
    double y2;
}AIX_RANGE;

typedef struct {
    QList<CONVX*> ConvX;
    QList<CONVX*> ConvXShow;
    int id;
    QString name;
    QString abbreviation;
}SYS_CONVX;

typedef struct {
    Conv_PARA* para;
    QString sValue;
    int nMBAP;
    int nCNT;
    int nSta;
}CONVX_W;

typedef struct {
    QTreeWidgetItem *in1;
    QTreeWidgetItem *in1Parent;
    int in2;
    QTreeWidget *tree_widget;
    QString snnet;
}TREE_SELECT;

typedef struct
{
    double offset;
    double lv;
    QColor color;
    QCPGraph *pgraph = nullptr;
    Conv_PARA* pPara = nullptr;
    bool bDisplay = false;
    QDateTime tStart;
    QDateTime tLast;
    QVector<double> y;
    QVector<double> x;
    QVector<double> y1;
    QVector<double> x1;
    /*
    QVector<double> xv;    
    QVector<double> yv;
    QVector<double> y20s1;
    QVector<double> y20s2;
    QVector<double> x20s;
    QVector<double> yrd;
    QVector<double> xrd;
    */
    QVector<double> xp;
    QVector<double> yp;

    QVector<double>   hzx;
    QVector<double>   hzy;
    QVector<double>   hxp;
    QVector<double>   hyp;

    long ntick = 0;
}PLOT_PARA;

typedef struct
{
    QList<double> y;
    QList<double> x;
    QList<long>   n;
    long ntick = 0;
}PLOT_PARA2;

typedef struct
{
   PLOT_PARA2 Plot[MAX_WAVE_NUM];
}PLOT_PARA3;



typedef struct
{
    QString User;
    QString MachineCode;
    QString Company;
    QString ComunixState;
    QString RunState;
    int nRunState;
    int nComunixState;
    int nlever;   //0 普通用户  1 高级用户 2 开发人员
    bool blogin;
    int nsupper;
    void init()
    {
        Company = "xxxx科技有限公司";
        User    = "未登录";
        MachineCode = "N/A";
        ComunixState="未连接";
        RunState    ="正常";
        nRunState     = 0;
        nComunixState = 0;
        nlever = 0;
        blogin = false;
        nsupper = 0;
    }
    ROLE role;
}USER_PARA;

#endif // PARA_H
