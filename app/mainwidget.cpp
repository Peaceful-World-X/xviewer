#include "mainwidget.h"
#include "ui_mainwidget.h"
#include "title_widget.h"
#include <QTranslator>
#include "deskdockwidget.h"
#include "socketswidget.h"
#include "floatingwin.h"
#include "wavefaultplot.h"
#include <QDebug>
#include <QTableWidgetItem>
#include <QDebug>
#include <QScreen>
#include <QFile>
#include <QTextStream>
#include <QTextCodec>
#include <QMap>
#include "globalpara.h"
#include "login_dialog.h"
#include "mydefin.h"
#include "dlg_role.h"
#include "dlg_about.h"


QString g_sVision   ="V023.1123.A02";
QString g_sAppname  = "变流器单机开发工具";
QString g_sProtocol = "000.000.000";
QString g_sCompany  = "@ 2018-2024 xxxx科技有限公司";
ROLES g_role;
USER_PARA* g_sysuser;

QList<SYS_CONVX*> g_convx;
QList<Conv_PARA*> g_sysSpy;
QList<Conv_PARA*> g_sysDebug;
QList<Conv_PARA*> g_sysWatch;

QList<CONVX*> g_sysPacketConvx;

QList<Conv_Para_Sys*> g_sysOpate;
QList<Conv_Para_Sys*> g_sysPara;
QList<Conv_Para_Sys*> g_sysAlarm;
QList<Conv_Para_Sys*> g_sysWarn;
QList<Conv_Para_Sys*> g_sysOTM;
QList<QLabel*>  g_sysLable;



Conv_Para_Sys* para_sys_reset = nullptr;
QLabel* m_tblable[18]={nullptr};


Conv_PARA* g_plot_para[12]={nullptr};
SYS_CONVX* g_convx_A = nullptr;
SYS_CONVX* g_convx_B = nullptr;
SYS_CONVX* g_convx_C = nullptr;
QList<Conv_PARA*> g_convx_default;
QList<Conv_PARA*> g_convx_write;
MainWidget* g_sysWind = nullptr;
int m_simdata  = 0;

SocketsWidget* g_socket =nullptr;
WavePlot  *g_wave_widget = nullptr;
SysEvent  *g_event_widget = nullptr;
WaveFaultPlot  *g_wavefault_widget = nullptr;
PLOT_PARA m_plotpara[MAX_WAVE_NUM];
PLOT_PARA m_cplotpara[MAX_WAVE_NUM];
PLOT_PARA* m_pWave[MAX_WAVE_NUM];  //存波形配置参数
PLOT_PARA* m_pFaultWave[MAX_WAVE_NUM];  //存波形配置参数
QList<W_POINT*> wpt[12];
FW_POINT faultpoint;
QMap<QString, Conv_PARA*> g_map; //定义一个QMap对象

void MakeDefaultDir();
void MakeDataDir();
QString GetAppPath();
QString GetDbPath();
QString GetConfigPath();
QString GetNetCfgPath();
QString GetSvrPath();
QString GetTemplatePath();
QString GetBasePath();
QString GetFaultWavePath();
QString GetRtWavePath();
QString GetEventLogPath();
QString GetFaultWavePicPath();
QString GetRtWavePicPath();
QString GetRecordPath();
QString GetExportPath();


void LoadConvx();
void LoadConvx2(SYS_CONVX* convx);
void LoadConvx3(CONVX *convx,Mysql_Util* mu);
bool LoadConvx3FromCSV(CONVX *convx, const QString& csvFilePath, const QString& convType);
QMap<QString, QList<QStringList>> LoadParaListCSV(const QString& csvFilePath, const QString& convType);
void RoleConvxPermit(CONVX *convx);
void CreateParaMap();
Conv_PARA* GetMap_ConvPara(QString key);
bool ParseValue1(Conv_PARA *vpara,double& fv,int& nv,shht sht);
void LoadSysPara();
void SortConvx(QList<Conv_PARA *> *pconvx);
bool InsertConvx(QList<Conv_PARA *> *pconvx, Conv_PARA* para);
void PacketConvx(QList<Conv_PARA*>* pconvx,QList<CONVX*> *_convxlist);
//CSV文件读写
bool readCsv(QString filePath, QList<QStringList>& data);
bool writeCsv(QString filePath, QList<QStringList>& data);
//记录默认参数保存功能
void SaveDefaultConvx(Conv_PARA* para);
void ClearDefaultConvx(Conv_PARA* para);
bool SaveCsvDefaultConvx(QString sfile);
bool LoadCsvDefaultConvx(QString sfile);
//记录写入数值记录功能
bool LoadCsvWriteConvx(QString sfile);
bool SaveCsvWriteConvx(QString sfile);
void SaveWriteConvxfile(Conv_PARA* para);
//按钮栏颜色处理
void InitToolButtonStyleSheet(QToolButton *button, QColor *color);
void InitButtonStyleSheet(QPushButton* button,QColor *color);
void InitEditStyleSheet(QLineEdit* peidt);
void loadRole();
void svaeRole();
int RoleWritePermit();
int RoleConfigPermit();
int RoleSupperPermit();
int RoleIoTagPermit();
int RoleCommunitPermit();
int RoleLogPermit();


extern QString g_sDIR_1;
extern QString g_sDIR_2;
extern QString g_sDIR_Data;
extern void MakeDefaultDir();




void SupperRole()
{
    for(int i=0;i<16;i++)
        g_role.role[3].function[i] = 1;
    for(int i=0;i<8;i++)
        g_role.role[3].dateregion[i] = 1;
    for(int i=0;i<16;i++)
        g_role.role[3].operate[i] = 1;
    for(int i=0;i<16;i++)
        g_role.role[3].state[i] = 1;
     g_role.role[3].nlevel = 3;

}

void loadRole()
{
    QFile file("permit.cfg");
    if(!file.open(QIODevice::ReadOnly))
    {
      qDebug()<<"Failed to Open file.";
      return;
    }


    QByteArray arrTest = file.readAll();
    ROLES * role;
    role = (ROLES*)arrTest.data();
    g_role = *role;
    file.close();

    SupperRole();
}

void svaeRole()
{

    QFile file("permit.cfg");
    if(!file.open(QIODevice::WriteOnly))
    {
        qDebug()<<"Failed to Open file.";
        return;
    }
    QByteArray arrTest;
    arrTest.append((char*)&g_role, sizeof(g_role));
    file.write(arrTest,arrTest.size());
    file.close();


}


//创建默认目录
void MakeDefaultDir()
{
    QString path;
    path= GetAppPath();
    QDir dir;
    dir.mkdir(path+"/qss");
    dir.mkdir(path+"/Data");
    path=GetAppPath()+"/Data/ACDC";
    dir.mkdir(path);
    path= GetAppPath()+"/Data/DCDC";
    dir.mkdir(path);
    path= GetAppPath()+="/Data/AUXX";
    dir.mkdir(path);
    path= GetAppPath()+"/Data/DCAC";
    dir.mkdir(path);

}

void MakeDataDir()
{
    QString path;
    path= GetAppPath() + "/"+g_sDIR_Data +"/"+ g_sDIR_2;
    QDir dir;
    dir.mkdir(path);
    dir.mkdir(path+"/FaultWave");
    dir.mkdir(path+"/RtWave");
    dir.mkdir(path+"/EventLog");
    dir.mkdir(path+"/RtWavePic");
    dir.mkdir(path+"/FaultWavePic");
    dir.mkdir(path+"/Record");
    dir.mkdir(path+"/Export");

}


QString GetAppPath()
{
    QString path;
    path=qApp->applicationDirPath();
    return path;
}

QString GetBasePath()
{
    QString path;
    path=GetAppPath()+"/Base";
    return path;
}

QString GetFaultWavePicPath()
{
    QString dirPath;
    dirPath = GetAppPath() + g_sDIR_Data + "/" + g_sDIR_2 +  "/FaultWavePic";
    return dirPath;
}
QString GetExportPath()
{
    QString dirPath;
    dirPath = GetAppPath() + g_sDIR_Data + "/" + g_sDIR_2 +  "/Export";
    return dirPath;
}

QString GetRtWavePicPath()
{
    QString dirPath;
    dirPath = GetAppPath() + g_sDIR_Data + "/" + g_sDIR_2 +  "/RtWavePic";
    return dirPath;
}

QString GetFaultWavePath()
{
    QString dirPath;
    dirPath = GetAppPath() + g_sDIR_Data + "/" + g_sDIR_2 + "/FaultWave";
    return dirPath;
}

QString GetRtWavePath()
{
    QString dirPath;
    dirPath = GetAppPath() + g_sDIR_Data + "/" + g_sDIR_2 + "/RtWave";
    return dirPath;
}

QString GetRecordPath()
{
    QString dirPath;
    dirPath = GetAppPath() + g_sDIR_Data + "/" + g_sDIR_2 + "/Record";
    return dirPath;
}

QString GetTemplatePath()
{
    QString path;
    path=GetAppPath()+"/tempalte";
    return path;
}

