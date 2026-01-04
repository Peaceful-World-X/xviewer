#include "dlg_paras.h"
#include "ui_dlg_paras.h"

#include <QSqlDriver>
#include <QSqlRecord>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QApplication>
#include <QDebug>

#include "dlg_paranet.h"
#include "dlg_paras.h"
#include "mysql_util.h"
#include "para.h"
#include "globalpara.h"

extern QList<SYS_CONVX*> g_convx;

Dlg_paras::Dlg_paras(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dlg_paras)
{
    ui->setupUi(this);
    this->setWindowIcon(QIcon(":/img/Ltd1"));

    p_group_a = new QButtonGroup(this);
    p_group_b = new QButtonGroup(this);

    p_group_a->addButton(ui->rButton_V1,0);
    p_group_a->addButton(ui->rButton_V2,1);
    p_group_a->addButton(ui->rButton_V3,2);

    p_group_b->addButton(ui->rButton_read,0);
    p_group_b->addButton(ui->rButton_write,1);
    p_group_b->addButton(ui->rButton_rw,2);

    initConv(0);

    InitButtonStyleSheet(ui->pButton_add,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pButton_modify,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pButton_delete,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pButton_ok,new QColor(0, 170, 0));

}

Dlg_paras::~Dlg_paras()
{
    delete ui;
}

void Dlg_paras::on_cmBox_Conv_currentIndexChanged(int index)
{
    initConv(index);
}


void Dlg_paras::on_cmBox_convx_currentIndexChanged(int index)
{
    initConv2(index);
}

void Dlg_paras::on_cmBox_Paras_currentIndexChanged(int index)
{

    initConv3(index);
}

void Dlg_paras::on_pButton_add_clicked()
{
    NewConvPara();
    Parachange();
}


void Dlg_paras::on_pButton_delete_clicked()
{
    DeletePara();
    Parachange();
}

void Dlg_paras::on_pButton_modify_clicked()
{

    UpdatePara();
    Parachange();
}


void Dlg_paras::initConv(int index)
{

    if(index>=g_convx.count())
        return;

     SYS_CONVX* sysconv = g_convx.at(index);
     CONVX* pconv;
     ui->cmBox_convx->clear();
     for(int i=0;i<sysconv->ConvX.count();i++)
     {
         pconv = sysconv->ConvX.at(i);
         ui->cmBox_convx->addItem(QString("%1: %2").arg(QString().sprintf("%02d",pconv->id)).arg(pconv->name));
     }
}

