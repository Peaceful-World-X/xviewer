#include "dlg_role.h"
#include "ui_dlg_role.h"
#include "para.h"
#include "globalpara.h"


Dlg_Role::Dlg_Role(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dlg_Role)
{
    ui->setupUi(this);
    this->setWindowIcon(QIcon(":/img/Ltd1"));

    loadRole();
    init();

    updaterole(g_sysuser->nlever,false);
    if(g_sysuser->nlever >=3)
        ui->cmBox_role->setCurrentIndex(2);
    else
        ui->cmBox_role->setCurrentIndex(g_sysuser->nlever);

    InitButtonStyleSheet(ui->pBtn_Save,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_close,new QColor(0, 170, 0));

    ui->label_2->hide();
    ui->lEdit_Password->hide();

}


void Dlg_Role::updaterole(int level,bool b = false)
{
    if((level<0)||(level>3))
            return;
    ROLE role = g_role.role[level];
    if(b)
    {
        for(int i=0;i<12;i++)
        {
            role.function[i] = ckBox_func[i]->checkState();
        }
        for(int i=0;i<8;i++)
        {
            role.dateregion[i] = ckBox_data[i]->checkState();
        }
        for(int i=0;i<8;i++)
        {
             role.operate[i] = ckBox_operate[i]->checkState();
        }

        QString str = ui->lEdit_Password->text().trimmed();
        QString pwd = QString().sprintf("%02d",str) + str;
        pwd += "]zxcvbnm,.asdfghjk123456wertysdf";
        for(int i=0;i<22;i++)
            role.pword2[i] = pwd.at(i).toLatin1();

         g_role.role[level] = role;

    }
    else
    {
      for(int i=0;i<12;i++)
      {
          if(role.function[i])
              ckBox_func[i]->setCheckState(Qt::Checked);
          else
              ckBox_func[i]->setCheckState(Qt::Unchecked);
      }
      for(int i=0;i<8;i++)
      {
          if(role.dateregion[i])
              ckBox_data[i]->setCheckState(Qt::Checked);
          else
              ckBox_data[i]->setCheckState(Qt::Unchecked);

      }
      for(int i=0;i<8;i++)
      {
          if(role.operate[i])
              ckBox_operate[i]->setCheckState(Qt::Checked);
          else
              ckBox_operate[i]->setCheckState(Qt::Unchecked);
      }
      init();
    }
}

void Dlg_Role::init()
{
    int n1 = 0;
    ckBox_func[n1++] = ui->ckrBox_1;
    ckBox_func[n1++] = ui->ckrBox_2;
    ckBox_func[n1++] = ui->ckrBox_3;
    ckBox_func[n1++] = ui->ckrBox_4;
    ckBox_func[n1++] = ui->ckrBox_5;
    ckBox_func[n1++] = ui->ckrBox_6;
    ckBox_func[n1++] = ui->ckrBox_7;
    ckBox_func[n1++] = ui->ckrBox_8;
    ckBox_func[n1++] = ui->ckrBox_9;
    ckBox_func[n1++] = ui->ckrBox_10;
    ckBox_func[n1++] = ui->ckrBox_11;
    ckBox_func[n1++] = ui->ckrBox_12;
    //ckBox_func[n1++] = ui->ckrBox_13;
    //ckBox_func[n1++] = ui->ckrBox_14;
    //ckBox_func[n1++] = ui->ckrBox_15;
    //ckBox_func[n1++] = ui->ckrBox_16;

    n1 = 0;
    ckBox_data[n1++] = ui->ckBox_1;
    ckBox_data[n1++] = ui->ckBox_2;
    ckBox_data[n1++] = ui->ckBox_3;
    ckBox_data[n1++] = ui->ckBox_4;
    ckBox_data[n1++] = ui->ckBox_5;
    ckBox_data[n1++] = ui->ckBox_6;
    ckBox_data[n1++] = ui->ckBox_7;
    ckBox_data[n1++] = ui->ckBox_8;
    n1 = 0;
    ckBox_operate[n1++] = ui->ckBox_operate_1;
    ckBox_operate[n1++] = ui->ckBox_operate_2;
    ckBox_operate[n1++] = ui->ckBox_operate_3;
    ckBox_operate[n1++] = ui->ckBox_operate_4;
    ckBox_operate[n1++] = ui->ckBox_operate_5;
    ckBox_operate[n1++] = ui->ckBox_operate_6;
    ckBox_operate[n1++] = ui->ckBox_operate_7;
    ckBox_operate[n1++] = ui->ckBox_operate_8;

}


Dlg_Role::~Dlg_Role()
{
    delete ui;
}

void Dlg_Role::on_pBtn_close_clicked()
{

}

void Dlg_Role::on_pBtn_Save_clicked()
{
    //检查是不是超级用户 超级用户授权部分按钮功能    
   //loadRole();
    int index = ui->cmBox_role->currentIndex();
    if((index == 0)||(index == 1))
    {
      //清除日志
      ui->ckBox_operate_1->setChecked(false);
      //报文监控
      ui->ckBox_operate_4->setChecked(false);
    }
    updaterole(index,true);
    svaeRole();

}

void Dlg_Role::on_cmBox_role_currentIndexChanged(int index)
{
   updaterole(index,false);
}
