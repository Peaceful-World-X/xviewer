#include "dlg_writedi.h"
#include "ui_dlg_writedi.h"
#include "globalpara.h"

extern SocketsWidget* g_socket;
Dlg_WriteDi::Dlg_WriteDi(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dlg_WriteDi)
{
    ui->setupUi(this);
    this->setWindowIcon(QIcon(":/img/Ltd1"));

    QObject::connect(ui->chBox_1, &QCheckBox::clicked,this,&Dlg_WriteDi::checkbox_change);
    QObject::connect(ui->chBox_2, &QCheckBox::clicked,this,&Dlg_WriteDi::checkbox_change);
    QObject::connect(ui->chBox_3, &QCheckBox::clicked,this,&Dlg_WriteDi::checkbox_change);
    QObject::connect(ui->chBox_4, &QCheckBox::clicked,this,&Dlg_WriteDi::checkbox_change);
    QObject::connect(ui->chBox_5, &QCheckBox::clicked,this,&Dlg_WriteDi::checkbox_change);
    QObject::connect(ui->chBox_6, &QCheckBox::clicked,this,&Dlg_WriteDi::checkbox_change);
    QObject::connect(ui->chBox_7, &QCheckBox::clicked,this,&Dlg_WriteDi::checkbox_change);
    QObject::connect(ui->chBox_8, &QCheckBox::clicked,this,&Dlg_WriteDi::checkbox_change);
    QObject::connect(ui->chBox_9, &QCheckBox::clicked,this,&Dlg_WriteDi::checkbox_change);
    QObject::connect(ui->chBox_10, &QCheckBox::clicked,this,&Dlg_WriteDi::checkbox_change);
    QObject::connect(ui->chBox_11, &QCheckBox::clicked,this,&Dlg_WriteDi::checkbox_change);
    QObject::connect(ui->chBox_12, &QCheckBox::clicked,this,&Dlg_WriteDi::checkbox_change);
    QObject::connect(ui->chBox_13, &QCheckBox::clicked,this,&Dlg_WriteDi::checkbox_change);
    QObject::connect(ui->chBox_14, &QCheckBox::clicked,this,&Dlg_WriteDi::checkbox_change);
    QObject::connect(ui->chBox_15, &QCheckBox::clicked,this,&Dlg_WriteDi::checkbox_change);
    QObject::connect(ui->chBox_16, &QCheckBox::clicked,this,&Dlg_WriteDi::checkbox_change);


    connect(this,&Dlg_WriteDi::sin_Operate,g_sysWind,&MainWidget::on_Operate);

    InitButtonStyleSheet(ui->pButton_refresh,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pButton_close,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pButton_write,new QColor(0, 170, 0));

}

Dlg_WriteDi::~Dlg_WriteDi()
{
    delete ui;
}

void Dlg_WriteDi::SetPara(Conv_PARA *vpara)
{
    m_para = vpara;
    ui->lEdit_value->setText(vpara->sValue);
    RefreshData();
    if(m_para->sValueWt != "--")
    {
        updateTips(m_para,m_para->sValueWt);
    }
}

