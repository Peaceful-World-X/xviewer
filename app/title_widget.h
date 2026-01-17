#ifndef TITLE_WIDGET_H
#define TITLE_WIDGET_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QMouseEvent>
#include <QHBoxLayout>
#include <QSignalMapper>
#include <QVBoxLayout>
#include "push_button.h"
#include "tool_button.h"
#include "main_menu.h"
//#include "para.h"

class TitleWidget : public QWidget
{
    Q_OBJECT
public:
    explicit TitleWidget(QWidget *parent = 0);
    void translateLanguage();
    void initMenu2(QToolButton *ptbtn);
    void initMenu3(QToolButton *ptbtn);
    void initQToolButton(QToolButton *ptbtn, QString pic_name, QString text);
signals:

    void showSkin();
    void showMin();
    void showMax();
    void showMainMenu();
    void closeWidget();
    void turnPage(int current_page);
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

public slots:
    void turnPage(QString current_page);
private:

    QPoint press_point;//鼠标按下去的点
    bool is_move;

    QLabel *version_title; //标题
    PushButton *medal_button; //勋章墙
    PushButton *skin_button; //换肤
    PushButton *main_menu_button; //主菜单
    PushButton *min_button; //最小化
    PushButton *max_button; //最小化
    PushButton *feedback_button; //反馈意见
    PushButton *close_button; //关闭
    QAction* pActionRole;
    QAction* pActiontable;
    QAction* pActionimport;
    QAction* pActionExport;
    QAction* pActionPara;
    QAction* pActionGuhua;
    QAction* pActionManagerUser;

    QLabel *safe_1_label;  //360安全卫士
    QLabel *safe_label;  //360安全卫士

     PushButton *user_button; //用户管理菜单

    QList<ToolButton *> button_list;
    QToolButton* s_button;  //参数管理
    QToolButton* v_button;  //用户管理
public:
    void HideWin(int ntool, int visiable);
    void setUserMangerVisiable(bool bvisiable = true);
};
#endif // TITLE_WIDGET_H
