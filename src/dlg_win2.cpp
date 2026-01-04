#include "dlg_win2.h"
#include "ui_dlg_win2.h"
#include "dlg_win1.h"
#include "dlg_win3.h"
#include <QDebug>
#include "globalpara.h"

extern QString g_sDIR_1;
extern QString g_sDIR_2;
extern QString g_sDIR_Data;
extern void MakeDefaultDir();

Dlg_Win2::Dlg_Win2(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dlg_Win2)
{
    ui->setupUi(this);
    this->setWindowIcon(QIcon(":/img/Ltd1"));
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
   g_sDIR_1 = "/CFG/ACDC";
   g_sDIR_Data = "/Data/ACDC";
   UseComux(g_sDIR_1);


}

void Dlg_Win2::on_pBtn_DCDC_clicked()
{
    g_sDIR_1 = "/CFG/DCDC";
    g_sDIR_Data = "/Data/DCDC";
    UseComux(g_sDIR_1);

}

void Dlg_Win2::UseComux(QString str1)
{
    Dlg_Win3* dlg = new Dlg_Win3();
    if(dlg->exec() == QDialog::Accepted)
    {
        qDebug()<<g_sDIR_1 << g_sDIR_2;
        g_sProtocol = g_sDIR_2;
        QDialog::accept();

    }

}

void Dlg_Win2::on_pBtn_DCAC_clicked()
{
    g_sDIR_1 = "/CFG/DCAC";    
    g_sDIR_Data = "/Data/DCAC";
    UseComux(g_sDIR_1);
}

void Dlg_Win2::on_pBtn_AUXX_clicked()
{
  g_sDIR_1 = "/CFG/AUXX";
  g_sDIR_Data = "/Data/AUXX";
  UseComux(g_sDIR_1);
}
