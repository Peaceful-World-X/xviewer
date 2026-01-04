#include "dlgmanuser.h"
#include "ui_dlgmanuser.h"

#include <QSettings>
#include <QMessageBox>
#include <QScrollBar>
#include <QStandardItemModel>
#include <QHeaderView>
#include <QDebug>
#include "mysql_util.h"
#include "md5_util.h"


#include <QtSql/QSqlDriver>
#include <QtSql/QSqlError>
#include <QtSql/QSqlDatabase>
#include <QtSql/QSqlQuery>
#include <QSqlQueryModel>
#include <QDir>
#include "globalpara.h"

extern QString GetDbPath();


DlgManUser::DlgManUser(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DlgManUser)
{
    ui->setupUi(this);
    this->setWindowIcon(QIcon(":/img/Ltd1"));

    connect(this,&DlgManUser::sin_Operate,g_sysWind,&MainWidget::on_Operate);

    loadCfg();
    initView(ui->tView1);
    loadUser();

    ui->lEdit_pwd1->setEchoMode(QLineEdit::Password);
    ui->lEdit_pwd2->setEchoMode(QLineEdit::Password);

    InitButtonStyleSheet(ui->pBt_cleartbl,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBt_changpwd,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBt_add,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBt_delete,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBt_ok,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBt_right,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBt_close,new QColor(0, 170, 0));

    ui->pBt_right->hide();
    ui->pBt_cleartbl->hide();

    if(g_sysuser->nsupper)
        ui->pBt_cleartbl->show();
}

DlgManUser::~DlgManUser()
{
    delete ui;
}

void DlgManUser::loadCfg()
{
    QString sfile = GetDbPath()+"/dbcfg.ini";

    QSettings * configIni = new QSettings(sfile,QSettings::IniFormat);
    /*
    m_baseCfg.sHostip = configIni->value("/datebase/ip","192.168.2.100").toString();
    m_baseCfg.nport = configIni->value("/datebase/port","3306").toInt();
    m_baseCfg.sUser = configIni->value("/datebase/user","root").toString();
    m_baseCfg.sPwd = configIni->value("/datebase/password","system").toString();
    m_baseCfg.sBasename = configIni->value("/datebase/name","mqc").toString();
    m_baseCfg.nRunMode = configIni->value("/Server/RunMode","1").toInt();
    m_baseCfg.AutoUpdate = configIni->value("/Server/AutoUpdate","0").toInt();
    */

    delete configIni;
    configIni = nullptr;


}
void DlgManUser::initView(QTableView * pView)
{
    QFont font = pView->horizontalHeader()->font();
    font.setBold(true);
    pView->horizontalHeader()->setFont(font);

    pView->horizontalHeader()->setStretchLastSection(true); //设置充满表宽度
    pView->setFrameShape(QFrame::NoFrame); //设置无边框

    pView->verticalHeader()->setVisible(false); //设置垂直头不可见
    pView->setSelectionMode(QAbstractItemView::ExtendedSelection);  //可多选（Ctrl、Shift、  Ctrl+A都可以）
    pView->setSelectionBehavior(QAbstractItemView::SelectRows);  //设置选择行为时每次选择一行
    pView->setEditTriggers(QAbstractItemView::NoEditTriggers); //设置不可编辑
    pView->horizontalHeader()->resizeSection(0,100); //设置表头第一列的宽度为150
    pView->horizontalHeader()->setMinimumHeight(20);
    pView->setAlternatingRowColors(true);


    //pView->setStyleSheet("selection-background-color:lightblue;"); //设置选中背景色
    pView->setStyleSheet("selection-background-color:lightblue;font: 10pt '微软雅黑';"); //设置选中背景色


    pView->horizontalHeader()->setStyleSheet("QHeaderView::section{background:skyblue;}"); //设置表头背景色

    pView->horizontalScrollBar()->setStyleSheet("QScrollBar{background:transparent; height:20px;}"
      "QScrollBar::handle{background:lightgray; border:2px solid transparent; border-radius:5px;}"
      "QScrollBar::handle:hover{background:gray;}"
      "QScrollBar::sub-line{background:transparent;}"
      "QScrollBar::add-line{background:transparent;}");

    pView->verticalScrollBar()->setStyleSheet("QScrollBar{background:transparent; width: 10px;}"
      "QScrollBar::handle{background:lightgray; border:2px solid transparent; border-radius:5px;}"
      "QScrollBar::handle:hover{background:gray;}"
      "QScrollBar::sub-line{background:transparent;}"
      "QScrollBar::add-line{background:transparent;}");

    pView->setAlternatingRowColors( true );

    /*
    pView->setStyleSheet( "QTableView{background-color: rgb(255, 255, 255);"
           "alternate-background-color: rgb(167, 220, 168);}" );
           */


    pView->setStyleSheet( "QTableView{background-color: rgb(255,255,242);"
           "alternate-background-color: rgb(167, 220, 168);}" );


       QStandardItemModel* model = new QStandardItemModel();

       /* 设置列数 */
       model->setColumnCount(6);
       model->setHeaderData(0, Qt::Horizontal, "用户唯一编号");
       model->setHeaderData(1, Qt::Horizontal, "用户名");
       model->setHeaderData(2, Qt::Horizontal, "权限等级");
       model->setHeaderData(3, Qt::Horizontal, "权限");
       model->setHeaderData(4, Qt::Horizontal, "密码");
       model->setHeaderData(5, Qt::Horizontal, "备注");

       /* 设置行数 */
       model->setRowCount(14);
       model->setHeaderData(0, Qt::Vertical, "第1节课");
       pView->setModel(model);


       /* 设置列宽在可视界面自适应宽度 */
       //pView->horizontalHeader()->setResizeMode(QHeaderView::Stretch);
       /* 行颜色交替显示 */
       pView->setAlternatingRowColors(true);
       /* 不允许在图形界面修改内容 */
       pView->setEditTriggers(QAbstractItemView::NoEditTriggers);

       /* 在表格内加入内容 */
       model->setItem(0, 0, new QStandardItem("数学"));

       /* 显示表 */
       pView->show();

}