QString GetDbPath()
{
    QString path;
    path= GetAppPath();
    path+="/"+g_sDIR_1+"/"+g_sDIR_2;
    return path;
}
QString GetSvrPath()
{
    QString path;
    path= GetAppPath()+"/Svr";;
    return path;
}
QString GetNetCfgPath()
{
    QString path;
    path= GetAppPath()+"/NetLink";
    return path;
}
QString GetConfigPath()
{

    QString dirPath;
    dirPath = GetAppPath() + g_sDIR_1 + +"/" +g_sDIR_2+ "/Config/";
    return dirPath;
}

QString GetEventLogPath()
{
    QString dirPath;
    dirPath = GetAppPath() + g_sDIR_Data + "/" + g_sDIR_2 +  "/EventLog";
    return dirPath;
}

void InitButtonStyleSheet(QPushButton* button,QColor *color)
{
    if(color)
    {
        QString str2 = QString("QPushButton{background:rgb(%1,%2,%3);border:1px groove gray;border-radius:4px;padding:1px 4px;border-style: outset;} \
                               QPushButton:hover{background-color:rgb(229, 241, 251); color: black;}\
                               QPushButton:pressed{background-color:rgb(204, 228, 247);border-style: inset;}").arg(color->red()).arg(color->green()).arg(color->blue());
        button->setStyleSheet(str2);;;
    }
    else
    {
        QString str2 = QString("QPushButton{background:transparent;border:1px groove gray;border-radius:4px;padding:1px 4px;border-style: outset;} \
                               QPushButton:hover{background-color:rgb(229, 241, 251); color: black;}\
                               QPushButton:pressed{background-color:rgb(204, 228, 247);border-style: inset;}");
        button->setStyleSheet(str2);;;
    }
}

void InitToolButtonStyleSheet(QToolButton* button,QColor *color)
{

    if(color)
    {
        QString str2 = QString("QToolButton{background:rgb(%1,%2,%3);border:1px groove gray;border-radius:4px;padding:1px 4px;border-style: outset;} \
                               QToolButton:hover{background-color:rgb(229, 241, 251); color: black;}\
                               QToolButton:pressed{background-color:rgb(204, 228, 247);border-style: inset;}").arg(color->red()).arg(color->green()).arg(color->blue());
        button->setStyleSheet(str2);;;
    }
    else
    {
        QString str2 = QString("QToolButton{background:transparent;border:1px groove gray;border-radius:4px;padding:1px 4px;border-style: outset;} \
                               QToolButton:hover{background-color:rgb(229, 241, 251); color: black;}\
                               QToolButton:pressed{background-color:rgb(204, 228, 247);border-style: inset;}");
        button->setStyleSheet(str2);;;
    }
}

void InitEditStyleSheet(QLineEdit* peidt)
{
    QString str2 = QString("QLineEdit{background-color: rgba(225, 225, 225,0);border:1px groove gray;border-radius:4px;padding:1px 4px;border-style: outset;}"
                                                                 "QPushButton:hover{background-color:rgb(229, 241, 251); color: black;}"
                                                                 "QPushButton:pressed{background-color:rgb(204, 228, 247);border-style: inset;font:11pt '微软雅黑';}");;;
    peidt->setStyleSheet(str2);

}

void LoadSysPara()
{

    QString sfile = GetConfigPath()+"/SysInfoPara.ini";
    QSettings settings(sfile,QSettings::IniFormat);

    QString key;
    QString Val;
    QString sType;
    Conv_PARA* para;

    g_sysWarn.clear();
    g_sysPara.clear();
    g_sysAlarm.clear();
    g_sysOpate.clear();

    QStringList list;
    int rows = settings.value(QString("Warn/MAX/ROW"),"0").toInt();
    for(int i=0;i<rows;i++)
    {
        Val="";
        key = settings.value(QString("Warn/ch/NetID_%1").arg(i),"").toString();
        para = GetMap_ConvPara(key);
        Conv_Para_Sys* opera  = new Conv_Para_Sys();
        opera->pPara = para;
        opera->sTag = key;
        opera->sValue = Val;
        g_sysWarn.push_back(opera);

    }

    rows = settings.value(QString("Alarm/MAX/ROW"),"0").toInt();
    for(int i=0;i<rows;i++)
    {
        Val="";
        para = nullptr;
        key = settings.value(QString("Alarm/ch/NetID_%1").arg(i),"").toString();
        para = GetMap_ConvPara(key);
        Conv_Para_Sys* opera  = new Conv_Para_Sys();
        opera->pPara = para;
        opera->sTag = key;
        opera->sValue = Val;
        g_sysAlarm.push_back(opera);
    }

    rows = settings.value(QString("Opra/MAX/ROW"),"0").toInt();
    for(int i=0;i<rows;i++)
    {
        Val ="";
        key = settings.value(QString("Opra/ch/NetID_%1").arg(i),"").toString();
        Val = settings.value(QString("Opra/ch/Value_%1").arg(i),"").toString();
        sType = settings.value(QString("Opra/ch/sType_%1").arg(i),"").toString();
        para = GetMap_ConvPara(key);
        Conv_Para_Sys* opera  = new Conv_Para_Sys();
        opera->pPara = para;
        opera->sTag = key;
        opera->sValue = Val;
        opera->sType  = sType;
        if(sType == "位运算")
            opera->nType = 0;
        else
            opera->nType = 1;
        g_sysOpate.push_back(opera);
    }
    rows = settings.value(QString("Para/MAX/ROW"),"0").toInt();
    for(int i=0;i<rows;i++)
    {
        list.clear();
        Val ="";
        key = settings.value(QString("Para/ch/NetID_%1").arg(i),"").toString();
        para = GetMap_ConvPara(key);
        Conv_Para_Sys* opera  = new Conv_Para_Sys();
        opera->pPara = para;
        opera->sTag = key;
        opera->sValue = Val;
        g_sysPara.push_back(opera);
    }

    qDebug()<<"Load sys debug config-> sysWarn; "<<g_sysWarn.count()<<"; sysAlarm: "<<g_sysAlarm.count()<<"; sysOpera: "<<g_sysOpate.count()<<"; sysPara: "<<g_sysPara.count();

    //浮动窗口
    rows = settings.value(QString("FloatPara/MAX/ROW"),"0").toInt();
    for(int i=0;i<rows;i++)
    {
        list.clear();
        Val ="";
        key = settings.value(QString("FloatPara/ch/NetID_%1").arg(i),"").toString();
        para = GetMap_ConvPara(key);
        Conv_Para_Sys* opera  = new Conv_Para_Sys();
        opera->pPara = para;
        opera->sTag = key;
        opera->sValue = Val;
        g_sysPara.push_back(opera);
    }

    g_sysSpy.clear();
    Conv_Para_Sys* syspara1;
    for(int i=0;i<g_sysWarn.count();i++)
    {
        syspara1= g_sysWarn.at(i);
        InsertConvx(&g_sysSpy,syspara1->pPara);
    }
    for(int i=0;i<g_sysAlarm.count();i++)
    {
        syspara1= g_sysAlarm.at(i);
        InsertConvx(&g_sysSpy,syspara1->pPara);

    }
    for(int i=0;i<g_sysPara.count();i++)
    {
        syspara1= g_sysPara.at(i);
        InsertConvx(&g_sysSpy,syspara1->pPara);
    }
    for(int i=0;i<g_sysOpate.count();i++)
    {
        syspara1= g_sysOpate.at(i);
        InsertConvx(&g_sysSpy,syspara1->pPara);
    }

    //打包程序
    SortConvx(&g_sysSpy);
    //QList<Conv_PARA*> g_sysSpy
    PacketConvx(&g_sysSpy,&g_sysPacketConvx);

}
bool InsertConvx(QList<Conv_PARA*>* pconvx,Conv_PARA* para)
{
    if(!para)
        return false;

    bool b = false;
    for(int i=0;i<pconvx->count();i++)
    {
        if(pconvx->at(i) == para)
        {
            b = true;
            break;
        }
    }
    if(!b)
        pconvx->push_back(para);

    return b;

}

