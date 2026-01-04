#-------------------------------------------------
#
# Project created by QtCreator 2021-06-14T18:28:43
#
#-------------------------------------------------

QT       += core gui
QT       += sql
QT       += network
QT       += xml
QT       += widgets printsupport
# QT += opengl

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = Xviewer
TEMPLATE = app

RC_ICONS += codeapp.ico
# RC_ICONS += device.ico

# The following define makes your compiler emit warnings if you use
# any feature of Qt which as been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.

# DEFINES += QT_DEPRECATED_WARNINGS
# DEFINES += QCUSTOMPLOT_USE_OPENGL #模块支持。

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

# 单步调试信息
# QMAKE_CXXFLAGS_RELEASE = $$QMAKE_CFLAGS_RELEASE_WITH_DEBUGINFO
# QMAKE_LFLAGS_RELEASE = $$QMAKE_LFLAGS_RELEASE_WITH_DEBUGINFO

CONFIG(debug,debug|release){
DESTDIR = ./../Xview_bin
LIBS += -L./../Xview_bin
}

CONFIG(release,debug|release){
DESTDIR = ./../Xview_bin
LIBS += -L./../Xview_bin

}


SOURCES += main.cpp\
        mainwidget.cpp \
    title_widget.cpp \
    tool_button.cpp \
    push_button.cpp \
    main_menu.cpp \
    common.cpp \
    util.cpp \
    kill_mummy_widget.cpp \
    content_widget.cpp \
    sysinfotwidget.cpp \
    drop_shadow_widget.cpp \
    parawidget.cpp \
    mysql_util.cpp \
    cfg_net_widget.cpp \
    login_dialog.cpp \
    msg_box.cpp \
    loading_widget.cpp \
    account_item.cpp \
    dlg_paranet.cpp \
    dlg_paras.cpp \
    deskdockwidget.cpp \
    qcustomplot.cpp \
    socketswidget.cpp \
    ttiansockets.cpp \
    tcpsocket.cpp \
    syspara.cpp \
    sysdebug.cpp \
    sysevent.cpp \
    dlg_write.cpp \
    dlg_writedi.cpp \
    dlg_plot.cpp \
    tooltip.cpp \
    floatingwin.cpp \
    XxwTracer.cpp \
    wavefaultplot.cpp \
    chconfig.cpp \
    dlgfaultmsg.cpp \
    dlg_faultch.cpp \
    waveplot.cpp \
    qcplot.cpp \
    dlg_syspara.cpp \
    wmic.cpp \
    cheventcfg.cpp \
    dlglogin.cpp \
    dlgmanuser.cpp \
    dlg_win2.cpp \
    dlg_win1.cpp \
    dlg_win3.cpp \
    cplotrtdata.cpp \
    dlg_communix.cpp \
    dlg_role.cpp \
    dlg_about.cpp

HEADERS  += mainwidget.h \
    title_widget.h \
    tool_button.h \
    push_button.h \
    main_menu.h \
    common.h \
    util.h \
    kill_mummy_widget.h \
    content_widget.h \
    sysinfotwidget.h \
    drop_shadow_widget.h \
    parawidget.h \
    mysql_util.h \
    cfg_net_widget.h \
    login_dialog.h \
    msg_box.h \
    loading_widget.h \
    account_item.h \
    dlg_paranet.h \
    para.h \
    dlg_paras.h \
    deskdockwidget.h \
    qtinclude.h \
    qcustomplot.h \
    socketswidget.h \
    ttiansockets.h \
    tcpsocket.h \
    syspara.h \
    sysdebug.h \
    sysevent.h \
    dlg_write.h \
    dlg_writedi.h \
    dlg_plot.h \
    tooltip.h \
    floatingwin.h \
    XxwTracer.h \
    wavefaultplot.h \
    chconfig.h \
    dlgfaultmsg.h \
    dlg_faultch.h \
    waveplot.h \
    qcplot.h \
    dlg_syspara.h \
    wmic.h \
    cheventcfg.h \
    globalpara.h \
    dlglogin.h \
    dlgmanuser.h \
    md5_util.h \
    dlg_win2.h \
    dlg_win1.h \
    mydefin.h \
    dlg_win3.h \
    cplotrtdata.h \
    dlg_communix.h \
    dlg_role.h \
    dlg_about.h

FORMS    += mainwidget.ui \
    dlg_paranet.ui \
    dlg_paras.ui \
    deskdockwidget.ui \
    socketswidget.ui \
    syspara.ui \
    sysdebug.ui \
    sysevent.ui \
    dlg_write.ui \
    dlg_writedi.ui \
    dlg_plot.ui \
    floatingwin1.ui \
    floatingwin.ui \
    wavefaultplot.ui \
    chconfig.ui \
    dlgfaultmsg.ui \
    dlg_faultch.ui \
    waveplot.ui \
    dlg_syspara.ui \
    cheventcfg.ui \
    dlglogin.ui \
    dlgmanuser.ui \
    dlg_win2.ui \
    dlg_win1.ui \
    dlg_win3.ui \
    dlg_communix.ui \
    dlg_role.ui \
    dlg_about.ui

RESOURCES += \
    Resources/Xviewer.qrc

DISTFILES +=