void Dlg_paras::initConv2(int index)
{
    int in1 = ui->cmBox_Conv->currentIndex();
    int in2 = ui->cmBox_convx->currentIndex();
     ui->cmBox_Paras->clear();
    if(in1 < 0 || in2 < 0 )
    {
        return;
    }

    QList<Conv_PARA*> listPara;
    listPara = g_convx.at(in1)->ConvX.at(in2)->listPara;
    Conv_PARA* para;
    for(int i=0;i<listPara.count();i++)
    {
        para = listPara.at(i);
        ui->cmBox_Paras->addItem(QString("%1:%2").arg(QString().sprintf("%02d",para->No.toInt())).arg(para->VName));

    }

}
void Dlg_paras::initConv3(int index)
{
    int in1 = ui->cmBox_Conv->currentIndex();
    int in2 = ui->cmBox_convx->currentIndex();
    int in3 = ui->cmBox_Paras->currentIndex();
    if(in1 < 0 || in2 < 0 || in3 < 0)
    {
        return;
    }

    Conv_PARA* para;
    para = g_convx.at(in1)->ConvX.at(in2)->listPara.at(in3);

    ui->lEdit_id->setText(para->No);
    ui->lEdit_name->setText(para->VName);

    ui->lEdit_Units->setText(para->Unit);
    ui->lEdit_nBits->setText(para->Bit);

    ui->lEdit_desc->setText(para->Desc);

    ui->lEdit_up->setText(para->LCUP);
    ui->lEdit_down->setText(para->LCDW);
    ui->lEdit_lup->setText(para->LSUP);
    ui->lEdit_ldown->setText(para->LSDW);

    ui->lEdit_min->setText(para->xMin);
    ui->lEdit_max->setText(para->xMax);

    ui->lEdit_bitdes_1->setText(para->Desc1);
    ui->lEdit_bitdes_2->setText(para->Desc2);
    ui->lEdit_bitdes_3->setText(para->Desc3);
    ui->lEdit_bitdes_4->setText(para->Desc4);
    ui->lEdit_bitdes_5->setText(para->Desc5);
    ui->lEdit_bitdes_6->setText(para->Desc6);
    ui->lEdit_bitdes_7->setText(para->Desc7);
    ui->lEdit_bitdes_8->setText(para->Desc8);
    ui->lEdit_bitdes_9->setText(para->Desc9);
    ui->lEdit_bitdes_10->setText(para->Desc10);
    ui->lEdit_bitdes_11->setText(para->Desc11);
    ui->lEdit_bitdes_12->setText(para->Desc12);
    ui->lEdit_bitdes_13->setText(para->Desc13);
    ui->lEdit_bitdes_14->setText(para->Desc14);
    ui->lEdit_bitdes_15->setText(para->Desc15);
    ui->lEdit_bitdes_16->setText(para->Desc16);

    ui->lEdit_reg->setText(para->nReg);
    ui->cmBox_authon->setCurrentIndex(para->sArea.toInt());

    ui->cmBox_datatype->setCurrentIndex(para->VType.toInt());

    switch ( para->WRState.toInt()) {
    case 0:
        ui->rButton_read->setChecked(true);
        break;
    case 1:
        ui->rButton_write->setChecked(true);
        break;
    case 2:
        ui->rButton_rw->setChecked(true);
        break;
    default:
        ui->rButton_read->setChecked(true);
        break;
    }

    switch ( para->VType.toInt()) {
    case 0:
        ui->rButton_V1->setChecked(true);
        break;
    case 1:
        ui->rButton_V2->setChecked(true);
        break;
    case 2:
        ui->rButton_V3->setChecked(true);
        break;
    default:
        ui->rButton_V1->setChecked(true);
        break;
    }

    ui->cmBox_cmd->setCurrentIndex(para->nCMD.toInt());
    ui->cmBox_datatype->setCurrentIndex(para->RType.toInt());
    ui->ckBox_change->setChecked(para->VTState.toInt());
}

void Dlg_paras::NewConvPara()
{
    /*
    int in1 = ui->cmBox_Conv->currentIndex();
    int in2 = ui->cmBox_convx->currentIndex();
    int in3 = ui->cmBox_Paras->currentIndex();
    */

     Conv_PARA* para = new Conv_PARA();
     QString str;
     str = ui->cmBox_Conv->currentText().trimmed();
     para->Net = str.right(1);
     str = ui->cmBox_convx->currentText().trimmed();
     para->NetID =QString("%1").arg( str.left(str.indexOf(':')).toInt());

     para->No = ui->lEdit_id->text().trimmed();
     para->VName = ui->lEdit_name->text().trimmed();
     para->Unit = ui->lEdit_Units->text().trimmed();
     para->Bit = ui->lEdit_nBits->text().trimmed();

     para->Desc = ui->lEdit_desc->toPlainText().trimmed();

     para->LCUP = ui->lEdit_up->text().trimmed();
     para->LCDW = ui->lEdit_down->text().trimmed();
     para->LSDW = ui->lEdit_lup->text().trimmed();
     para->LSUP = ui->lEdit_ldown->text().trimmed();

     para->xMin = ui->lEdit_min->text().trimmed();
     para->xMax = ui->lEdit_max->text().trimmed();

     para->xMin = ui->lEdit_min->text().trimmed();
     para->xMax = ui->lEdit_max->text().trimmed();

     para->Desc1 = ui->lEdit_bitdes_1->text().trimmed();
     para->Desc2 = ui->lEdit_bitdes_2->text().trimmed();
     para->Desc3 = ui->lEdit_bitdes_3->text().trimmed();
     para->Desc4 = ui->lEdit_bitdes_4->text().trimmed();
     para->Desc5 = ui->lEdit_bitdes_5->text().trimmed();
     para->Desc6 = ui->lEdit_bitdes_6->text().trimmed();
     para->Desc7 = ui->lEdit_bitdes_7->text().trimmed();
     para->Desc8 = ui->lEdit_bitdes_8->text().trimmed();
     para->Desc9 = ui->lEdit_bitdes_9->text().trimmed();
     para->Desc10 = ui->lEdit_bitdes_10->text().trimmed();
     para->Desc11 = ui->lEdit_bitdes_11->text().trimmed();
     para->Desc12 = ui->lEdit_bitdes_12->text().trimmed();
     para->Desc13 = ui->lEdit_bitdes_13->text().trimmed();
     para->Desc14 = ui->lEdit_bitdes_14->text().trimmed();
     para->Desc15 = ui->lEdit_bitdes_15->text().trimmed();
     para->Desc16 = ui->lEdit_bitdes_16->text().trimmed();

     para->nReg = ui->lEdit_reg->text().trimmed();

     para->sArea = QString("%1").arg(ui->cmBox_authon->currentIndex());
     para->nArea = ui->cmBox_authon->currentIndex();
     para->RType = QString("%1").arg(ui->cmBox_datatype->currentIndex());
     para->VType = QString("%1").arg(p_group_a->checkedId());
     para->WRState = QString("%1").arg(p_group_b->checkedId());

     para->nCMD = QString("%1").arg(ui->cmBox_cmd->currentIndex());

     if(ui->ckBox_change->isChecked()==Qt::Checked)
         para->VTState = "1";
     else
         para->VTState = "0";

     NewParaSql(para);
}