void SortConvx(QList<Conv_PARA*>* pconvx)
{
    Conv_PARA* a;
    Conv_PARA* b;
    Conv_PARA* c;
    bool b1;
    int n1,n2;
    for(int i=0;i<pconvx->count();i++)
    {
        for(int j=i+1;j<pconvx->count();j++)
        {


            a = pconvx->at(i);
            b = pconvx->at(j);
            n1 = a->nReg.toInt(&b1,16);
            n2 = b->nReg.toInt(&b1,16);
           if(n1 >  n2)
            {
                c= a;
                pconvx->replace(i,b);
                pconvx->replace(j,c);
            }
        }
    }
}
void PacketConvx(QList<Conv_PARA*>* pconvx,QList<CONVX*> *_convxlist)
{
    g_sysPacketConvx.clear();
    CONVX* v1=nullptr; // =  new CONVX();
    Conv_PARA* para;
    int n1 = 0;
    int n2 = 0;
    bool b = false;
    for(int i=0;i<pconvx->count();i++)
    {
        para = pconvx->at(i);
        if(v1==nullptr)
        {
            v1 =  new CONVX();
        }
        if(v1->listPara.count() ==0)
        {
            v1->listPara.push_back(para);
            _convxlist->push_back(v1);
            continue;
        }
        else
        {
            n1 = v1->listPara.at(0)->nReg.toInt(&b,16);
            n2 = para->nReg.toInt(&b,16);
            if(n2-n1 > 60)
            {
                v1 =  new CONVX();
                v1->listPara.push_back(para);
                _convxlist->push_back(v1);

            }
            else
            {
                v1->listPara.push_back(para);
            }
        }
    }

    //
    for(int i=0;i<_convxlist->count();i++)
    {
          qDebug()<<"PacketConvx:packet("<<i<<")->count="<<_convxlist->at(i)->listPara.count();
    }
}

void LoadConvx()
{
    g_convx_A = new SYS_CONVX();
    g_convx_A->id = 1;
    g_convx_A->name = "CONV.A";
    g_convx_A->abbreviation = "A";

    g_convx_B = new SYS_CONVX();
    g_convx_B->id = 2;
    g_convx_B->name = "CONV.B";
    g_convx_B->abbreviation = "B";

    g_convx_C = new SYS_CONVX();
    g_convx_C->id = 2;
    g_convx_C->name = "CONV.C";
    g_convx_C->abbreviation = "C";

    g_convx.push_back(g_convx_A);
    g_convx.push_back(g_convx_B);
    g_convx.push_back(g_convx_C);

    LoadConvx2(g_convx_A);
    LoadConvx2(g_convx_B);
    LoadConvx2(g_convx_C);
}


//保存写入参数到文件文件功能
void SaveWriteConvxfile(Conv_PARA* para)
{
    Conv_PARA* p1;
    bool bfind = false;
    for(int i=0;i<g_convx_write.count();i++)
    {
        p1 = g_convx_write.at(i);
        if(p1 == para)
            bfind = true;
    }
    if(!bfind)
        g_convx_write.push_back(para);

    QString sfile;
    sfile = GetAppPath() + g_sDIR_Data + "/" + g_sDIR_2 + "/OTMWrite.csv";

    SaveCsvWriteConvx(sfile);
}
//保存写入参数文件功能
bool SaveCsvWriteConvx(QString sfile)
{
    //g_convx_default
    //保存当前参数和默认参数
    Conv_PARA* p1;
    QList<QStringList> data;
    QStringList str;
    for(int i=0;i<g_convx_write.count();i++)
    {
        p1 = g_convx_write.at(i);
        str.clear();
        str.append(p1->sUUID);
        str.append(p1->Net);
        str.append(p1->NetID);
        str.append(p1->No);
        str.append(p1->sValueWt);
        str.append("");
        str.append(p1->sValueWt);
        data.push_back(str);
    }
    return writeCsv(sfile,data);

}
//加载写入参数文件功能
bool LoadCsvWriteConvx(QString sfile)
{
   QList<QStringList> data;
   bool ret = readCsv(sfile, data);
   Conv_PARA *vpara;

   for(int i=0;i<g_convx_write.count();i++)
   {
       vpara = g_convx_write.at(i);
       vpara->sValueWt = "--";
   }
   g_convx_write.clear();

   QString sPara;
   QStringList str;
   QString key;
   QString v0,v1;
   if(ret)
   {
       for(int i=0;i<data.count();i++)
       {
           str = data.at(i);
           key = str.at(0);
           if(str.count() >= 6)
           {
               v0 = str.at(4);
               v1 = str.at(4);
               vpara = GetMap_ConvPara(key);
               if(vpara)
               {
                 //vpara->sValue = v0;
                 //vpara->sValue = "--";
                 vpara->sValueWt = v1;
                 g_convx_write.push_back(vpara);
               }
           }
       }
   }
}


void SaveDefaultConvx(Conv_PARA* para)
{
    Conv_PARA* p1;
    bool bfind = false;
    for(int i=0;i<g_convx_default.count();i++)
    {
        p1 = g_convx_default.at(i);
        if(p1 == para)
            bfind = true;
    }
    if(!bfind)
        g_convx_default.push_back(para);

    QString sfile;
    sfile = GetAppPath() + g_sDIR_Data + "/" + g_sDIR_2 + "/OTMPara.csv";

    SaveCsvDefaultConvx(sfile);

}
void ClearDefaultConvx(Conv_PARA* para)
{
    Conv_PARA* p1;
    for(int i=0;i<g_convx_default.count();i++)
    {
        p1 = g_convx_default.at(i);
        if(p1 == para)
        {
            g_convx_default.removeAt(i);
            break;
        }
    }

    QString sfile;
    sfile = GetAppPath() + g_sDIR_Data + "/" + g_sDIR_2 + "/OTMPara.csv";
    SaveCsvDefaultConvx(sfile);
}

bool SaveCsvDefaultConvx(QString sfile)
{
    //g_convx_default
    //保存当前参数和默认参数
    Conv_PARA* p1;
    QList<QStringList> data;
    QStringList str;
    for(int i=0;i<g_convx_default.count();i++)
    {
        p1 = g_convx_default.at(i);
        str.clear();
        str.append(p1->sUUID);
        str.append(p1->Net);
        str.append(p1->NetID);
        str.append(p1->No);
        str.append(p1->sValue);
        str.append("");
        str.append(p1->sDefaultValue);
        data.push_back(str);
    }
    return writeCsv(sfile,data);

}

bool LoadCsvDefaultConvx(QString sfile)
{
   QList<QStringList> data;
   bool ret = readCsv(sfile, data);
   Conv_PARA *vpara;

   for(int i=0;i<g_convx_default.count();i++)
   {
       vpara = g_convx_default.at(i);
       vpara->sDefaultValue = "--";
   }
   g_convx_default.clear();

   QString sPara;
   QStringList str;
   QString key;
   QString v0,v1;
   if(ret)
   {
       for(int i=0;i<data.count();i++)
       {
           str = data.at(i);
           key = str.at(0);
           if(str.count() >= 6)
           {
               v0 = str.at(4);
               v1 = str.at(4);
               vpara = GetMap_ConvPara(key);
               if(vpara)
               {
                 //vpara->sValue = v0;
                 vpara->sValue = "--";
                 vpara->sDefaultValue = v1;
                 g_convx_default.push_back(vpara);
               }
           }
       }
   }
}

// 读取CSV文件
bool readCsv(QString filePath, QList<QStringList>& data)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return false;

    QTextStream stream(&file);
    while (!stream.atEnd())
    {
        QString line = stream.readLine();
        QStringList row = line.split(',', QString::SkipEmptyParts);
        data.append(row);
    }

    file.close();
    return true;
}

// 写入CSV文件
bool writeCsv(QString filePath, QList<QStringList>& data)
{
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return false;

    QTextStream stream(&file);
    for (int i = 0; i < data.size(); i++)
    {
        QStringList row = data.at(i);
        for (int j = 0; j < row.size(); j++)
        {
            stream << row.at(j);
            if (j < row.size() - 1)
                stream << ",";
        }
        stream << "\n";
    }

    file.close();
    return true;
}




void CreateParaMap()
{
    SYS_CONVX* g_cox;
    Conv_PARA* para = nullptr;
    CONVX* convx = nullptr;

    QString str = "";

    for(int i=0;i<g_convx.count();i++)
    {
        g_cox = g_convx.at(i);
        for(int j=0;j<g_cox->ConvX.count();j++)
        {
            convx = g_cox->ConvX.at(j);
            for(int k=0; k< convx->listPara.count();k++)
            {

                para = convx->listPara.at(k);
                str = para->Net + QString().sprintf("-%02d:%02d",para->NetID.toInt(),para->No.toInt()); // para->NetID +":"+ para->No;
                g_map.insert(str,para);
            }
        }
    }

}

Conv_PARA* GetMap_ConvPara(QString key)
{
    if(g_map.contains(key))
    {
       QMap<QString, Conv_PARA*>::iterator it = g_map.find(key);
       return it.value();
    }
    else {
        return nullptr;
    }

}

bool ParseValue1(Conv_PARA *vpara,double& fv,int& nv,shht sht)
{
    if(!vpara)
    {
        fv = sht.short_v;
        nv = sht.short_v;
        return false;
    }
    shht vt;
    vt = sht;

    int nbit = vpara->Bit.toInt();
    nbit *= (-1);
    switch (vpara->VType.toInt())
    {
    case 0:  //开关量
        nv = vt.unshort_v;
        fv = nv;
        break;
    case 1: //整形
        nv = vt.short_v;
        fv = nv;
        break;
    case 2: //浮点型
        nv = vt.short_v;
        fv = vt.short_v;
        fv *= qPow(10,nbit);
        break;
    default:
        fv = 0.00f;
        nv = 0.;
        break;
    }

    return true;

}


