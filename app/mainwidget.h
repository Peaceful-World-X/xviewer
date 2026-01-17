#ifndef MAINWIDGET_H
#define MAINWIDGET_H

#include <QTranslator>
#include <QWidget>
#include <QStackedWidget>
#include <QFile>
#include <QDir>

#include "title_widget.h"
#include "sysinfotwidget.h"
#include "content_widget.h"
#include "drop_shadow_widget.h"
#include "kill_mummy_widget.h"
#include "parawidget.h"
#include "socketswidget.h"
#include "waveplot.h"
#include "wavefaultplot.h"
#include "syspara.h"
#include "sysdebug.h"
#include "sysevent.h"
#include "util.h"
#include "para.h"
#include "dlglogin.h"
#include "deskdockwidget.h"


class KillMummyWidget;
class ContentWidget;
class SysinfotWidget;
class ParaWidget;


namespace Ui {
class MainWidget;
}

class MainWidget :public QWidget  //public DropShadowWidget //public QWidget
{
    Q_OBJECT

public:
    explicit MainWidget(QWidget *parent = 0);
    ~MainWidget();

    void setTranslator(QTranslator *translator);
    void InitWidget();
    void InitStatusBar();
    void WinLayout();
    void WinFloatWin();
    void WinSkin();
    void UpdateWinRole(int nRole);
signals:
    void SetParaValue(Conv_PARA *vpara,QString sValue);
    void sin_Operate(QString oprater, QString sdev, QString host, QString log1, QString log2, QString tTime, int nWriteFlag);
    void showCommunixWin();
    void RoleChange(bool enable = false);
protected:
    virtual void paintEvent(QPaintEvent *event);
    bool  event(QEvent *event);
    void  changeEvent(QEvent*event);
public slots:
    void turnPage(int current_page);
    void changeSkin(QString skin_name);
    void updateStatusBar();
    void tcpConnected();
    void tcpDisConnected();
    void login();
    void logout();
    void about();
    void managerUser();
    void managerRole();
    void logtable();
    void import();
    void Export();
    void bomwrite();
    void bomFlushRom();
    void vision();
    void on_Operate(QString oprater, QString sdev, QString host, QString log1, QString log2, QString tTime, int nWriteFlag);
    void UpdateWinTitile(QString title, int nPage);
    void DisplayMainTitile(int nPage);
    void glb_Message(QString msg, QString title, int nstate, int nbutton);
private:
    Ui::MainWidget *ui;
    QStackedWidget *statked_widget = nullptr;
    QTranslator* translator = nullptr; //翻译器
    TitleWidget *title_widget = nullptr; //标题栏
    ParaWidget  *para_widget = nullptr;
    WavePlot  *wave_widget = nullptr;
    WaveFaultPlot* wavefault_widget = nullptr;
    SysPara   *syspara = nullptr;
    SysDebug  *sysdebug = nullptr;
    SysEvent  *sysevent = nullptr;
    SocketsWidget *socket_widget = nullptr;
    FloatingWidget *FloatWg= nullptr;
    bool bfloatwinhide = false;

    KillMummyWidget *kill_mummy_widget = nullptr;
    ContentWidget *content_widget = nullptr;
    SysinfotWidget* sysinfotWidget = nullptr;

    QString skin_name;//主窗口背景图片的名称
    //状态栏
    QStatusBar *m_sBar;
    QTimer *m_timerStatus;
    QLabel *m_User;
    QLabel *m_MachineCode;
    QLabel *m_Company;
    QLabel *m_ComunixState;
    QLabel *m_RunState;
    QLabel *m_SysTime;
    QLabel *m_Appinfo;
    QLabel *m_Protocol;
    QLabel *m_recordlb;

    QPushButton* m_ptnRecord_stat; //录波状态显示
    QIcon icon_clear;
    QIcon icon_stop;
    QIcon icon_read;

    QString TitlieList[20];
};

#endif // MAINWIDGET_H
