#include "title_widget.h"
#include "tool_button.h"
#include "globalpara.h"


TitleWidget::TitleWidget(QWidget *parent)
    : QWidget(parent)
{
    this->setWindowIcon(QIcon(":/img/Ltd1"));
    version_title = new QLabel();
    skin_button = new PushButton();
    main_menu_button = new PushButton();
    min_button = new PushButton();
    max_button = new PushButton();
    feedback_button = new PushButton();
    close_button = new PushButton();
    medal_button = new PushButton();
    user_button  = new PushButton();
    user_button->setText("用户管理");

    version_title->setObjectName("whiteLabel");

    //设置图片
    medal_button->setPicName(QString(":/sysButton/medal"));
    skin_button->setPicName(QString(":/sysButton/skin"));
    min_button->setPicName(QString(":/sysButton/min"));
    max_button->setPicName(QString(":/sysButton/skin"));
    close_button->setPicName(QString(":/sysButton/close"));
    main_menu_button->setPicName(QString(":/sysButton/menu"));
    feedback_button->setPicName(QString(":/sysButton/feedback"));

    connect(skin_button, SIGNAL(clicked()), this, SIGNAL(showSkin()));
    connect(main_menu_button, SIGNAL(clicked()), this, SIGNAL(showMainMenu()));
    connect(min_button, SIGNAL(clicked()), this, SIGNAL(showMin()));
    connect(close_button, SIGNAL(clicked()), this, SIGNAL(closeWidget()));

    QHBoxLayout *title_layout = new QHBoxLayout();
    title_layout->addWidget(version_title,0,Qt::AlignVCenter);
    title_layout->addStretch();
    title_layout->addWidget(medal_button, 0, Qt::AlignTop);
    title_layout->addWidget(skin_button, 0, Qt::AlignTop);
    title_layout->addWidget(feedback_button, 0, Qt::AlignTop);
    title_layout->addWidget(main_menu_button, 0, Qt::AlignTop);
    title_layout->addWidget(min_button, 0, Qt::AlignTop);
    title_layout->addWidget(max_button, 0, Qt::AlignTop);
    title_layout->addWidget(close_button, 0, Qt::AlignTop);
    title_layout->setSpacing(0);
    title_layout->setContentsMargins(0, 0, 5, 0);
    version_title->setContentsMargins(15, 0, 0, 0);
    skin_button->setContentsMargins(0, 0, 10, 0);

    QStringList string_list;

    string_list<<":/toolWidget/tiJian"<<":/toolWidget/muMa"<<":/toolWidget/sysdebug"<<":/toolWidget/eventlog"
        <<":/toolWidget/jiaSu"<<":/toolWidget/expert"<<":/toolWidget/commtest"<<":/toolWidget/floatwin";


    //参数管理
    s_button = new QToolButton(); //参数管理菜单
    initMenu2(s_button);
    initQToolButton(s_button,":/toolWidget/qingLi","参数管理");
    //用户管理
    v_button = new QToolButton(); //用户管理菜单
    initMenu3(v_button);
    initQToolButton(v_button,":/toolWidget/guanliyuan","用户管理");


    int nButtonWidth = 96;
    int nButtonheight = 85;
    ToolButton *tool_button;
    QHBoxLayout *button_layout = new QHBoxLayout();
    QSignalMapper *signal_mapper = new QSignalMapper(this);
    for(int i=0; i<string_list.size(); i++)
    {
        if(i==6)
        {
            //参数管理
            button_layout->addWidget(s_button, 1, Qt::AlignBottom);
            //用户管理
            button_layout->addWidget(v_button, 1, Qt::AlignBottom);

            s_button->setMinimumWidth(nButtonWidth);
            v_button->setMinimumWidth(nButtonWidth);
            s_button->setMinimumHeight(nButtonheight);
            v_button->setMinimumHeight(nButtonheight);
        }
        tool_button = new ToolButton(string_list.at(i));
        button_list.append(tool_button);
        connect(tool_button, SIGNAL(clicked()), signal_mapper, SLOT(map()));
        signal_mapper->setMapping(tool_button, QString::number(i, 11));
        tool_button->setMinimumWidth(nButtonWidth);        
        tool_button->setMinimumHeight(nButtonheight);
        button_layout->addWidget(tool_button, 1, Qt::AlignBottom);
    }
    connect(signal_mapper, SIGNAL(mapped(QString)), this, SLOT(turnPage(QString)));



    safe_1_label = new QLabel();
    safe_label = new QLabel();

    QVBoxLayout *safe_layout = new QVBoxLayout();
    safe_layout->addWidget(safe_1_label);
    safe_layout->addWidget(safe_label);
    safe_layout->setSpacing(5);
    safe_layout->setContentsMargins(0, 0, 0, 0);

    QLabel *logo_label = new QLabel();
    QPixmap pixmap(":/img/logo");
    logo_label->setPixmap(pixmap);
    logo_label->setFixedSize(pixmap.size());

    safe_1_label->setObjectName("whiteLabel");
    safe_label->setObjectName("whiteLabel");
    QFont safe_1_font = safe_1_label->font();
    safe_1_font.setPointSize(18);
    safe_1_font.setBold(true);
    safe_1_label->setFont(safe_1_font);
    safe_1_label->setMinimumWidth(100);

    safe_1_label->setAlignment(Qt::AlignHCenter | Qt::AlignBottom);
    safe_label->setAlignment(Qt::AlignHCenter | Qt::AlignTop);

    safe_label->hide();
    safe_1_label->hide();

    QFont safe_font = safe_label->font();
    safe_font.setPointSize(12);
    safe_font.setBold(true);
    safe_label->setFont(safe_font);
    safe_label->setMinimumWidth(100);

    button_layout->addStretch();
    button_layout->addLayout(safe_layout);
    button_layout->addWidget(logo_label);
    button_layout->setSpacing(8);
    button_layout->setContentsMargins(15, 0, 15, 0);

    QVBoxLayout *main_layout = new QVBoxLayout();
    //main_layout->addLayout(title_layout);
    main_layout->addLayout(button_layout);
    main_layout->setSpacing(0);
    main_layout->setContentsMargins(0, 0, 0, 0);

    this->translateLanguage();

    setLayout(main_layout);
    setFixedHeight(110);

    is_move = false;
}