void LoadConvx2(SYS_CONVX *convx)
{
    convx->ConvX.clear();

    // 尝试从CSV文件加载
    QString csvFilePath = GetAppPath() + "/参数列表.CSV";
    QFile csvFile(csvFilePath);
    bool csvLoadSuccess = false;

    if (csvFile.exists())
    {
        // 从CSV加载参数组列表（只加载当前CONV类型的参数）
        QString convType = "CONV." + convx->abbreviation;  // 例如：CONV.A, CONV.B, CONV.C
        QMap<QString, QList<QStringList>> paraGroupMap = LoadParaListCSV(csvFilePath, convType);

        if (!paraGroupMap.isEmpty())
        {
            // 为每个参数组创建CONVX对象
            int groupId = 1;
            QMap<QString, QList<QStringList>>::iterator it;
            for (it = paraGroupMap.begin(); it != paraGroupMap.end(); ++it)
            {
                CONVX* pconx = new CONVX();
                pconx->id = groupId++;
                pconx->name = it.key();
                pconx->abbreviation = convx->abbreviation;
                pconx->treenode = nullptr;
                pconx->parentnode = nullptr;
                convx->ConvX.push_back(pconx);

                // 从CSV加载参数（传递CONV类型过滤）
                if (LoadConvx3FromCSV(pconx, csvFilePath, convType))
                {
                    csvLoadSuccess = true;
                }

                RoleConvxPermit(pconx);
            }
        }
    }

    // 如果CSV加载失败，使用数据库方式
    if (!csvLoadSuccess || convx->ConvX.isEmpty())
    {
        qDebug() << "CSV加载失败，使用数据库加载方式...";
        convx->ConvX.clear();

        Mysql_Util* mu = new Mysql_Util();
        QString sql = "select NetNo,NetName,Net from NetG where Net = '"+convx->abbreviation+"'  order by NetNo ";
        QList<QStringList> list = mu->query_sql(sql);
        for (int i = 0; i < list.size(); ++i)
        {
            CONVX* pconx = new CONVX();
            QStringList node = list.at(i);
            QString id =  node.at(0);
            QString name =  node.at(1);
            pconx->id = id.toInt();
            pconx->name = name;
            pconx->abbreviation = convx->abbreviation;
            pconx->treenode = nullptr;
            pconx->parentnode = nullptr;
            convx->ConvX.push_back(pconx);
            LoadConvx3(pconx,mu);
            RoleConvxPermit(pconx);
        }
        delete mu;
        mu = nullptr;
    }
}

// 从CSV文件加载参数组映射
QMap<QString, QList<QStringList>> LoadParaListCSV(const QString& csvFilePath, const QString& convType)
{
    QMap<QString, QList<QStringList>> paraGroupMap;
    QFile file(csvFilePath);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qDebug() << "无法打开CSV文件:" << csvFilePath;
        return paraGroupMap;
    }

    QTextStream in(&file);
    in.setCodec("UTF-8"); // 支持中文

    // 跳过标题行
    if (!in.atEnd())
    {
        QString header = in.readLine();
        qDebug() << "CSV标题行:" << header;
    }

    qDebug() << "正在加载CONV类型:" << convType;

    // 读取数据行
    while (!in.atEnd())
    {
        QString line = in.readLine().trimmed();
        if (line.isEmpty())
            continue;

        QStringList fields = line.split(',');
        // 支持8列格式：序号,参数组类型,参数组名,参数名称,小数位,数据类型,单位,描述
        if (fields.size() >= 8)
        {
            QString fileConvType = fields[1].trimmed();  // 第2列：参数组类型 (CONV.A/B/C)
            QString groupName = fields[2].trimmed();      // 第3列：参数组名

            // 只加载匹配当前CONV类型的参数
            if (fileConvType == convType)
            {
                paraGroupMap[groupName].append(fields);
            }
        }
        // 兼容旧的7列格式：序号,参数组名,参数名称,小数位,数据类型,单位,描述
        else if (fields.size() >= 7)
        {
            QString groupName = fields[1].trimmed(); // 第2列：参数组名
            paraGroupMap[groupName].append(fields);
        }
    }

    file.close();
    qDebug() << "从CSV加载了" << paraGroupMap.size() << "个参数组";
    return paraGroupMap;
}

// 从CSV文件加载参数到CONVX对象
bool LoadConvx3FromCSV(CONVX *convx, const QString& csvFilePath, const QString& convType)
{
    if (!convx)
        return false;

    convx->listPara.clear();
    QFile file(csvFilePath);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qDebug() << "无法打开CSV文件:" << csvFilePath;
        return false;
    }

    QTextStream in(&file);
    in.setCodec("UTF-8");

    // 跳过标题行
    if (!in.atEnd())
        in.readLine();

    int paraIndex = 0;

    qDebug() << "正在为 [" << convx->name << "] 加载参数，CONV类型:" << convType;

    // 读取数据行
    while (!in.atEnd())
    {
        QString line = in.readLine().trimmed();
        if (line.isEmpty())
            continue;

        QStringList fields = line.split(',');

        // 判断是8列还是7列格式
        bool is8Column = (fields.size() >= 8);
        int minColumns = is8Column ? 8 : 7;

        if (fields.size() < minColumns)
            continue;

        // 根据列数获取对应字段
        QString groupType = is8Column ? fields[1].trimmed() : "";  // 参数组类型 (CONV.A/B/C)
        QString groupName = is8Column ? fields[2].trimmed() : fields[1].trimmed(); // 参数组名

        // 8列格式需要检查CONV类型是否匹配
        if (is8Column && groupType != convType)
            continue;

        // 只加载属于当前convx的参数
        if (groupName != convx->name)
            continue;

        Conv_PARA* para = new Conv_PARA();

        // 解析CSV字段
        // 8列格式：序号,参数组类型,参数组名,参数名称,小数位,数据类型,单位,描述
        // 7列格式：序号,参数组名,参数名称,小数位,数据类型,单位,描述
        int nameIdx = is8Column ? 3 : 2;
        int bitIdx = is8Column ? 4 : 3;
        int typeIdx = is8Column ? 5 : 4;
        int unitIdx = is8Column ? 6 : 5;
        int descIdx = is8Column ? 7 : 6;

        para->No = QString::number(paraIndex++);
        para->VName = fields[nameIdx].trimmed();      // 参数名称
        para->Bit = fields[bitIdx].trimmed();          // 小数位

        // 数据类型映射:
        // VType: 0=开关量, 1=整型, 2=浮点型 (用于界面上方的单选按钮)
        // RType: 0=浮点型, 1=开关量, 2=整型-16位无符号, 3=整型-16位有符号 (用于下方的通讯参数ComboBox)
        QString dataType = fields[typeIdx].trimmed();

        if (dataType == "浮点型")
        {
            para->VType = "2";  // 浮点型
            para->RType = "0";  // ComboBox索引0: 浮点型
        }
        else if (dataType == "开关量")
        {
            para->VType = "0";  // 开关量
            para->RType = "1";  // ComboBox索引1: 开关量
        }
        else if (dataType == "整型-16位无符号")
        {
            para->VType = "1";  // 整型
            para->RType = "2";  // ComboBox索引2: 整型-16位无符号
        }
        else if (dataType == "整型-16位有符号")
        {
            para->VType = "1";  // 整型
            para->RType = "3";  // ComboBox索引3: 整型-16位有符号
        }
        else if (dataType == "整型")  // 兼容旧格式
        {
            para->VType = "1";  // 整型
            para->RType = "2";  // 默认使用16位无符号
        }
        else
        {
            para->VType = "1";  // 默认整型
            para->RType = "2";  // 默认16位无符号
        }

        para->Unit = fields[unitIdx].trimmed();       // 单位
        para->Desc = fields[descIdx].trimmed();       // 描述

        // 设置默认值
        para->NetID = QString::number(convx->id);
        para->Net = convx->abbreviation;
        para->VTState = "0";
        para->LCUP = "100";
        para->LCDW = "0";
        para->LSUP = "65535";
        para->LSDW = "0";
        para->WRState = "0";  // 默认只读
        para->nReg = "0";
        para->nCMD = "3";
        para->RType = "0";
        para->sArea = "0";     // 默认区域A
        para->nArea = 0;
        para->xMin = "0";
        para->xMax = "65535";

        // 清空所有Desc字段
        para->Desc1 = "";
        para->Desc2 = "";
        para->Desc3 = "";
        para->Desc4 = "";
        para->Desc5 = "";
        para->Desc6 = "";
        para->Desc7 = "";
        para->Desc8 = "";
        para->Desc9 = "";
        para->Desc10 = "";
        para->Desc11 = "";
        para->Desc12 = "";
        para->Desc13 = "";
        para->Desc14 = "";
        para->Desc15 = "";
        para->Desc16 = "";

        for (int i = 0; i < 16; i++)
            para->xDesc[i] = "";

        para->sUUID = para->Net + QString().sprintf("-%02d:%02d", para->NetID.toInt(), para->No.toInt());
        para->sDefaultValue = "--";
        para->sValue = "--";
        para->sValueWt = "--";

        convx->listPara.push_back(para);
    }

    file.close();
    qDebug() << "从CSV为组[" << convx->name << "]加载了" << convx->listPara.count() << "个参数";
    return convx->listPara.count() > 0;
}

