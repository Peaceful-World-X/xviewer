#include "dlg_win1.h"
#include "ui_dlg_win1.h"

extern QString g_sDIR_1;
extern QString g_sDIR_2;

Dlg_Win1::Dlg_Win1(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dlg_Win1)
{
    ui->setupUi(this);
    this->setWindowIcon(QIcon(":/img/Ltd1"));
}

Dlg_Win1::~Dlg_Win1()
{
    delete ui;
}