void TitleWidget::translateLanguage()
{
    //version_title->setText(tr("title") + QString(" 1.2"));
    version_title->setText(tr("TianXviewer") + QString(" 1.2"));
    skin_button->setToolTip(tr("change skin"));
    main_menu_button->setToolTip(tr("main menu"));
    min_button->setToolTip(tr("minimize"));
    feedback_button->setToolTip(tr("feedback"));
    close_button->setToolTip(tr("close"));

    button_list.at(0)->setText(tr("系统信息"));
    button_list.at(1)->setText(tr("参数监控"));
    button_list.at(2)->setText(tr("系统调试"));
    button_list.at(3)->setText(tr("事件记录"));
    button_list.at(4)->setText(tr("示波器"));
    button_list.at(5)->setText(tr("波形分析"));
    button_list.at(6)->setText(tr("通讯测试"));
    button_list.at(7)->setText(tr("浮动窗口"));
    safe_1_label->setText(tr("Tian"));
    safe_label->setText(tr("xviewer"));
    //button_list.at(6)->hide();

}

void TitleWidget::turnPage(QString current_page)
{
    bool ok;
    int current_index = current_page.toInt(&ok, 10);

    for(int i=0; i<button_list.count(); i++)
    {
        ToolButton *tool_button = button_list.at(i);
        if(current_index == i)
        {
            tool_button->setMousePress(true);
        }
        else
        {
            tool_button->setMousePress(false);
        }
    }

    emit turnPage(current_index);
}