void RoleConvxPermit(CONVX *convx)
{
    Conv_PARA* para;
    short permit;
    int nrole=0;
    if(!convx)
        return;
    //清空显示区域
    convx->listShow[nrole++].clear();
    convx->listShow[nrole++].clear();
    convx->listShow[nrole++].clear();
    convx->listShow[nrole++].clear();

    for(int i=0;i<convx->listPara.count();i++)
    {
        para = convx->listPara.at(i);
        //普通权限
        nrole = 0;
        permit = g_role.role[nrole].dateregion[para->nArea];
        if(permit)
            convx->listShow[nrole].push_back(para);
        //高级人员
        nrole = 1;
        permit = g_role.role[nrole].dateregion[para->nArea];
        if(permit)
            convx->listShow[nrole].push_back(para);
        //开发人员
        nrole = 2;
        permit = g_role.role[nrole].dateregion[para->nArea];
        if(permit)
            convx->listShow[nrole].push_back(para);
        //超级权限
        nrole = 3;
        convx->listShow[nrole].push_back(para);
    }

}



void LoadConvx3(CONVX *convx,Mysql_Util* mu)
{
    convx->listPara.clear();
    QString sql = "select NetID,VName,VType,Desc,No,Net,Unit,Bit,VTState,LCUP,LCDW,LSUP,LSDW,WRState,nReg,nCMD,RType,NRight,xMin,xMax,Desc1,Desc2,Desc3,Desc4,Desc5,Desc6,Desc7,Desc8,Desc9,Desc10,Desc11,Desc12,Desc13,Desc14,Desc15,Desc16 from NetData ";
    QString sql1 =  QString(" where NetID = %1 and Net = '%2' order by No ").arg(convx->id).arg(convx->abbreviation);

    //QString sql1 =  QString(" where NetID = %1 and Net = '%2' order by No").arg(nid).arg(snet);
    QString sqlStr = sql + sql1;

    QList<QStringList> list = mu->query_sql(sqlStr);
    int col=0;
    for (int i = 0; i < list.size(); ++i)
    {
        Conv_PARA* para = new Conv_PARA();
        QStringList node = list.at(i);
        col=0;
        para->NetID=node.at(col);col++;
        para->VName=node.at(col);col++;
        para->VType=node.at(col);col++;
        para->Desc=node.at(col);col++;
        para->No=node.at(col);col++;
        para->Net=node.at(col);col++;
        para->Unit=node.at(col);col++;
        para->Bit=node.at(col);col++;
        para->VTState=node.at(col);col++;
        para->LCUP=node.at(col);col++;
        para->LCDW=node.at(col);col++;
        para->LSUP=node.at(col);col++;
        para->LSDW=node.at(col);col++;
        para->WRState=node.at(col);col++;
        para->nReg=node.at(col);col++;
        para->nCMD=node.at(col);col++;
        para->RType=node.at(col);col++;
        para->sArea=node.at(col);col++;
        para->xMin=node.at(col);col++;
        para->xMax=node.at(col);col++;
        para->Desc1=node.at(col);col++;
        para->Desc2=node.at(col);col++;
        para->Desc3=node.at(col);col++;
        para->Desc4=node.at(col);col++;
        para->Desc5=node.at(col);col++;
        para->Desc6=node.at(col);col++;
        para->Desc7=node.at(col);col++;
        para->Desc8=node.at(col);col++;
        para->Desc9=node.at(col);col++;
        para->Desc10=node.at(col);col++;
        para->Desc11=node.at(col);col++;
        para->Desc12=node.at(col);col++;
        para->Desc13=node.at(col);col++;
        para->Desc14=node.at(col);col++;
        para->Desc15=node.at(col);col++;
        para->Desc16=node.at(col);col++;
        para->xDesc[0] = para->Desc1;
        para->xDesc[1] = para->Desc2;
        para->xDesc[2] = para->Desc3;
        para->xDesc[3] = para->Desc4;
        para->xDesc[4] = para->Desc5;
        para->xDesc[5] = para->Desc6;
        para->xDesc[6] = para->Desc7;
        para->xDesc[7] = para->Desc8;
        para->xDesc[8] = para->Desc9;
        para->xDesc[9] = para->Desc10;
        para->xDesc[10] = para->Desc11;
        para->xDesc[11] = para->Desc12;
        para->xDesc[12] = para->Desc13;
        para->xDesc[13] = para->Desc14;
        para->xDesc[14] = para->Desc15;
        para->xDesc[15] = para->Desc16;
        para->sUUID = para->Net + QString().sprintf("-%02d:%02d",para->NetID.toInt(),para->No.toInt());
        para->nArea  = para->sArea.toInt();
        para->sDefaultValue = "--";
        para->sValue = "--";
        para->sValueWt = "--";
        convx->listPara.push_back(para);
    }
}

ROLE GetRole()
{
    return g_role.role[g_sysuser->nlever];
}
int RoleWritePermit()
{
    if(!g_sysuser->blogin)
        return 0;
   return g_role.role[g_sysuser->nlever].operate[1];
}

int RoleCommunitPermit()
{
    if(!g_sysuser->blogin)
        return 0;
     return g_role.role[g_sysuser->nlever].operate[3];
}

int RoleConfigPermit()
{
    if(!g_sysuser->blogin)
        return 0;
     return g_role.role[g_sysuser->nlever].operate[CFG_PERMI_SYSPARA];
}

int RoleLogPermit()
{
    if(!g_sysuser->blogin)
        return 0;
     return g_role.role[g_sysuser->nlever].operate[CFG_PERMI_CLEARLOG];
}

int RoleIoTagPermit()
{
    if(!g_sysuser->blogin)
        return 0;
     return g_role.role[g_sysuser->nlever].function[CFG_PERMI_GROUPDATA];
}

int RoleSupperPermit()
{
    if(!g_sysuser->blogin)
        return 0;

    if(g_sysuser->nsupper > 0)
        return 1;
    return 0;
}
int RoleUserPermit()
{
    if(!g_sysuser->blogin)
        return 0;

    if(g_sysuser->nsupper > 0)
        return 1;
    if(g_role.role[g_sysuser->nlever].function[7])
    {
        return 1;
    }
    return 0;
}

void MainWidget::UpdateWinRole(int nRole)
{

   ROLE role = g_role.role[nRole];
   int n1 = 0; ///系统信息
   title_widget->HideWin(n1,role.function[n1]);
   n1 = 1;     ///参数监控
   title_widget->HideWin(n1,role.function[n1]);
   n1 = 2;     ///系统调试
   title_widget->HideWin(n1,0);  // 隐藏系统调试
   n1 = 3;     ///事件记录
   title_widget->HideWin(n1,role.function[n1]);
   n1 = 4;     ///示波器
   title_widget->HideWin(n1,role.function[n1]);
   n1 = 5;     ///波形分析
   title_widget->HideWin(n1,role.function[n1]);
   n1 = 6;     ///参数管理
   title_widget->HideWin(n1,role.function[n1]);
   n1 = 7;     ///用户管理
   title_widget->HideWin(n1,role.function[n1]);
   n1 = 8;     ///通讯测试
   title_widget->HideWin(n1,role.function[n1]);
   n1 = 9;     ///浮动窗口
   title_widget->HideWin(n1,role.function[n1]);
}

MainWidget::MainWidget(QWidget *parent) :
    //DropShadowWidget(parent)
    QWidget(parent),
    ui(new Ui::MainWidget)
{
    ui->setupUi(this);
    this->setWindowIcon(QIcon(":/img/Ltd1"));
    this->setWindowTitle(g_sAppname);
    g_sysWind = this;
    g_sysuser = new USER_PARA();
    g_sysuser->init();
    MakeDefaultDir();

    loadRole();
    LoadConvx();
    CreateParaMap();
    LoadSysPara();
    //默认参数
    LoadCsvDefaultConvx(GetAppPath() + g_sDIR_Data + "/" + g_sDIR_2 + "/OTMPara.csv");
    LoadCsvWriteConvx(GetAppPath() + g_sDIR_Data + "/" + g_sDIR_2 + "/OTMWrite.csv");

    InitWidget();
    InitStatusBar();
    WinLayout();
    WinFloatWin();
    WinSkin();
    turnPage(1);

    QScreen *screen = qApp->primaryScreen();
    int nWidth2 = screen->size().width();            //屏幕宽
    int nHeight2 = screen->size().height();
    this->resize(nWidth2,nHeight2);
    connect(this,&MainWidget::sin_Operate,this,&MainWidget::on_Operate);
    emit sin_Operate("系统","","本机","系统启动","",QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),0);


    UpdateWinRole(0);
}

