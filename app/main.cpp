#include "mainwidget.h"
#include "globalpara.h"

#include <QApplication>
#include <QTranslator>
#include <QTextCodec>
#include <QFile>
#include <QIODevice>
#include <QFont>
#include <QDebug>
#include <QDir>
#include <QIcon>

extern QString g_sDIR_1;
extern QString g_sDIR_2;
extern QString g_sDIR_Data;
extern QString GetAppPath();
extern void MakeDefaultDir();
extern void MakeDataDir();

int main(int argc, char *argv[])
{
    // 启用高DPI缩放支持
    // QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    // QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);

    // 创建应用程序实例
    QApplication app(argc, argv);

    // 设置应用程序图标
    app.setWindowIcon(QIcon(":/img/app.ico"));
    QTextCodec *codec = QTextCodec::codecForName("UTF-8");
    QTextCodec::setCodecForLocale(codec);

    // 设置默认字体
    QFont font(QString::fromUtf8("微软雅黑"), 9);
    qApp->setFont(font);

    // 加载QSS样式表
    QFile qss(":/qss/Xviewer.qss");
    if (qss.open(QFile::ReadOnly)) {
        qApp->setStyleSheet(qss.readAll());
        qss.close();
    }

    // 直接使用固定配置：Data/100.023.001
    MakeDefaultDir();
    g_sDIR_1 = "/Data";
    g_sDIR_Data = "/Data";
    g_sDIR_2 = "100.023.001";
    g_sProtocol = g_sDIR_2;

    MakeDataDir();

    // 直接启动主窗口，跳过所有弹窗
    MainWidget w;
    w.showMaximized();
    return app.exec();
}
