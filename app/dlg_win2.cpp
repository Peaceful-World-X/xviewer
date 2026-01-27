#include "dlg_win2.h"
#include "ui_dlg_win2.h"
#include "dlg_win1.h"
#include "dlg_win3.h"
#include <QDebug>
#include <QTimer>
#include <QDir>
#include "globalpara.h"

extern QString g_sDIR_1;
extern QString g_sDIR_2;
extern QString g_sDIR_Data;
extern void MakeDefaultDir();
extern void MakeDataDir();

Dlg_Win2::Dlg_Win2(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dlg_Win2)
{
    ui->setupUi(this);
    this->setWindowIcon(QIcon(":/img/app"));
    MakeDefaultDir();

    ui->pBtn_Login->hide();
    ui->pBtn_Englash->hide();
    ui->lb_company->setText(g_sCompany);

    InitButtonStyleSheet(ui->pBtn_ACDC,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_DCDC,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_DCAC,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_AUXX,new QColor(0, 170, 0));
}

Dlg_Win2::~Dlg_Win2()
{
    delete ui;
}

void Dlg_Win2::on_pBtn_Login_clicked()
{
   Dlg_Win1* dlg = new Dlg_Win1();
   dlg->exec();
}

void Dlg_Win2::on_pBtn_ACDC_clicked()
{
   g_sDIR_1 = "/Data/ACDC";
   g_sDIR_Data = "/Data/ACDC";
   UseComux(g_sDIR_1);


}

void Dlg_Win2::on_pBtn_DCDC_clicked()
{
    g_sDIR_1 = "/Data/DCDC";
    g_sDIR_Data = "/Data/DCDC";
    UseComux(g_sDIR_1);

}

void Dlg_Win2::UseComux(QString str1)
{
    // 跳过通讯协议选择对话框，直接选择第一个可用的协议
    QString dirPath = GetAppPath() + g_sDIR_1 + "/";
    QDir dir(dirPath);
    QFileInfoList fileInfoList = dir.entryInfoList(QDir::Files | QDir::NoDotAndDotDot | QDir::Dirs);

    bool foundProtocol = false;
    foreach (auto fileInfo, fileInfoList) {
        if(fileInfo.isDir())
        {
            QStringList filel2 = fileInfo.absoluteFilePath().split("/");
            g_sDIR_2 = filel2.at(filel2.count()-1);
            foundProtocol = true;
            break;
        }
    }

    // 如果没有找到协议目录，使用默认值
    if (!foundProtocol)
    {
        g_sDIR_2 = "Modbus";
    }

    qDebug()<<g_sDIR_1 << g_sDIR_2;
    MakeDataDir();
    g_sProtocol = g_sDIR_2;
    QDialog::accept();
}

void Dlg_Win2::autoSelectACDC()
{
    // 自动选择ACDC
    g_sDIR_1 = "/Data/ACDC";
    g_sDIR_Data = "/Data/ACDC";
    UseComux(g_sDIR_1);
}

void Dlg_Win2::on_pBtn_DCAC_clicked()
{
    g_sDIR_1 = "/Data/DCAC";
    g_sDIR_Data = "/Data/DCAC";
    UseComux(g_sDIR_1);
}

void Dlg_Win2::on_pBtn_AUXX_clicked()
{
  g_sDIR_1 = "/Data/AUXX";
  g_sDIR_Data = "/Data/AUXX";
  UseComux(g_sDIR_1);
}