MainWidget::~MainWidget()
{
    emit sin_Operate("系统","","本机","系统退出","",QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),0);
    delete ui;
}

void MainWidget::UpdateWinTitile(QString title,int nPage)
{
    TitlieList[nPage] = title;
    this->setWindowTitle(g_sAppname);
}

void MainWidget::DisplayMainTitile(int nPage)
{
    this->setWindowTitle(g_sAppname);
}

void MainWidget::WinSkin()
{
    skin_name = Util::getSkinName();
    if( QString::compare(skin_name, QString("")) == 0)
    {
       this->changeSkin(DEFAULT_SKIN);
    }

}

void MainWidget::WinFloatWin()
{

    FloatWg = new FloatingWidget(FloatingWidget::RightArea,this);
    FloatWg->setWindowPos1();
    //添加波形曲线
    connect(para_widget,&ParaWidget::setFloatWin,FloatWg,&FloatingWidget::setFloatWin);
    connect(this,&MainWidget::RoleChange,FloatWg,&FloatingWidget::RoleChange);

    FloatWg->show();
    FloatWg->hide();



    qDebug()<<"winpos: "<<FloatWg->pos().x()<<FloatWg->pos().y();
}

void MainWidget::WinLayout()
{
    QHBoxLayout *bottom_layout = new QHBoxLayout();
    bottom_layout->addWidget(m_sBar);
    m_sBar->setStyleSheet("color:green;background-color: rgb(135,206,235);");

    QVBoxLayout *center_layout = new QVBoxLayout();
    center_layout->addWidget(statked_widget);
    center_layout->setSpacing(2);
    center_layout->setContentsMargins(0, 0, 0, 0);

    /*主Layout*/
    QVBoxLayout *main_layout = new QVBoxLayout();
    //大工具栏
    main_layout->addWidget(title_widget);
    //显示区域
    main_layout->addLayout(center_layout);
    main_layout->addLayout(bottom_layout);
    //
    main_layout->setSpacing(0);
    main_layout->setContentsMargins(SHADOW_WIDTH, SHADOW_WIDTH, SHADOW_WIDTH, SHADOW_WIDTH);
    setLayout(main_layout);
}


void MainWidget::InitWidget()
{
    title_widget = new TitleWidget();
    connect(title_widget, SIGNAL(showSkin()), this, SLOT(showSkinWidget()));
    connect(title_widget, SIGNAL(showMainMenu()), this, SLOT(showMainMenu()));
    connect(title_widget, SIGNAL(showMin()), this, SLOT(showMinimized()));
    connect(title_widget, SIGNAL(showMax()), this, SLOT(showMaximized()));
    connect(title_widget, SIGNAL(closeWidget()), this, SLOT(hide()));
    connect(title_widget, SIGNAL(turnPage(int)), this, SLOT(turnPage(int)));
    connect(title_widget, SIGNAL(login()), this, SLOT(login()));
    connect(title_widget, SIGNAL(logout()), this, SLOT(logout()));
    connect(title_widget, SIGNAL(about()), this, SLOT(about()));
    connect(title_widget, SIGNAL(managerUser()), this, SLOT(managerUser()));
    connect(title_widget, SIGNAL(managerRole()), this, SLOT(managerRole()));
    connect(title_widget, SIGNAL(logtable()), this, SLOT(logtable()));
    connect(title_widget, SIGNAL(import()), this, SLOT(import()));
    connect(title_widget, SIGNAL(Export()), this, SLOT(Export()));
    connect(title_widget, SIGNAL(bomwrite()), this, SLOT(bomwrite()));
    connect(title_widget, SIGNAL(bomFlushRom()), this, SLOT(bomFlushRom()));
    connect(title_widget, SIGNAL(vision()), this, SLOT(vision()));
    connect(title_widget, SIGNAL(logtable()), this, SLOT(logtable()));

    content_widget = new ContentWidget();
    kill_mummy_widget = new KillMummyWidget();
    sysinfotWidget = new SysinfotWidget();
    para_widget = new ParaWidget();
    syspara  = new SysPara();
    sysdebug = new SysDebug();
    sysevent = new SysEvent();
    wave_widget = new WavePlot();
    wavefault_widget = new WaveFaultPlot();
    g_event_widget = sysevent;
    g_wave_widget =  wave_widget;
    g_wavefault_widget = wavefault_widget;
    socket_widget = new SocketsWidget();


    //角色变化信号
    connect(this,&MainWidget::RoleChange,para_widget,&ParaWidget::RoleChange);
    connect(this,&MainWidget::RoleChange,syspara,&SysPara::RoleChange);
    connect(this,&MainWidget::RoleChange,sysdebug,&SysDebug::RoleChange);
    connect(this,&MainWidget::RoleChange,sysevent,&SysEvent::RoleChange);

    connect(para_widget,&ParaWidget::SetConvX,socket_widget,&SocketsWidget::SetConvX);
    connect(para_widget,&ParaWidget::SetConvX,socket_widget,&SocketsWidget::SetConvX1);
    //添加波形曲线
    connect(para_widget,&ParaWidget::setWavePlot,wave_widget,&WavePlot::setWavePlot);
    //波形采集命令
    g_socket = socket_widget;
    connect(wave_widget,&WavePlot::SetWaves,socket_widget,&SocketsWidget::slotSetWaves);
    //波形数据采集解析结束
    connect(socket_widget,&SocketsWidget::waveStateSignal,wave_widget,&WavePlot::slotWaveState);
    //故障波形
    //波形采集命令
    connect(g_wavefault_widget,&WaveFaultPlot::SetFaultWaves,socket_widget,&SocketsWidget::SetFaultWaves);
    //故障波形读结束
    connect(socket_widget,&SocketsWidget::signsFaultWavesEnd, wavefault_widget,&WaveFaultPlot::slotFaultWavesEnd);
    //读取事件记录
    connect(sysevent,&SysEvent::signsEnventCmd, socket_widget,&SocketsWidget::SetEnventCmd);
    connect(sysevent, &SysEvent::logtable, this, &MainWidget::logtable);
    connect(syspara,&SysPara::SetParaValue,g_socket,&SocketsWidget::SetParaValue);
    connect(sysdebug,&SysDebug::SetParaValue,g_socket,&SocketsWidget::SetParaValue);
    //弹出通讯测试对话框
    connect(this,&MainWidget::showCommunixWin,g_socket,&SocketsWidget::showCommunixWin);
    connect(sysdebug,&SysDebug::signal_turnPage,this,&MainWidget::turnPage);
    connect(this,&MainWidget::SetParaValue,g_socket,&SocketsWidget::SetParaValue);
    connect(this,&MainWidget::sin_Operate,g_sysWind,&MainWidget::on_Operate);
    //波形数据采集解析结束

    //折叠窗体
    statked_widget = new QStackedWidget();
    QPalette palette;
    palette.setBrush(QPalette::Window, QBrush(Qt::white));
    statked_widget->setPalette(palette);
    statked_widget->setAutoFillBackground(true);
    statked_widget->addWidget(content_widget);
    statked_widget->addWidget(para_widget);
    statked_widget->addWidget(syspara);
    statked_widget->addWidget(sysdebug);
    statked_widget->addWidget(sysevent);

    statked_widget->addWidget(sysinfotWidget);
    statked_widget->addWidget(kill_mummy_widget);
    statked_widget->addWidget(wave_widget);
    statked_widget->addWidget(socket_widget);
    statked_widget->addWidget(wavefault_widget);

    wave_widget->initPlotparaColor();
    wave_widget->LoadPlotChannel();

    //标题信号消息映射
    connect(wavefault_widget,&WaveFaultPlot::UpdateWinTitile,this,&MainWidget::UpdateWinTitile);
}

void MainWidget::paintEvent(QPaintEvent *event)
{
    //DropShadowWidget::paintEvent(event);

    QPainter painter(this);
    painter.setPen(Qt::NoPen);
    painter.setBrush(Qt::white);
    painter.drawPixmap(QRect(SHADOW_WIDTH, SHADOW_WIDTH, this->width()-2*SHADOW_WIDTH, this->height()-2*SHADOW_WIDTH), QPixmap(skin_name));
}

bool MainWidget::event(QEvent *event)
{
    return QWidget::event(event);

    if (event->type() == QEvent::Hide)//QEvent::WindowStateChange有时候也可以
    {
        if (!FloatWg->isHidden())
        {
            FloatWg->hide();
            bfloatwinhide = true;
        }

    }
    else if (event->type() == QEvent::Show)
    {
        if(bfloatwinhide)
        {
            FloatWg->show();
            bfloatwinhide = false;
        }
    }
    /*
    else if (this->isVisible())
    {
        if(FloatWg)
        {
            if (!FloatWg->isHidden())
            {
                FloatWg->hide();
                bfloatwinhide = true;
            }
        }

    }*/

    /*
    else if(QEvent::WindowDeactivate == event->type())
    {
        if (!FloatWg->isHidden())
        {
            FloatWg->hide();
            bfloatwinhide = true;
        }
    }
    else if(QEvent::WindowActivate == event->type())
    {
        if(bfloatwinhide)
        {
            FloatWg->show();
            bfloatwinhide = false;
        }
    }
    */

    return QWidget::event(event);
}

