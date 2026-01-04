#include "dlglogin.h"
#include "ui_dlglogin.h"
#include "globalpara.h"

DlgLogin::DlgLogin(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DlgLogin)
{
    ui->setupUi(this);
    this->setWindowIcon(QIcon(":/img/Ltd1"));

    this->setStyleSheet("background-color: rgb(237,246,222);");
    this->setFixedSize(500,300);
    connect(this,&DlgLogin::sin_Operate,g_sysWind,&MainWidget::on_Operate);

    InitButtonStyleSheet(ui->pBtn_login,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_close,new QColor(0, 170, 0));
#if  SUPPER_01
    ui->lEdit_Password->setText("sp@admin");
    ui->lEdit_User->setText("supper01");
#endif

}

DlgLogin::~DlgLogin()
{
    delete ui;
}

int DlgLogin::CheckUser(QString name,QString passwords)
{
    if(name.length()< 5)
    {
        QMessageBox::information(this,"提示信息","用户名长度小于5！",QMessageBox::Yes);
        return -1;
    }
    if(passwords.length()<8)
    {
        QMessageBox::information(this,"提示信息","密码长度小于8！",QMessageBox::Yes);
        return -1;
    }

   qDebug()<<"name: "<<name<<"password:  "<<passwords;

    MD5_Util*md5 = new MD5_Util();
    QString md5_pds = md5->md5_encry(passwords);
    delete md5;
    md5 = nullptr;

    Mysql_Util* mu = new Mysql_Util();
    int nright = mu->check_login(name,md5_pds);
    if(nright<0)
    {
        QMessageBox::information(this,"提示信息","用户名，或者密码错误",QMessageBox::Yes);

        return -1;
    }
    return nright;
}

void DlgLogin::on_pBtn_login_clicked()
{
    QString user1 = ui->lEdit_User->text().trimmed(),password=ui->lEdit_Password->text().trimmed();

    if((user1 == "supper01") && (password =="sp@admin" ))
    {

        emit sin_Operate(g_sysuser->User,"","本机","超级用户登录",ui->lEdit_User->text().trimmed() +" 登录成功.",QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),0);
        g_sysuser->nsupper = 1;
        g_sysuser->nlever = 3;
        g_sysuser->blogin = true;
        g_sysuser->User = "supper";
        emit accept();
        close();
        return ;

    }

    int nright = CheckUser(user1,password);
    g_sysuser->nlever = nright;
    g_sysuser->nsupper = 0;
    //检查是不是超级用户

    if( nright < 0)
    {
        g_sysuser->blogin = true;
        m_ncount ++;
        if(m_ncount>=3)
        {
           close();
           emit reject();
           emit sin_Operate(g_sysuser->User,"","本机", "用户登录",ui->lEdit_User->text().trimmed() +" 登录失败.",QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),0);
           return;
        }
        emit sin_Operate(g_sysuser->User,"","本机", "用户登录",ui->lEdit_User->text().trimmed() +" 密码或用户名错误.",QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),0);
        return ;
    }
    else
    {
        g_sysuser->User = ui->lEdit_User->text().trimmed();
        int n1 = ui->comboBox->currentIndex();
        if(n1<g_sysuser->nlever)
            g_sysuser->nlever = n1;
        g_sysuser->blogin = true;
         emit sin_Operate(g_sysuser->User,"","本机","用户登录",ui->lEdit_User->text().trimmed() +" 登录成功.",QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),0);
         emit accept();
    }
    close();
}
