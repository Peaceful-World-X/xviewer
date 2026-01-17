#ifndef PARAWIDGET_H
#define PARAWIDGET_H

#include <QWidget>
#include <QSplitter>
#include <QToolButton>
#include <QPushButton>
#include <QLabel>
#include <QProgressBar>
#include <QTreeWidget>
#include <QTableView>
#include <QStandardItemModel>
#include <QHeaderView>
#include <QPainter>
#include <QPen>
#include <QHBoxLayout>
#include <QEvent>
#include <QVBoxLayout>
#include <QStyleFactory>
#include <QDebug>
#include <QDir>
#include <QScrollBar>
#include <QMenu>
#include <QMessageBox>
#include "mysql_util.h"
#include "cfg_net_widget.h"
#include "login_dialog.h"
#include "para.h"
#include "socketswidget.h"


class ParaWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ParaWidget(QWidget *parent = 0);

    void LoadNet();
    void LoadPara(int nid, QString snet);
    void LoadPara2(int nid, QString snet);

signals:
    void SetConvX(CONVX *pconvx);
    void msgParaChange(int l1, int l2, int l3, QString str1, QString str2, QString str3);
    void sin_Operate(QString oprater, QString sdev, QString host, QString log1, QString log2, QString tTime, int nWriteFlag);
    void setWavePlot(Conv_PARA* para,int nChannal);
    void setFloatWin(Conv_PARA* para,int nChannal);

public slots:

    void RefreshViewValue();
    void RefreshViewValue2();
    void on_tableView_customContextMenuRequested(QPoint pos);

    void fucParaChange(int l1, int l2, int l3, QString str1, QString str2, QString str3);
    void treeItemClicked(QTreeWidgetItem *in1, int in2);
    void fucSlotTest2(QTreeWidgetItem *in1, int in2);
    void onDoubleClicked(const QModelIndex &index);
    void treeitemPressedSlot(QTreeWidgetItem * in1, int column);   //用来判断是否是鼠标右键按下的槽函数
    void ParaGroupSlot();   //与QAction想关联的槽函数
    void ParaItemSlot();   //与QAction想关联的槽函数
    void initMenu();
    void RoleChange(bool enable = false);
    //写数据操作
    void WriteAction_triggered();
    //配置操作
    void CfgAction_triggered();

    void showToolTip(const QModelIndex &index);
    void addPlot1();
    void addActSys();
    void addActDebug();
    void addActWatch();
    void addActDefault();
    void CopytoClipboard();
    void InitTableView(QTableView *pView);
    void addActFloatWin();
    void AddConvx(int id,QString snet);
    void delteConvx(int id,QString snet);
    void ModifyConvx(int id,QString snet);
private:
    QSplitter *main_splitter;
    QSplitter *sub_splitter;
    QTreeWidget *left_tree_widget;
    QTableView *right_tableview;
    QTableView *watch_tableview;
    Mysql_Util* mysql_ptr;
    QAction * actionGroup;   //自定义的QAction
    QAction * actionItem;   //自定义的QAction

    TREE_SELECT* tree_select = nullptr;

    QTreeWidgetItem *root;
    QTreeWidgetItem *sub_A;
    QTreeWidgetItem *sub_R;
    QTreeWidgetItem *sub_C;

    QIcon icon_root;
    QIcon icon_sub_net;
    QIcon icon_sub_para;
    QIcon icon_read;
    QIcon icon_write;
    QIcon icon_rw;

public:
    QString sConvx;
    QString sNets;
    QString sPara;
    void RightMenu(int n);

    QMenu *tableviewMenue;

    QAction *pWriteAction;
    QAction *plot1;
    QAction *plot2;
    QAction *plot3;
    QAction *plot4;
    QAction *plot5;
    QAction *plot6;
    QAction *plot7;
    QAction *plot8;
    QAction *plot9;
    QAction *plot10;
    QAction *plot11;
    QAction *plot12;


    QAction *pActSys;
    QAction *pActDebug;
    QAction *pActWatch;
    QAction *pActDefault;
    QAction *pActFloatWin;
    QAction *pcfgAction;
    QAction *pcopy;

    QMenu *tableviewMenue1;
    QMenu *tableviewMenue2;
    QAction *deleteSelectionAction;
    QAction *translationSelectionAction;

    int num1=0;
    int num2=0;

    CONVX *m_pconv=nullptr;
    QMutex mutex;
    QTimer tm;
    void SetActions(Conv_PARA *para, QAction *plot1, int n);
protected:
    void hideButton();
};

#endif // PARAWIDGET_H