void MainWidget::changeEvent(QEvent *event)
{
    QWidget::changeEvent(event);
    return;

    if(QEvent::WindowStateChange == event->type())
    {
        QWindowStateChangeEvent * stateEvent = dynamic_cast<QWindowStateChangeEvent*>(event);
        if(Q_NULLPTR != stateEvent){
          if(Qt::WindowMinimized == stateEvent->oldState())
          {
            qDebug()<<"窗口旧状态是最小化";
            if (!FloatWg->isHidden())
            {
                FloatWg->hide();
                bfloatwinhide = true;
            }
          }
          else if(Qt::WindowActive == stateEvent->oldState())
          {
            qDebug()<<"窗口旧状态是最大化";
            if(bfloatwinhide)
            {
                FloatWg->show();
                bfloatwinhide = false;
            }
          }
        }
    }
    QWidget::changeEvent(event);
}


void MainWidget::setTranslator(QTranslator* translator)
{
    this->translator = translator;
}

void MainWidget::changeSkin(QString skin_name)
{
    Util::writeInit(QString("./user.ini"), QString("skin"), skin_name);
    this->skin_name = skin_name;
    update();
}

void MainWidget::tcpConnected()
{
    g_sysuser->ComunixState = "已连接xxx";
}

void MainWidget::tcpDisConnected()
{
    g_sysuser->ComunixState = "连接断开xxxx";
}

void MainWidget::login()
{
    DlgLogin*userlogin = new DlgLogin(this);
    int ret = userlogin->exec();
    if(ret == QDialog::Accepted)
    {
        UpdateWinRole(g_sysuser->nlever);
        emit RoleChange();
        g_sysuser->blogin = true;

        if(g_sysuser->nlever>=2)
             title_widget->setUserMangerVisiable( true);
        else
             title_widget->setUserMangerVisiable( false);

        sysevent->PermitClearLog(RoleLogPermit());
    }

    delete userlogin;
    userlogin = nullptr;
}

void MainWidget::logout()
{
    g_sysuser->User = "无";
    g_sysuser->blogin = false;
    g_sysuser->nlever = 0;
    g_sysuser->nsupper = false;
    g_sysuser->nlever = 0;
    UpdateWinRole(g_sysuser->nlever);
    emit RoleChange();
    title_widget->setUserMangerVisiable( false);
    sysevent->PermitClearLog(RoleLogPermit());
}

void MainWidget::about()
{
    //QMessageBox::information(this,"关于","关于信息...");
    Dlg_About* dlg = new Dlg_About(this);
    dlg->exec();
}

#include "dlgmanuser.h"
void MainWidget::managerUser()
{
   DlgManUser * dlg = new DlgManUser(this);
   dlg->exec();

}
#include "dlg_role.h"
void MainWidget::managerRole()
{
   Dlg_Role * dlg = new Dlg_Role(this);
   dlg->exec();

}


void MainWidget::logtable()
{
    /*
    DROP TABLE IF EXISTS `operate_log`;
    CREATE TABLE `operate_log` (
      `id` int(11) NOT NULL AUTO_INCREMENT COMMENT 'only number',
      `devname` varchar(255) DEFAULT ' ' COMMENT '设备名',
      `host` varchar(255) DEFAULT ' ' COMMENT '主机',
      `Operater` varchar(255) DEFAULT ' ' COMMENT '操作员',
      `tTime` datetime DEFAULT NULL COMMENT '操作时间',
      `log1` varchar(255) DEFAULT ' ' COMMENT '描述1',
      `log2` varchar(255) DEFAULT ' ' COMMENT '描述2',
      `nflag` int(11) DEFAULT '0' COMMENT '成功标志',
      PRIMARY KEY (`id`)
    ) ENGINE=InnoDB DEFAULT CHARSET=utf8;
    */


    QString sqlStr;
    Mysql_Util* mu = new Mysql_Util();

     sqlStr="DROP TABLE IF EXISTS `operate_log`";
     mu->exc_sql(sqlStr);

    sqlStr = "CREATE TABLE `operate_log`(";
    sqlStr.append("`id` integer PRIMARY KEY autoincrement,");
    sqlStr.append("`devname` varchar(255) DEFAULT '',");
    sqlStr.append("`host` varchar(50) DEFAULT '',");
    sqlStr.append("`Operater` varchar(50) DEFAULT '',");
    sqlStr.append("`tTime` datetime DEFAULT '',");
    sqlStr.append("`log1` varchar(255) DEFAULT '' ,");
    sqlStr.append( "`log2` varchar(255) DEFAULT  '');");
    mu->exc_sql(sqlStr);


    mu->close_con();
}

void MainWidget::import()
{

    QString path = GetExportPath()+"/OTM"+QDateTime::currentDateTime().toString("_yyyyMMdd_HHmm.CSV");
    QString filename = QFileDialog::getOpenFileName(this, tr("导入文件"), path, tr("参数配置文件 (*.CSV);;"));

    QStringList list = filename.split('.');
    QStringList list1 = filename.split('/');

    if(list.count()>1)
    {
        QString subx = list.at(list.count()-1);
        if(subx == "CSV")
        {
            LoadCsvDefaultConvx(filename);
            return ;
        }
    }
    //保存到默认参数
    QString sfile;
    sfile = GetAppPath() + g_sDIR_Data + "/" + g_sDIR_2 + "/OTMPara.csv";
    SaveCsvDefaultConvx(sfile);

}

void MainWidget::Export()
{

    QString path = GetExportPath()+"/OTM"+QDateTime::currentDateTime().toString("_yyyyMMdd_HHmm.CSV");
    QString filename = QFileDialog::getSaveFileName(this, tr("导出配置文件"), path, tr("参数配置文件 (*.CSV);;"));

    QStringList list = filename.split('.');
    QStringList list1 = filename.split('/');

    if(list.count()>1)
    {
        QString subx = list.at(list.count()-1);
        if(subx == "CSV")
        {
            //WaveRecordRead(filename,"csv");
            SaveCsvDefaultConvx(filename);
            return ;
        }
    }

}

void MainWidget::bomwrite()
{

    //import();

    QString path = GetExportPath()+"/OTM"+QDateTime::currentDateTime().toString("_yyyyMMdd_HHmm.CSV");
    QString filename = QFileDialog::getOpenFileName(this, tr("选择需要下置文件"), path, tr("参数配置文件 (*.CSV);;"));

    QStringList list = filename.split('.');
    QStringList list1 = filename.split('/');

    if(list.count()>1)
    {
        QString subx = list.at(list.count()-1);
        if(subx == "CSV")
        {
            LoadCsvDefaultConvx(filename);
            return ;
        }
    }
    //保存到默认参数
    QString sfile;
    sfile = GetAppPath() + g_sDIR_Data + "/" + g_sDIR_2 + "/OTMPara.csv";
    SaveCsvDefaultConvx(sfile);

    //--------------------------------------------------


    Conv_Para_Sys* p1;
    Conv_PARA* pPara;
    g_sysOTM.clear();
    for(int i=0;i<g_convx_default.count();i++)
    {
      p1 = new Conv_Para_Sys();
      pPara = g_convx_default.at(i);
      if(pPara)
      {
          p1->pPara = pPara;
          p1->sTag = pPara->VName;
          p1->sValue = pPara->sDefaultValue;
          g_sysOTM.push_back(p1);
      }
    }

    for(int i=0;i<g_sysOTM.count();i++)
    {
        p1 = g_sysOTM.at(i);
        if(p1->pPara)
        {
            emit SetParaValue(p1->pPara,p1->sValue);
            emit sin_Operate(g_sysuser->User,"","本机", "下置参数",p1->pPara->VName +" 写入 "+p1->sValue+"，执行下置操作.",QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),0);
        }
    }



}

void MainWidget::bomFlushRom()
{
    if(g_sysOpate.count() <= PARA_OPERATE_GUHUA)
        return ;
    Conv_Para_Sys* sys_para1 = g_sysOpate.at(PARA_OPERATE_GUHUA);
    if(sys_para1->pPara)
    {
        emit SetParaValue(sys_para1->pPara,sys_para1->sValue);
        emit sin_Operate(g_sysuser->User,"","本机", "参数固化",sys_para1->pPara->VName +" 写入 "+sys_para1->sValue+"，执行参数固化操作.",QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),0);

    }
    else
    {
        QMessageBox::information(this,"系统信息","请检查配置[参数固化]");
    }

}

void MainWidget::vision()
{
   about();
}

