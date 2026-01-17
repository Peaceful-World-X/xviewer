#include "mainwidget.h"
#include "dlg_win2.h"
#include "deskdockwidget.h"

#include <QApplication>
#include <QTranslator>
#include <QTextCodec>
#include <QFile>
#include <QIODevice>
#include <QFont>
#include <QDebug>

int main(int argc, char *argv[])
{
    // 启用高DPI缩放支持
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);

    // 创建应用程序实例
    QApplication app(argc, argv);
    QTextCodec *codec = QTextCodec::codecForName("UTF-8");
    QTextCodec::setCodecForLocale(codec);

    // 加载中文翻译
    QTranslator translator_zh;
    translator_zh.load(QString(":/qm/TianXviewer_zh"));
    app.installTranslator(&translator_zh);

    // 设置默认字体
    QFont font(QString::fromUtf8("微软雅黑"), 9);
    qApp->setFont(font);

    // 加载QSS样式表
    QFile qss(":/qss/TianXviewer");
    if (qss.open(QIODevice::ReadOnly))
    {
        qApp->setStyleSheet(qss.readAll());
        qss.close();
    }

    // 显示登录对话框
    Dlg_Win2* dlg = new Dlg_Win2();
    int ret = dlg->exec();
    if (ret == QDialog::Accepted)
    {
        MainWidget w;
        w.setTranslator(&translator_zh);
        w.showMaximized();
        return app.exec();
    }

    return 0;
}
