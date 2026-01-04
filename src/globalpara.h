#ifndef GLOBALPARA_H
#define GLOBALPARA_H

#include "para.h"
#include <QDesktopServices>
#include <QDialog>
#include <QTableView>
#include <QScrollBar>
#include <QStandardItemModel>
#include <QClipboard>
#include <QMenu>
#include <QMessageBox>
#include <QSettings>
#include <QDomElement>
#include <QDomDocument>
#include <QFileDialog>
#include <QFileInfo>
#include <QDir>
#include "mainwidget.h"
#include "mysql_util.h"
#include "md5_util.h"
#include "socketswidget.h"

#define  SUPPER_01          0     //超级权限
#define  CHECK_COMMNIX_01   1  //检查通讯状态

#define II_EVENT_INFO  0    //0 系统事件
#define II_EVENT_LOG    1   //1 操作日志
#define II_Socket_wg    6   //通讯日志界面

#define CFG_PERMIT_ZERO        0   //0 表示授权为无
#define CFG_PERMI_GROUPDATA   10   //
#define CFG_PERMI_SYSPARA     2   //
#define CFG_PERMI_CLEARLOG    0   //


//控制参数配置
#define  PARA_OPERATE_GUHUA      6
#define  PARA_OPERATE_01_ON      8
#define  PARA_OPERATE_01_OFF     9
#define  PARA_OPERATE_02_ON      11
#define  PARA_OPERATE_02_OFF     12
#define  PARA_OPERATE_03_ON      14
#define  PARA_OPERATE_03_OFF     15
#define  PARA_OPERATE_04_ON      17
#define  PARA_OPERATE_04_OFF     18
#define  PARA_OPERATE_05_ON      20
#define  PARA_OPERATE_05_OFF     21
#define  PARA_OPERATE_06_ON      23
#define  PARA_OPERATE_06_OFF     24

#define  PARA_OPERATE_STA_01   7
#define  PARA_OPERATE_STA_02   10
#define  PARA_OPERATE_STA_03   13
#define  PARA_OPERATE_STA_04   16
#define  PARA_OPERATE_STA_05   19
#define  PARA_OPERATE_STA_06   22


extern QString GetAppPath();
extern QString GetDbPath();
extern QString GetConfigPath();
extern QString GetNetCfgPath();
extern QString GetSvrPath();
extern QString GetTemplatePath();
extern QString GetBasePath();
extern QString GetFaultWavePath();
extern QString GetRtWavePath();
extern QString GetEventLogPath();
extern QString GetFaultWavePicPath();
extern QString GetRtWavePicPath();
extern QString GetRecordPath();
extern ROLE GetRole();
extern int RoleWritePermit();
extern int RoleConfigPermit();
extern int RoleSupperPermit();
extern int RoleUserPermit();
extern int RoleIoTagPermit();
extern int  RoleLogPermit();
//CSV文件读写
extern bool readCsv(QString filePath, QList<QStringList>& data);
extern bool writeCsv(QString filePath, QList<QStringList>& data);
//记录默认参数保存功能
extern void SaveDefaultConvx(Conv_PARA* para);
extern void ClearDefaultConvx(Conv_PARA* para);
extern bool SaveCsvDefaultConvx(QString sfile);
extern bool LoadCsvDefaultConvx(QString sfile);
//记录写入数值记录功能
extern bool LoadCsvWriteConvx(QString sfile);
extern bool SaveCsvWriteConvx(QString sfile);
extern void SaveWriteConvxfile(Conv_PARA* para);
//按钮默认颜色处理
extern void InitToolButtonStyleSheet(QToolButton* button,QColor *color);
extern void InitButtonStyleSheet(QPushButton* button,QColor *color);
extern void InitEditStyleSheet(QLineEdit* peidt);
extern Conv_PARA* GetMap_ConvPara(QString key);

extern USER_PARA* g_sysuser;
extern MainWidget* g_sysWind;
extern int m_simdata;
extern ROLES g_role;

//QElapsedTimer
//实时波形
extern QList<SYS_CONVX*> g_convx;
extern Conv_PARA* g_plot_para[12];
extern PLOT_PARA* m_pWave[MAX_WAVE_NUM];  //存波形配置参数
extern QList<W_POINT*> wpt[12];
extern Conv_PARA* GetMap_ConvPara(QString key);

//故障波形
//extern QList<SYS_CONVX*> g_convx;
extern QList<FW_POINT*> m_FaultWaveList;
extern PLOT_PARA* m_pFaultWave[MAX_WAVE_NUM];  //存波形配置参数
extern QList<W_POINT*> wpt[12];
extern FW_POINT faultpoint;
extern Conv_PARA* GetMap_ConvPara(QString key);
extern bool ParseValue1(Conv_PARA *vpara,double& fv,int& nv,shht sht);
extern void loadRole();
extern void svaeRole();

extern void LoadConvx();
extern void LoadSysPara();
extern QList<SYS_CONVX*> g_convx;
extern QList<Conv_PARA*> g_sysSpy;
extern QList<Conv_PARA*> g_sysDebug;
extern QList<Conv_PARA*> g_sysWatch;

extern QList<Conv_Para_Sys*> g_sysOpate;
extern QList<Conv_Para_Sys*> g_sysPara;
extern QList<Conv_Para_Sys*> g_sysAlarm;
extern QList<Conv_Para_Sys*> g_sysWarn;
extern Conv_Para_Sys* para_sys_reset;

extern Conv_PARA* g_plot_para[12];
extern SocketsWidget* g_socket;
extern QString g_sVision;
extern QString g_sProtocol;
extern QString g_sAppname;
extern QString g_sCompany;
extern QString g_sDIR_1;
extern QString g_sDIR_2;
extern QString GetConfigPath();
extern void MakeDataDir();
extern Conv_PARA* GetMap_ConvPara(QString key);
extern void LoadSysPara();
extern SocketsWidget* g_socket;

extern QLabel* m_tblable[18];
extern QList<QLabel*>  g_sysLable;
extern USER_PARA* g_sysuser;


extern void SaveDefaultConvx(Conv_PARA* para);
extern void ClearDefaultConvx(Conv_PARA* para);



#endif // GLOBALPARA_H