void MainWidget::turnPage(int current_page)
{
    if(current_page == 0)
    {
        statked_widget->setCurrentWidget(syspara);
    }
    else if(current_page == 1)
    {
        statked_widget->setCurrentWidget(para_widget);
    }
    //else  if(current_page == 2)  // 系统调试已隐藏
    //{
    //    statked_widget->setCurrentWidget(sysdebug);
    //    sysdebug->DisPlayPage(0);
    //}
    else if(current_page == 3)
    {
        statked_widget->setCurrentWidget(sysevent);
        sysevent->PermitClearLog(RoleLogPermit());
    }
    else if(current_page == 4)
    {
        statked_widget->setCurrentWidget(wave_widget);
    }
    else if(current_page == 5)
    {
         statked_widget->setCurrentWidget(wavefault_widget);
    }
    else if(current_page == 6)
    {
        if(RoleSupperPermit())
            statked_widget->setCurrentWidget(socket_widget);
        else  if(RoleCommunitPermit())
            statked_widget->setCurrentWidget(socket_widget);

        emit showCommunixWin();
    }
    else if(current_page == 7)
    {
        FloatWg->setWindowPos1();
        if(FloatWg->isHidden())
            FloatWg->show();
        else
            FloatWg->hide();
    }
    else if(current_page == 8)
    {

        //statked_widget->setCurrentWidget(kill_mummy_widget);
        //LoginDialog* dlg = new LoginDialog(this);
        //dlg->exec();
    }
    else if(current_page == 9)
    {

        //statked_widget->setCurrentWidget(content_widget);
    }

    DisplayMainTitile(current_page);


}


void MainWidget::updateStatusBar()
{

    if(!g_sysuser->blogin)
    {
        m_User->setText(QString(" %1 [--] ").arg(g_sysuser->User));
    }
    else
    {
        switch (g_sysuser->nlever) {
        case 0:
            m_User->setText(QString(" %1 [普通用户] ").arg(g_sysuser->User));
            break;
        case 1:
            m_User->setText(QString(" %1 [高级用户] ").arg(g_sysuser->User));
            break;
        case 2:
            m_User->setText(QString(" %1 [研发用户] ").arg(g_sysuser->User));
            break;
        case 3:
            m_User->setText(QString(" %1 [超级用户] ").arg(g_sysuser->User));
            break;
        default:
            break;
        }
    }
    m_MachineCode->setText(" "+g_sysuser->MachineCode+"  ");
    g_sysuser->Company = g_sCompany;
    m_Company->setText(" "+g_sysuser->Company+"  ");
    m_ComunixState->setText(" "+g_sysuser->ComunixState+"  " + QString("[%1]").arg(g_sysuser->nRunState));

    if(g_sysPara.count() > SYS_STATE_INDEX)
    {
        Conv_Para_Sys* sys_para1 = g_sysPara.at(SYS_STATE_INDEX);
        if(sys_para1->pPara)
        {
            //0:停机；1:启动；2:运行；3：待机；4:故障；5:调试
            switch (sys_para1->pPara->nValue) {
            case 0:
                g_sysuser->RunState = "停机";
                break;
            case 1:
                g_sysuser->RunState = "启动";
                break;
            case 2:
                g_sysuser->RunState = "运行";
                break;
            case 3:
                g_sysuser->RunState = "待机";
                break;
            case 4:
                g_sysuser->RunState = "故障";
                break;
            case 5:
                g_sysuser->RunState = "调试";
                break;
            default:
                g_sysuser->RunState = QString("状态[%1]").arg(sys_para1->pPara->nValue);
                break;
            }
        }
    }
    m_RunState->setText(" "+g_sysuser->RunState+"  ");
    m_SysTime->setText(QDateTime::currentDateTime().toString("    yyyy-MM-dd hh:mm:ss    "));

    static bool blubo = false;
    //录波状态
    static bool bState = false;
    QString str = g_wave_widget->GetLuboState(bState);
    if(bState)
    {
        //blubo ~= blubo;
        if(blubo)
        {
            m_ptnRecord_stat->setIcon(icon_read);
            blubo = false;

        }
        else
        {
            m_ptnRecord_stat->setIcon(icon_clear);
            blubo = true;
        }
        m_ptnRecord_stat->setStyleSheet("color:red;");
        if(m_ptnRecord_stat->isHidden())
        {
            m_ptnRecord_stat->show();
            m_recordlb->show();
        }
    }
    else
    {
        blubo = false;
        m_ptnRecord_stat->setIcon(icon_read);
        m_ptnRecord_stat->setStyleSheet("color:green;");
        if(!m_ptnRecord_stat->isHidden())
        {
            m_ptnRecord_stat->hide();
            m_recordlb->hide();
        }
    }
    m_ptnRecord_stat->setText(str);
}

void MainWidget::InitStatusBar()
{
    m_sBar= new QStatusBar(this);
    m_sBar->setStyleSheet("QStatusBar::item{border: 0px;color:green;};");  //设置字体颜色

    m_User        = new QLabel("未登录");
    m_MachineCode = new QLabel("N/A");
    m_Company     = new QLabel("N/A");
    m_ComunixState= new QLabel("未连接");
    m_RunState    = new QLabel("N/A");
    m_SysTime     = new QLabel(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));

    m_User->setStyleSheet("color: rgb(170, 0, 255);");
    m_User->setMinimumWidth(120);
    m_User->setAlignment(Qt::AlignCenter);

    m_MachineCode->setStyleSheet("color:blue");
    m_ComunixState->setStyleSheet("color:yellow");
    m_RunState->setStyleSheet("color:yellow");
    m_Company->setStyleSheet("color:black");
    m_SysTime->setStyleSheet("color:black");

    QLabel* lb;

    lb = new QLabel("Ready",this);
    lb->setMinimumWidth(80);
    lb->setAlignment(Qt::AlignCenter);
    m_sBar->addWidget(lb,0);

    lb = new QLabel("当前用户",this);
    lb->setMinimumWidth(80);
    lb->setAlignment(Qt::AlignCenter);
    m_sBar->addWidget(lb,0);

    m_sBar->addWidget(m_User,0);

    lb = new QLabel(" 机器编号",this);
    lb->setMinimumWidth(80);
    lb->setAlignment(Qt::AlignCenter);
    m_sBar->addWidget(lb,0);

    m_sBar->addWidget(m_MachineCode,0);

    lb = new QLabel("通讯状态",this);
    lb->setMinimumWidth(80);
    lb->setAlignment(Qt::AlignCenter);
    m_sBar->addWidget(lb,0);

    m_ComunixState->setMinimumWidth(100);
    m_ComunixState->setAlignment(Qt::AlignCenter);
    m_sBar->addWidget(m_ComunixState,0);

    lb = new QLabel("运行状态",this);
    lb->setMinimumWidth(80);
    lb->setAlignment(Qt::AlignCenter);
    m_sBar->addWidget(lb,0);

    m_RunState->setAlignment(Qt::AlignCenter);
    m_RunState->setMinimumWidth(80);
    m_sBar->addWidget(m_RunState,0);

    //m_sBar->addWidget(new QLabel("  ",this),0);

    icon_clear.addPixmap(QPixmap(":/img/recoed3"));
    icon_read.addPixmap(QPixmap(":/img/recoed2"));
    icon_stop.addPixmap(QPixmap(":/img/img/led_red.png")); //

    //录波状态栏显示
    m_recordlb = new QLabel("录波状态",this);
    m_recordlb->setMinimumWidth(80);
    m_recordlb->setAlignment(Qt::AlignCenter);
    m_sBar->addWidget(m_recordlb,0);
    m_ptnRecord_stat = new QPushButton("录波状态");
    m_ptnRecord_stat->setIcon(icon_stop);
    m_ptnRecord_stat->setStyleSheet("color:green;background-color: rgb(135,206,235);");  //QColor(255, 170, 0)
    m_ptnRecord_stat->setFlat(true);
    m_sBar->addWidget(m_ptnRecord_stat,0);

    m_sBar->addWidget(new QLabel("  ",this),3);
    m_sBar->addPermanentWidget(m_Company,0);
     m_sBar->addPermanentWidget(m_SysTime,0);
    m_timerStatus = new QTimer(this);
    connect(m_timerStatus, SIGNAL(timeout()), this, SLOT(updateStatusBar()));
    m_timerStatus->start(500);

    m_recordlb->hide();
    m_ptnRecord_stat->hide();

}
void MainWidget::on_Operate(QString oprater, QString sdev, QString host, QString log1, QString log2, QString tTime, int nWriteFlag)
{
    QString sSQL="";
    QString stblname = "Operate_log";
    sSQL = "insert into ";
    sSQL += stblname;
    sSQL +=  "(devname,host,Operater,tTime,log1,log2) values ('";
    sSQL +=  sdev +"','";
    sSQL +=  host +"','";
    sSQL +=  oprater +"','";
    sSQL +=  tTime+"','";  //日志时间
    sSQL +=  log1 +"','";
    sSQL +=  log2 +"')";

     Mysql_Util* mu = new Mysql_Util();
     mu->exc_sql(sSQL);
     delete mu;
     mu = nullptr;

}

void MainWidget::glb_Message(QString msg, QString title, int nstate,int nbutton)
{
     QMessageBox::warning(this,title,msg);
}