void TitleWidget::HideWin(int ntool,int visiable)
{

    ///0 系统信息
    ///1 参数监控
    ///2 系统调试
    ///3 事件记录
    ///4 示波器
    ///5 波形分析
    ///6 参数管理
    ///7 用户管理
    ///8 通讯测试
    ///9 浮动窗口
    ///
    ///
    ///

    /*
    button_list.at(0)->setText(tr("系统信息"));
    button_list.at(1)->setText(tr("参数监控"));
    button_list.at(2)->setText(tr("系统调试"));
    button_list.at(3)->setText(tr("事件记录"));
    button_list.at(4)->setText(tr("示波器"));
    button_list.at(5)->setText(tr("波形分析"));
    button_list.at(6)->setText(tr("通讯测试"));
    button_list.at(7)->setText(tr("浮动窗口"));
    */

    if(ntool==0)
    {
        if(visiable)
           button_list.at(0)->show();
        else
           button_list.at(0)->hide();

    }
    else if(ntool==1)
    {
        if(visiable)
           button_list.at(1)->show();
        else
           button_list.at(1)->hide();
    }else if(ntool==2)
    {
        if(visiable)
           button_list.at(2)->show();
        else
           button_list.at(2)->hide();
    }
    else if(ntool==3)
    {
        if(visiable)
           button_list.at(3)->show();
        else
           button_list.at(3)->hide();
    }else if(ntool==4)
    {
        if(visiable)
           button_list.at(4)->show();
        else
           button_list.at(4)->hide();
    }
    else if(ntool==5)
    {
        if(visiable)
           button_list.at(5)->show();
        else
           button_list.at(5)->hide();
    }
    else if(ntool==6)
    {
        if(visiable)
           s_button->show();
        else
           s_button->hide();
        //导入导出

        //固话参数

    }
    else if(ntool==7)
    {
        //用户管理
        if(visiable)
           v_button->show();
        else
           v_button->hide();

    }
    else if(ntool==8)  //通讯测试
    {
        if(visiable)
           button_list.at(6)->show();
        else
           button_list.at(6)->hide();

    }
    else if(ntool==9)
    {
        if(visiable)
           button_list.at(7)->show();
        else
           button_list.at(7)->hide();
    }

    //超级用户
    if(RoleSupperPermit())
    {

        pActionRole->setVisible(true);
    }
    else
    {

        pActionRole->setVisible(false);
    }


    ROLE role = g_role.role[g_sysuser->nlever];
    if(RoleLogPermit())
    {
        pActiontable->setVisible(true);
    }
    else
    {
        pActiontable->setVisible(false);
    }


    if(role.operate[5])
    {
        pActionExport->setVisible(true);
        pActionimport->setVisible(true);
    }
    else
    {
        pActionExport->setVisible(false);
        pActionimport->setVisible(false);
    }

    if(role.operate[6])
    {
        pActionPara->setVisible(true);
        pActionGuhua->setVisible(true);
    }
    else
    {
        pActionPara->setVisible(false);
        pActionGuhua->setVisible(false);
    }

    if(RoleSupperPermit())
    {
        pActiontable->setVisible(true);
        pActionExport->setVisible(true);
        pActionimport->setVisible(true);
        pActionPara->setVisible(true);
        pActionGuhua->setVisible(true);

    }
    if(RoleUserPermit())
    {
        pActionManagerUser->setVisible(true);
    }
    else
    {
        pActionManagerUser->setVisible(false);
    }


}

void TitleWidget::setUserMangerVisiable(bool bvisiable)
{
    pActionManagerUser->setVisible(bvisiable);
 }