bool Dlg_paras::NewParaSql(Conv_PARA* para)
{
    int in1 = ui->cmBox_Conv->currentIndex();
    int in2 = ui->cmBox_convx->currentIndex();
    //int in3 = ui->cmBox_Paras->currentIndex();
    if(in1 < 0 || in2 < 0)
    {
        return false;
    }

     g_convx.at(in1)->ConvX.at(in2)->listPara.push_back(para);

     ui->cmBox_Paras->addItem(QString("%1:%2").arg(para->No).arg(para->VName));


     Mysql_Util* mu = new Mysql_Util();
     QString sql = "insert into NetData (NetID,VName,VType,Desc,No,Net,Unit,Bit,VTState,LCUP,LCDW,LSUP,LSDW,WRState,nReg,nCMD,RType,NRight,xMin,xMax,Desc1,Desc2,Desc3,Desc4,Desc5,Desc6,Desc7,Desc8,Desc9,Desc10,Desc11,Desc12,Desc13,Desc14,Desc15,Desc16) values('";
     QString sql1;

     sql1 =para->NetID+"','"+para->VName+"','"+para->VType+"','"+para->Desc+"','"+para->No+"','"+para->Net+"','"+
                  para->Unit+"','"+para->Bit+"','"+para->VTState+"','"+para->LCUP+"','"+para->LCDW+"','"+para->LSUP+"','"+
                  para->LSDW+"','"+para->WRState+"','"+para->nReg+"','"+para->nCMD+"','"+para->RType+"','"+para->sArea+"','"+
                  para->xMin+"','"+para->xMax+"','"+para->Desc1+"','"+para->Desc2+"','"+para->Desc3+"','"+para->Desc4+"','"+
                  para->Desc5+"','"+para->Desc6+"','"+para->Desc7+"','"+para->Desc8+"','"+para->Desc9+"','"+para->Desc10+"','"+
                  para->Desc11+"','"+para->Desc12+"','"+para->Desc13+"','"+para->Desc14+"','"+para->Desc15+"','"+para->Desc16+ "')";

     QString sqlStr = sql + sql1;

     mu->exc_sql(sqlStr);
     mu->close_con();
     delete mu;
     mu=nullptr;

     return true;
}


bool Dlg_paras::SetPara(QString sconvx,QString snet,QString spara,int index1,int index2 )
{
    if(ui->cmBox_Conv->count()>0)
        ui->cmBox_Conv->setCurrentText(sconvx);


    if(ui->cmBox_convx->count()>0)
        ui->cmBox_convx->setCurrentText(snet);

    if(ui->cmBox_Paras->count()>index2)
        ui->cmBox_Paras->setCurrentIndex(index2);
    //sConvx = "";
    //sNets  = "";
    //sPara  = "";

    qDebug()<<"sconvx"<<sconvx<<"spara"<<spara;
}