void DlgManUser::loadUser()
{
    QString tmp1="";

    tmp1 = "SELECT id,username,right1,rights,password,captcha from `oxe_user` ";
    QString sqlStr=tmp1;
    QStandardItemModel* model= (QStandardItemModel*)ui->tView1->model();
    Mysql_Util* mu = new Mysql_Util();
    mu->fill_table_view(sqlStr,model,model->columnCount());
    delete mu;

    for(int i=0;i<model->rowCount();i++)
    {
        model->item(i,4)->setText("--");
    }


}

bool DlgManUser::newUser()
{
    QString tmp1="";
    QString userid = ui->lEdit_userid->text().trimmed();
    QString username = ui->lEdit_user->text().trimmed();
    if(username == "supper01")
        return false;
    int nlever = ui->cmbBox_right->currentIndex();
    if (nlever > g_sysuser->nlever )
        return false;

    QString password1 = ui->lEdit_pwd1->text().trimmed();
    QString password2 = ui->lEdit_pwd2->text().trimmed();
    QString captcha ="";

    if(password1.length() < 8)
    {
        QMessageBox::information(this,"系统信息","修改失败，密码长度小于8!",QMessageBox::Yes);
        return false;
    }
    if(password2.length() < 8)
        return false;
    if(username.length() < 4)
    {
        QMessageBox::information(this,"系统信息","修改失败，用户长度小于5!",QMessageBox::Yes);
        return false;
    }
    if(password1!=password2)
    {
        QMessageBox::information(this,"系统信息","修改失败，密码不一致!",QMessageBox::Yes);
        return false;
    }

    QAbstractItemModel *Imodel=ui->tView1->model();
    //QString name;
    for(int i=0;i<Imodel->rowCount();i++)
    {
        QAbstractItemModel *Imodel=ui->tView1->model();
        QModelIndex Iindex = Imodel->index(i,1);  //index.row()为算选择的行号。1为所选中行的第一列。。
        QVariant datatemp=Imodel->data(Iindex);
        QString name=Imodel->data(Iindex).toString();

        if(name == username)
        {
            QMessageBox::information(this,"系统信息","用户名重复!",QMessageBox::Yes);
            return false;
        }
    }


    tmp1 = "insert into  `oxe_user` (id,username,password,captcha,right1,rights) values(";
    tmp1 = tmp1 +userid+",'"+ username + "','";
    MD5_Util * md5 = new MD5_Util();
    tmp1 = tmp1 + md5->md5_encry( password1 )+ "','--',"+QString("%1,'%2'").arg(ui->cmbBox_right->currentIndex()).arg(ui->cmbBox_right->currentText().trimmed())+")";

    qDebug()<<tmp1;
    QString sqlStr=tmp1;
    Mysql_Util* mu = new Mysql_Util();
    if(mu->exc_sql(sqlStr))
    {
        delete mu;
        return true;
    }
     return true;
}

bool DlgManUser::deleteUser()
{
    QString tmp1="";
    QString username = ui->lEdit_user->text().trimmed();
    tmp1 = "delete from   `oxe_user` where username =  '";
    tmp1 = tmp1 + username + "'";
    QString sqlStr=tmp1;
    Mysql_Util* mu = new Mysql_Util();
    mu->exc_sql(sqlStr);
    mu->close_con();
    return true;

}

