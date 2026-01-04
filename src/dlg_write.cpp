#include "dlg_write.h"
#include "ui_dlg_write.h"
#include "socketswidget.h"
#include "globalpara.h"

extern SocketsWidget* g_socket;
Dlg_Write::Dlg_Write(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dlg_Write)
{
    ui->setupUi(this);
    this->setWindowIcon(QIcon(":/img/Ltd1"));

    connect(this,&Dlg_Write::sin_Operate,g_sysWind,&MainWidget::on_Operate);
    InitButtonStyleSheet(ui->pButton_close,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pButton_write,new QColor(0, 170, 0));

}

Dlg_Write::~Dlg_Write()
{
    delete ui;
}

void Dlg_Write::on_pButton_write_clicked()
{
#if CHECK_COMMNIX_01
    if(g_sysuser->nRunState != 1)
    {
        QMessageBox::warning(this,"系统信息","通讯异常，无法执行写入操作!");
        return;
    }
#endif

    if(!RoleWritePermit())
    {
        QMessageBox::information(this,"提示信息:","用户未登录，或者无写入权限！");
        return ;
    }

    QString sValueWt = ui->lEdit_value->text().trimmed();
    emit SetParaValue(m_para,ui->lEdit_value->text().trimmed());
    emit sin_Operate(g_sysuser->User,"","本机","参数写入",m_para->VName +" 写入："+ sValueWt,QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),0);
    m_para->sValueWt = sValueWt;
    SaveWriteConvxfile(m_para);
    updateTips(m_para,sValueWt);
}

void Dlg_Write::SetPara(Conv_PARA *vpara)
{
    m_para = vpara;
    ui->lEdit_value->setText(vpara->sValue);
    if(m_para->sValueWt != "--")
    {
        updateTips(m_para,m_para->sValueWt);
    }
}

void Dlg_Write::updateTips(Conv_PARA *vpara,QString value)
{
    QString tips = QString("[最新写入] %1: %2 ").arg(vpara->VName).arg(value);
    ui->lEdit_value->setToolTip(tips);
    ui->pButton_write->setToolTip(tips);
}