void TitleWidget::initMenu2(QToolButton * ptbtn)
{
    ptbtn->setPopupMode(QToolButton::MenuButtonPopup);
    ptbtn->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

     QMenu* pFileMenu = new QMenu("文件");
     pActiontable = pFileMenu->addAction("清空日志");
     pFileMenu->addSeparator();
     pActionimport = pFileMenu->addAction("导入参数");
     pActionExport = pFileMenu->addAction("导出参数");
     pFileMenu->addSeparator();
     pActionPara = pFileMenu->addAction("下置参数");
     pActionGuhua= pFileMenu->addAction("固化参数");
     pFileMenu->addSeparator();
     QAction* pActionVison = pFileMenu->addAction("版本信息");
     pFileMenu->addSeparator();
     QAction* pActionabout = pFileMenu->addAction("关于");

     connect(pActiontable,&QAction::triggered, this, [=](){
         emit logtable();
         });


     connect(pActionabout,&QAction::triggered, this, [=](){
         emit about();
         });

     connect(pActionimport,&QAction::triggered, this, [=](){
         emit import();
         });
     connect(pActionExport,&QAction::triggered, this, [=](){
         emit Export();
         });

     connect(pActionPara,&QAction::triggered, this, [=](){
         emit bomwrite();
         });

     connect(pActionGuhua,&QAction::triggered, this, [=](){
         emit bomFlushRom();
         });


     connect(pActionVison,&QAction::triggered, this, [=](){
            emit vision();
         });
     pActionabout->setVisible(false);

     ptbtn->setMenu(pFileMenu);

}

void TitleWidget::initMenu3(QToolButton * ptbtn)
{
    ptbtn->setPopupMode(QToolButton::MenuButtonPopup);
    ptbtn->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

     QMenu* pFileMenu = new QMenu("文件");
     QAction* pActionLogin = pFileMenu->addAction("登录");
     QAction* pActionLogout = pFileMenu->addAction("注销");
     pFileMenu->addSeparator();

     pActionManagerUser = pFileMenu->addAction("用户管理");
     pActionRole = pFileMenu->addAction("权限管理");
     pFileMenu->addSeparator();
     QAction* pActionabout = pFileMenu->addAction("关于");
     pActionabout->setVisible(false);
     pActionManagerUser->setVisible(false);

     connect(pActionLogin,&QAction::triggered, this, [=](){
         emit login();
         });

     connect(pActionLogout,&QAction::triggered, this, [=](){
         emit logout();
         pActionRole->setVisible(false);
         pActiontable->setVisible(false);
         pActionExport->setVisible(false);
         pActionimport->setVisible(false);
         pActionPara->setVisible(false);
         pActionGuhua->setVisible(false);
         pActionManagerUser->setVisible(false);
         g_sysuser->nsupper = 0;

         });

     connect(pActionabout,&QAction::triggered, this, [=](){
         emit about();
         });

     connect(pActionManagerUser,&QAction::triggered, this, [=](){
         emit managerUser();
         });

     connect(pActionRole,&QAction::triggered, this, [=](){
         emit managerRole();
         });

     if(RoleConfigPermit())
     {
         pActionManagerUser->setVisible(true);
     }
     else
     {
         pActionManagerUser->setVisible(false);
     }
     if(RoleSupperPermit())
     {
         pActionManagerUser->setVisible(true);
         pActionRole->setVisible(true);
     }
     else
     {
         pActionManagerUser->setVisible(false);
         pActionRole->setVisible(false);
     }

     ptbtn->setMenu(pFileMenu);
}



void TitleWidget::initQToolButton(QToolButton * ptbtn,QString pic_name,QString text)
{
//设置文本颜色
    QPalette text_palette = ptbtn->palette();
    text_palette.setColor(QPalette::ButtonText, QColor(230, 230, 230));
    ptbtn->setPalette(text_palette);
    ptbtn->setText(text);

    //设置文本粗体
    QFont &text_font = const_cast<QFont &>(font());
    text_font.setWeight(QFont::Bold);
    ptbtn->setFont(text_font);

    ptbtn->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

    //设置图标
    QPixmap pixmap(pic_name);
    ptbtn->setIcon(pixmap);
    ptbtn->setIconSize(pixmap.size());

    //设置大小
    ptbtn->setFixedSize(pixmap.width()+25, pixmap.height()+25);
    ptbtn->setAutoRaise(true);
    ptbtn->setObjectName("QToolButton");
}