bool DlgManUser::changepassword()
{
    QString sqlStr="";
    QString username = ui->lEdit_user->text().trimmed();
    QString password1 = ui->lEdit_pwd1->text().trimmed();
    QString password2 = ui->lEdit_pwd2->text().trimmed();
    QString captcha ="";
    int nright = ui->cmbBox_right->currentIndex();
    QString sright = ui->cmbBox_right->currentText().trimmed();

    if(password1.length() < 8)
    {
        QMessageBox::information(this,"系统信息","修改失败，密码长度小于4!",QMessageBox::Yes);
        return false;
    }
    if(password2.length() < 8)
        return false;
    if(username.length() < 5)
    {
        QMessageBox::information(this,"系统信息","用户名长度小于5!",QMessageBox::Yes);
        return false;
    }
    if(password1!=password2)
    {
        QMessageBox::information(this,"系统信息","修改失败，密码不一致!",QMessageBox::Yes);
        return false;
    }
     MD5_Util * md5 = new MD5_Util();
    sqlStr = QString("update  `oxe_user` set password = '%1', right1 = %2, rights = '%3' where username = '%4'").arg(md5->md5_encry( password1 ))
            .arg(nright).arg(sright).arg(username);

    delete md5;
    md5 = nullptr;
    Mysql_Util* mu = new Mysql_Util();
    if(mu->exc_sql(sqlStr)>=0)
    {
        delete mu;
        mu = nullptr;
        QMessageBox::information(this,"系统信息","成功修改!",QMessageBox::Yes);
        return true;
    }
    else {
        delete mu;
        mu = nullptr;
        QMessageBox::information(this,"系统信息","修改失败!",QMessageBox::Yes);
        return false;
    }


}


void DlgManUser::on_pBt_ok_clicked()
{
    loadUser();
}


void DlgManUser::on_pBt_add_clicked()
{

   if(newUser())
   {
       loadUser();
   }
   else {
       loadUser();
       QMessageBox::information(this,"系统信息","添加失败!",QMessageBox::Yes);
   }
}


void DlgManUser::on_pBt_delete_clicked()
{
    int nlever = ui->cmbBox_right->currentIndex();
    if (nlever > g_sysuser->nlever )
        return ;

    deleteUser();
    loadUser();
}

void DlgManUser::on_tView1_doubleClicked(const QModelIndex &index)
{
    QAbstractItemModel *Imodel=ui->tView1->model();
    QModelIndex Iindex = Imodel->index(index.row(),1);  //index.row()为算选择的行号。1为所选中行的第一列。。
    //QVariant datatemp=Imodel->data(Iindex);
    QString name=Imodel->data(Iindex).toString();        //name即为所选择行的第一列的值
    ui->lEdit_user->setText(name);
    Iindex = Imodel->index(index.row(),2);  //index.row()为算选择的行号。1为所选中行的第一列。
    ui->cmbBox_right->setCurrentIndex(Imodel->data(Iindex).toInt());



}

void DlgManUser::on_tView1_clicked(const QModelIndex &index)
{
    QAbstractItemModel *Imodel=ui->tView1->model();
    QModelIndex Iindex = Imodel->index(index.row(),1);  //index.row()为算选择的行号。1为所选中行的第一列。。
    //QVariant datatemp=Imodel->data(Iindex);
    QString name=Imodel->data(Iindex).toString();        //name即为所选择行的第一列的值
    ui->lEdit_user->setText(name);
    ui->lEdit_userid->setText(Imodel->index(index.row(),0).data().toString());
    Iindex = Imodel->index(index.row(),2);  //index.row()为算选择的行号。1为所选中行的第一列。
    ui->cmbBox_right->setCurrentIndex(Imodel->data(Iindex).toInt());
}

void DlgManUser::on_pBt_cleartbl_clicked()
{
    QString sqlStr;
    Mysql_Util* mu = new Mysql_Util();

     sqlStr="DROP TABLE IF EXISTS `oxe_user`";
     mu->exc_sql(sqlStr);

    QString username = ui->lEdit_user->text().trimmed();
    sqlStr = "CREATE TABLE `oxe_user`(";
    sqlStr.append("`id` integer PRIMARY KEY autoincrement,");
    sqlStr.append("`username` varchar(50) DEFAULT '',");
    sqlStr.append("`password` varchar(50) DEFAULT '81dc9bdb52d04dc20036dbd8313ed055',");
    sqlStr.append(+"`right1` integer DEFAULT '0',");
    sqlStr.append("`captcha` varchar(50) DEFAULT '' ,");
    sqlStr.append( "`rights` varchar(50) DEFAULT  '');");
    mu->exc_sql(sqlStr);

    sqlStr ="DROP TABLE IF EXISTS `ip_exception`";
    mu->exc_sql(sqlStr);
    sqlStr = "CREATE TABLE `ip_exception` (";
    sqlStr += "`id` integer PRIMARY KEY autoincrement,";
    sqlStr += "`rec_err_ip` varchar(255) DEFAULT NULL,";
    sqlStr += "`err_time` datetime DEFAULT NULL,";
    sqlStr += "`user` varchar(255) DEFAULT NULL);";
    mu->exc_sql(sqlStr);

    //sqlStr = "delete from oxe_user";
    //mu->exc_sql(sqlStr);
    //sqlStr = "delete from ip_exception";
    //mu->exc_sql(sqlStr);

    mu->close_con();

    loadUser();

}

void DlgManUser::on_pBt_changpwd_clicked()
{
    int nlever = ui->cmbBox_right->currentIndex();
    if (nlever > g_sysuser->nlever )
        return ;

    changepassword();
    loadUser();

}

void DlgManUser::on_pBt_right_clicked()
{
    //DlgRightCfg * dlg = new DlgRightCfg(this);
    //dlg->exec();
}
