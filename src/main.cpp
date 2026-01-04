#include "mainwidget.h"
#include <QApplication>
#include <QTranslator>
#include <QTextCodec>
#include <QFile>
#include <QDebug>
#include<QSharedMemory>

#include "deskdockwidget.h"
#include "dlg_win2.h"


int main(int argc, char *argv[])
{
    //QApplication a(argc, argv);

    //选择文字
    QTextCodec *codec = QTextCodec::codecForName("System");
    QTextCodec::setCodecForLocale(codec);
    //选择系统编码
    QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
    QApplication app(argc, argv);
    //系统编码
    QTranslator translator_zh;
    translator_zh.load(QString(":/qm/TianXviewer_zh"));
    app.installTranslator(&translator_zh);

    //加载QSS样式表
    QFile qss(":/qss/TianXviewer");
    qss.open(QFile::ReadOnly);
    qApp->setStyleSheet(qss.readAll());
    qss.close();

    //设置默认字体
    //QApplication application(argc, argv);

    QFont font("微软雅黑",9); //使用微软雅黑字体，大小为14，加粗并斜体
    qApp->setFont(font);

    /* 程序运行一次
    QSharedMemory shared_memory;
    shared_memory.setKey(QString("TianXviewer"));
    if(shared_memory.attach())
    {
        return 0;
    }
    if(shared_memory.create(1)) //创建唯一程序
    */

    {
        /*  浮动窗口
        FloatingWidget *w1 = new FloatingWidget(FloatingWidget::AllArea);
        w1->show();
        */
        Dlg_Win2* dlg = new Dlg_Win2();
        int ret = dlg->exec();
        if(ret == QDialog::Accepted)
        {
            MainWidget w;
            w.setTranslator(&translator_zh);
            w.showMaximized();
            return app.exec();
        }

    }
}