bool Dlg_paras::DeletePara()
{
    int in1 = ui->cmBox_Conv->currentIndex();
    int in2 = ui->cmBox_convx->currentIndex();
    int in3 = ui->cmBox_Paras->currentIndex();
    if(in1 < 0 || in2 < 0 || in3 < 0)
    {
        return false;
    }


    QString No;
    QString NetID;
    QString Net;

    Net = ui->cmBox_Conv->currentText().trimmed();
    Net = Net.right(1);

    NetID = ui->cmBox_convx->currentText().trimmed();
    NetID = QString("%1").arg(NetID.left(NetID.indexOf(':')).trimmed().toInt());

    No = ui->cmBox_Paras->currentText().trimmed();
    No = QString("%1").arg(No.left(No.indexOf(':')).trimmed().toInt());

    Mysql_Util* mu = new Mysql_Util();
    QString sql = QString("delete from  NetData  where No = %1 and NetID = %2 and Net = '%3' " ).arg(No).arg(NetID).arg(Net);
    mu->exc_sql(sql);
    mu->close_con();
    delete mu;
    mu=nullptr;

    g_convx.at(in1)->ConvX.at(in2)->listPara.removeAt(in3);
    ui->cmBox_Paras->removeItem(in3);

    return true;

}

bool Dlg_paras::UpdatePara()
{
    int in1 = ui->cmBox_Conv->currentIndex();
    int in2 = ui->cmBox_convx->currentIndex();
    int in3 = ui->cmBox_Paras->currentIndex();
    if(in1 < 0 || in2 < 0 || in3 < 0)
    {
        return false;
    }

    Conv_PARA* para = new Conv_PARA();
    QString str;
    str = ui->cmBox_Conv->currentText().trimmed();
    para->Net = str.right(1);
    str = ui->cmBox_convx->currentText().trimmed();
    para->NetID =QString("%1").arg( str.left(str.indexOf(':')).toInt());

    para->No = ui->lEdit_id->text().trimmed();
    para->VName = ui->lEdit_name->text().trimmed();
    para->Unit = ui->lEdit_Units->text().trimmed();
    para->Bit = ui->lEdit_nBits->text().trimmed();

    para->Desc = ui->lEdit_desc->toPlainText().trimmed();

    para->LCUP = ui->lEdit_up->text().trimmed();
    para->LCDW = ui->lEdit_down->text().trimmed();
    para->LSDW = ui->lEdit_lup->text().trimmed();
    para->LSUP = ui->lEdit_ldown->text().trimmed();

    para->xMin = ui->lEdit_min->text().trimmed();
    para->xMax = ui->lEdit_max->text().trimmed();

    para->xMin = ui->lEdit_min->text().trimmed();
    para->xMax = ui->lEdit_max->text().trimmed();

    para->Desc1 = ui->lEdit_bitdes_1->text().trimmed();
    para->Desc2 = ui->lEdit_bitdes_2->text().trimmed();
    para->Desc3 = ui->lEdit_bitdes_3->text().trimmed();
    para->Desc4 = ui->lEdit_bitdes_4->text().trimmed();
    para->Desc5 = ui->lEdit_bitdes_5->text().trimmed();
    para->Desc6 = ui->lEdit_bitdes_6->text().trimmed();
    para->Desc7 = ui->lEdit_bitdes_7->text().trimmed();
    para->Desc8 = ui->lEdit_bitdes_8->text().trimmed();
    para->Desc9 = ui->lEdit_bitdes_9->text().trimmed();
    para->Desc10 = ui->lEdit_bitdes_10->text().trimmed();
    para->Desc11 = ui->lEdit_bitdes_11->text().trimmed();
    para->Desc12 = ui->lEdit_bitdes_12->text().trimmed();
    para->Desc13 = ui->lEdit_bitdes_13->text().trimmed();
    para->Desc14 = ui->lEdit_bitdes_14->text().trimmed();
    para->Desc15 = ui->lEdit_bitdes_15->text().trimmed();
    para->Desc16 = ui->lEdit_bitdes_16->text().trimmed();

    para->nReg = ui->lEdit_reg->text().trimmed();

    para->sArea = QString("%1").arg(ui->cmBox_authon->currentIndex());
    para->nArea = ui->cmBox_authon->currentIndex();
    para->RType = QString("%1").arg(ui->cmBox_datatype->currentIndex());
    para->VType = QString("%1").arg(p_group_a->checkedId());
    para->WRState = QString("%1").arg(p_group_b->checkedId());

    para->nCMD = QString("%1").arg(ui->cmBox_cmd->currentIndex());

    if(ui->ckBox_change->isChecked()==Qt::Checked)
        para->VTState = "1";
    else
        para->VTState = "0";

    UpdatePara(para);


    Conv_PARA* paralast = g_convx.at(in1)->ConvX.at(in2)->listPara.at(in3);
    *paralast = *para;
    ui->cmBox_Paras->setItemText(ui->cmBox_Paras->currentIndex(),
                                 QString().sprintf("%02d:",ui->lEdit_id->text().toInt())+ui->lEdit_name->text().trimmed());

    return true;

}

