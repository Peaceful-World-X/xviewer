#include "dlg_paranet.h"
#include "mysql_util.h"
#include "ui_dlg_paranet.h"
#include "globalpara.h"

Dlg_ParaNet::Dlg_ParaNet(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dlg_ParaNet)
{
    ui->setupUi(this);
    this->setWindowIcon(QIcon(":/img/Ltd1"));

    icon_root.addPixmap(QPixmap(":/tree/root"), QIcon::Selected);
    icon_root.addPixmap(QPixmap(":/tree/root"), QIcon::Normal);
    icon_sub_net.addPixmap(QPixmap(":/tree/sub1"), QIcon::Selected);
    icon_sub_net.addPixmap(QPixmap(":/tree/sub1"), QIcon::Normal);
    icon_sub_para.addPixmap(QPixmap(":/tree/select"), QIcon::Selected);
    icon_sub_para.addPixmap(QPixmap(":/tree/unselect"), QIcon::Normal);

    InitButtonStyleSheet(ui->pBtn_Add,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_delete,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_Modify,new QColor(0, 170, 0));

}

Dlg_ParaNet::~Dlg_ParaNet()
{
    delete ui;
}


Dlg_ParaNet::SetPara(QTreeWidgetItem *in1, int in2, QTreeWidget *tree_widget, QString snnet)
{

    QString sinfo = in1->text(in2);

    ui->lEdit_id->setText(sinfo.left(2));
    ui->lEdit_name->setText(sinfo.right(sinfo.length() - 5));
    root = in1;
    rootParent = in1->parent();
    tree_widget1 = tree_widget;
    SNet = snnet;
}


Dlg_ParaNet::SetPara(TREE_SELECT* tree_select)
{
    QString sinfo;
    if(tree_select->in1 == nullptr)
    {

        ui->lEdit_id->setText("");
        ui->lEdit_name->setText("");
        root = nullptr;
        rootParent = tree_select->in1Parent;
        tree_widget1 = tree_select->tree_widget;
        SNet = tree_select->snnet;

    }
    else
    {
        sinfo =tree_select->in1->text(tree_select->in2);
        ui->lEdit_id->setText(sinfo.left(2));
        ui->lEdit_name->setText(sinfo.right(sinfo.length() - 3));
        root = tree_select->in1;
        rootParent = tree_select->in1->parent();
        tree_widget1 = tree_select->tree_widget;
        SNet = tree_select->snnet;
    }


}


void Dlg_ParaNet::on_pBtn_Add_clicked()
{
    if(!rootParent)
        return;

    QString str1 =  ui->lEdit_id->text().trimmed();
    QString str2 =  ui->lEdit_name->text().trimmed();

    QString str =QString().sprintf("%02d : ",str1.toInt())  + str2;

    QTreeWidgetItem* sub= new QTreeWidgetItem(rootParent,QStringList(str)); //子节点1
    rootParent->addChild(sub); //添加子节点
    sub->setIcon(0, icon_sub_net);

    tree_widget1->repaint();

    Mysql_Util* mu = new Mysql_Util();
    QString sql = "insert into NetG (NetNo,NetName,Net) values('"+str1+"','"+str2+"','"+SNet+"')";
    mu->exc_sql(sql);
    delete mu;
    mu = nullptr;




}

void Dlg_ParaNet::on_pBtn_Modify_clicked()
{
    if(!rootParent)
        return;
    if(!root)
        return;

    QString str1 =  ui->lEdit_id->text().trimmed();
    if(str1.length()<2)
        return ;
    QString str2 =  ui->lEdit_name->text().trimmed();
    QString str =QString().sprintf("%02d : ",str1.toInt())  + str2;
    root->setText(0,str);


    tree_widget1->repaint();

    Mysql_Util* mu = new Mysql_Util();
    QString sql = "update NetG set NetName = '"+str2+"' where Net = '"+SNet+"' and  NetNo = '"+str1+"'";
    mu->exc_sql(sql);
    delete mu;
    mu = nullptr;
}

void Dlg_ParaNet::on_pBtn_delete_clicked()
{
    if(!rootParent)
        return;    
    if(!root)
        return;

    QString str1 =  ui->lEdit_id->text().trimmed();
    if(str1.length()<2)
        return ;
    QString str2 =  ui->lEdit_name->text().trimmed();
    QString str =QString().sprintf("%02d : ",str1.toInt())  + str2;
    root->setText(0,str);

    tree_widget1->repaint();

    str1 = QString("%1").arg(str1.toInt());

    Mysql_Util* mu = new Mysql_Util();
    QString sql = "delete from NetG where NetName = '"+str2+"' and Net = '"+SNet+"' and  NetNo = '"+str1+"'";
    mu->exc_sql(sql);
    delete mu;
    mu = nullptr;

    rootParent->removeChild(root);
    root= nullptr;
    tree_widget1->repaint();
    this->close();
}