void Dlg_WriteDi::RefreshData()
{
    ui->lEdit_value->setText(m_para->sValue);
    int nValue = m_para->nValue;

    SetCheckState(ui->chBox_1,nValue & 0x01);
    nValue >>=1;
    SetCheckState(ui->chBox_2,nValue & 0x01);
    nValue >>=1;
    SetCheckState(ui->chBox_3,nValue & 0x01);
    nValue >>=1;
    SetCheckState(ui->chBox_4,nValue & 0x01);
    nValue >>=1;
    SetCheckState(ui->chBox_5,nValue & 0x01);
    nValue >>=1;
    SetCheckState(ui->chBox_6,nValue & 0x01);
    nValue >>=1;
    SetCheckState(ui->chBox_7,nValue & 0x01);
    nValue >>=1;
    SetCheckState(ui->chBox_8,nValue & 0x01);
    nValue >>=1;
    SetCheckState(ui->chBox_9,nValue & 0x01);
    nValue >>=1;
    SetCheckState(ui->chBox_10,nValue & 0x01);
    nValue >>=1;
    SetCheckState(ui->chBox_11,nValue & 0x01);
    nValue >>=1;
    SetCheckState(ui->chBox_12,nValue & 0x01);
    nValue >>=1;
    SetCheckState(ui->chBox_13,nValue & 0x01);
    nValue >>=1;
    SetCheckState(ui->chBox_14,nValue & 0x01);
    nValue >>=1;
    SetCheckState(ui->chBox_16,nValue & 0x01);
    nValue >>=1;
    SetCheckState(ui->chBox_16,nValue & 0x01);



    ui->lEdit_bitdes_1->setText(m_para->Desc1);
    ui->lEdit_bitdes_2->setText(m_para->Desc2);
    ui->lEdit_bitdes_3->setText(m_para->Desc3);
    ui->lEdit_bitdes_4->setText(m_para->Desc4);
    ui->lEdit_bitdes_5->setText(m_para->Desc5);
    ui->lEdit_bitdes_6->setText(m_para->Desc6);
    ui->lEdit_bitdes_7->setText(m_para->Desc7);
    ui->lEdit_bitdes_8->setText(m_para->Desc8);
    ui->lEdit_bitdes_9->setText(m_para->Desc9);
    ui->lEdit_bitdes_10->setText(m_para->Desc10);
    ui->lEdit_bitdes_11->setText(m_para->Desc11);
    ui->lEdit_bitdes_12->setText(m_para->Desc12);
    ui->lEdit_bitdes_13->setText(m_para->Desc13);
    ui->lEdit_bitdes_14->setText(m_para->Desc14);
    ui->lEdit_bitdes_15->setText(m_para->Desc15);
    ui->lEdit_bitdes_16->setText(m_para->Desc16);



}

void Dlg_WriteDi::checkbox_change()
{
    int nValue = 0;

    nValue += GetCheckState(ui->chBox_16);
    nValue<<=1;
    nValue += GetCheckState(ui->chBox_15);
    nValue<<=1;
    nValue += GetCheckState(ui->chBox_14);
    nValue<<=1;
    nValue += GetCheckState(ui->chBox_13);
    nValue<<=1;
    nValue += GetCheckState(ui->chBox_12);
    nValue<<=1;
    nValue += GetCheckState(ui->chBox_11);
    nValue<<=1;
    nValue += GetCheckState(ui->chBox_10);
    nValue<<=1;
    nValue += GetCheckState(ui->chBox_9);
    nValue<<=1;
    nValue += GetCheckState(ui->chBox_8);
    nValue<<=1;
    nValue += GetCheckState(ui->chBox_7);
    nValue<<=1;
    nValue += GetCheckState(ui->chBox_6);
    nValue<<=1;
    nValue += GetCheckState(ui->chBox_5);
    nValue<<=1;
    nValue += GetCheckState(ui->chBox_4);
    nValue<<=1;
    nValue += GetCheckState(ui->chBox_3);
    nValue<<=1;
    nValue += GetCheckState(ui->chBox_2);
    nValue<<=1;
    nValue += GetCheckState(ui->chBox_1);

    ui->lEdit_value->setText(QString().sprintf("%04X",nValue));

}

int Dlg_WriteDi::GetCheckState(QCheckBox *pbox)
{
    if(pbox->isChecked())
        return 1;
    else
        return 0;
}

void Dlg_WriteDi::SetCheckState(QCheckBox *pbox, int nv)
{
    pbox->setChecked(nv);
}

void Dlg_WriteDi::on_pButton_refresh_clicked()
{
    RefreshData();
}

void Dlg_WriteDi::on_pButton_write_clicked()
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
        return;
    }

  QString sValueWt = ui->lEdit_value->text().trimmed();
  emit SetParaValue(m_para,sValueWt);
  emit sin_Operate(g_sysuser->User,"","本机","参数写入",m_para->VName +" 写入："+ sValueWt,QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),0);
  m_para->sValueWt = sValueWt;
  SaveWriteConvxfile(m_para);
  updateTips(m_para,sValueWt);
}

void Dlg_WriteDi::updateTips(Conv_PARA *vpara,QString value)
{
    QString tips = QString("[最新写入] %1: %2 ").arg(vpara->VName).arg(value);
    ui->lEdit_value->setToolTip(tips);
    ui->pButton_write->setToolTip(tips);
}