bool Dlg_paras::Parachange()
{
    int in1 = ui->cmBox_Conv->currentIndex();
    int in2 = ui->cmBox_convx->currentIndex();
    int in3 = ui->cmBox_Paras->currentIndex();

    //通知消息参数列表
    QString str1 = ui->cmBox_Conv->currentText();
    QString str2 = ui->cmBox_convx->currentText();
    QString str3 = ui->cmBox_Paras->currentText();

    emit msgParaChange(in1,in2,in3,str1,str2,str3);
}


bool Dlg_paras::UpdatePara(Conv_PARA* para)
{
    QString No;
    QString NetID;
    QString Net;
    QString str;

    Net = ui->cmBox_Conv->currentText().trimmed();
    Net = Net.right(1);

    NetID = ui->cmBox_convx->currentText().trimmed();
    NetID = QString("%1").arg(NetID.left(NetID.indexOf(':')).trimmed().toInt());

    No = ui->cmBox_Paras->currentText().trimmed();
    No = QString("%1").arg(No.left(No.indexOf(':')).trimmed().toInt());

    str = "Set NetID = '" + para->NetID+"',  VName= '"+para->VName+"',  VType= '"+para->VType+"',  Desc= '"+para->Desc+"',  No= '"+
            para->No+"',  Net= '"+para->Net+"',  Unit= '"+para->Unit+"',  Bit= '"+para->Bit+"',  VTState= '"+para->VTState+"',  LCUP= '"+
            para->LCUP+"',  LCDW= '"+para->LCDW+"',  LSUP= '"+para->LSUP+"',  LSDW= '"+para->LSDW+"',  WRState= '"+para->WRState+"',  nReg= '"+
            para->nReg+"',  nCMD= '"+para->nCMD+"',  RType= '"+para->RType+"',  NRight= '"+para->sArea+"',  xMin= '"+para->xMin+"',  xMax= '"+
            para->xMax+"',  Desc1= '"+para->Desc1+"',  Desc2= '"+para->Desc2+"',  Desc3= '"+para->Desc3+"',  Desc4= '"+para->Desc4+"',  Desc5= '"+
            para->Desc5+"',  Desc6= '"+para->Desc6+"',  Desc7= '"+para->Desc7+"',  Desc8= '"+para->Desc8+"',  Desc9= '"+para->Desc9+"',  Desc10= '"+
            para->Desc10+"',  Desc11= '"+para->Desc11+"',  Desc12= '"+para->Desc12+"',  Desc13= '"+para->Desc13+"',  Desc14= '"+para->Desc14+"',  Desc15= '"+
            para->Desc15+"',  Desc16= '"+para->Desc16+"'";




    Mysql_Util* mu = new Mysql_Util();
    QString sql = QString("update NetData %4 where No = %1 and NetID = %2 and Net = '%3' " ).arg(No).arg(NetID).arg(Net).arg(str);
    mu->exc_sql(sql);
    mu->close_con();
    delete mu;
    mu=nullptr;

    int in1 = ui->cmBox_Conv->currentIndex();
    int in2 = ui->cmBox_convx->currentIndex();
    int in3 = ui->cmBox_Paras->currentIndex();

    Conv_PARA* para1=  g_convx.at(in1)->ConvX.at(in2)->listPara.at(in3);
    para1 = para;

}


