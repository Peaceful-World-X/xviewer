#include "dlg_about.h"
#include "ui_dlg_about.h"
#include "globalpara.h"

Dlg_About::Dlg_About(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dlg_About)
{
    ui->setupUi(this);
    this->setWindowIcon(QIcon(":/img/Ltd1"));

    ui->lb_vision->setText("软件包版本 : "+g_sVision);
    ui->lb_protocol->setText("最高协议版本: "+g_sProtocol);
    ui->lb_company->setText(g_sCompany);
    InitButtonStyleSheet(ui->pushButton,new QColor(0, 170, 0));

}

Dlg_About::~Dlg_About()
{
    delete ui;
}
