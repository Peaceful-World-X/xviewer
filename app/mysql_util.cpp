#include "mysql_util.h"
#include <QMessageBox>
#include <QDateTime>
#include <QException>
#include <QList>
#include <QSettings>
#include <QApplication>
#include <QSqlField>
#include <QMetaMethod>
#include <QSqlRecord>
#include <QMetaType>
#include <QDebug>
#include <QDir>
#include <QMap>

extern QString GetDbPath();


Mysql_Util::Mysql_Ustil()
{

}

void Mysql_Util::success()
{
    QMessageBox::information(0,"系统信息","操作成功");

}
void Mysql_Util::failed()
{
    QMessageBox::information(0,"系统信息","操作失败");
}

/*
 * database test
   if (QSqlDatabase::contains("qt_sql_default_connection"))
    {
        m_database = QSqlDatabase::database("qt_sql_default_connection");
        //Logs("contains: qt_sql_default_connection.");
        Logs("contains: qt_sql_default_connection.",PRINT_LABLE_SQL);

        m_Listlog.append("contains: qt_sql_default_connection.");

    }
    else
    {
        m_database = QSqlDatabase::addDatabase("QSQLITE");
        m_database.setDatabaseName("waste_1.db");
        m_database.setUserName("admin");
        m_database.setPassword("system");
        Logs("new Sql connect..",PRINT_LABLE_SQL);
        m_Listlog.append("new Sql connect..");
    }
 */
int Mysql_Util:: get_con()
{
    if(db.isOpen())
        return 0;

    if (QSqlDatabase::contains("qt_sql_default_connection"))
    {
         db = QSqlDatabase::database("qt_sql_default_connection");

         qDebug()<<"SQL Database:default sql connnect!";
    }
    else
    {
        QDateTime dt;
        QString con_name=dt.currentDateTime().toString("SQL.yyyy-MM-dd hh.mm.ss.zzz");
        db=QSqlDatabase::addDatabase("QSQLITE",con_name);
        QString file = GetDbPath();
        file = file + "/data.db";
        db.setDatabaseName(file);
        qDebug()<<"SQL Database:new sql connnect! filename: "<<file;
    }

    if(db.open())
    {
        return 0;
    }
    else
    {
        return -1;
    }
}

QList<QStringList> Mysql_Util::query_sql(QString sql,int col_size)
{
    int rt =get_con();
    QList<QStringList> list;
    if(rt==0)
    {
        QSqlQuery query(db);
        //     query.
        query.exec(sql);
        qDebug().noquote()<<"SQL:\n\t"+sql;
        QSqlRecord  rec=query.record();
        col_size= rec.count();
        while(query.next())
        {
            QStringList temp;
            for(int i=0;i<col_size;i++)
            {
                QString val=query.value(i).toString();
                temp.append(val);
            }
            list.append(temp);
        }
    }
    close_con();
    return list;
}
QList<QStringList> Mysql_Util::query_sql(QString sql)
{
    int rt =get_con();
    QList<QStringList> list;
    if(rt==0)
    {
        QSqlQuery query(db);
        //     query.
        query.exec(sql);
        qDebug().noquote()<<"SQl:\n"<<sql;
        QSqlRecord  rec=query.record();
        int col_size= rec.count();
        while(query.next())
        {
            //         query.
            QStringList temp;
            for(int i=0;i<col_size;i++)
            {
                QString val=query.value(i).toString();
                temp.append(val);
            }
            list.append(temp);
        }
    }
    close_con();
    return list;
}

bool   Mysql_Util::ask_is_delte()
{
    QMessageBox::StandardButton rt =QMessageBox::information(0,"提示信息","您确认删除此数据",QMessageBox::Yes,QMessageBox::No);
    if(rt==QMessageBox::Yes)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void  Mysql_Util:: no_sel_data()
{
    QMessageBox::information(0,"提示信息","您未选中任何数据");
}
int Mysql_Util::exc_sqls_with_trans(QStringList sqls)
{
    int rt_code=get_con();
    bool is_ok=false;
    if(rt_code==0)
    {
        QSqlQuery query(db)    ;

        try
        {
            query.exec("START TRANSACTION");
            foreach (QString sql,sqls) {
                query.exec(sql);
            }
            query.exec("COMMIT");
            is_ok=true;
        }
        catch(QException e)
        {
            is_ok=false;
            query.exec("ROLLBACK");
        }
    }
    else
    {
        is_ok=false;
    }
    close_con();
    if(is_ok)
    {
        return 0;
    }
    else
    {
        return -1;
    }

}

int Mysql_Util:: exc_sql(QString sql)
{
    qDebug().noquote()<<"SQL:\n\t"+sql;
    int rt_code=get_con();
    //int is_ok=-1;
    bool is_ok=false;
    if(rt_code==0)
    {
        QSqlQuery query(db)    ;

        try
        {
            is_ok=query.exec(sql);
        }
        catch(QException e)
        {
            is_ok=false;
        }
    }
    else
    {
        is_ok=false;
    }
    close_con();
    if(is_ok)
    {
        return 0;
    }
    else
    {
        return -1;
    }
}

int Mysql_Util:: exc_sql2(QString sql)
{
    qDebug().noquote()<<"SQL:\n\t"+sql;
    int rt_code=get_con();
    bool is_ok=false;
    if(rt_code==0)
    {
        QSqlQuery query(db)    ;

        try
        {
            is_ok=query.exec(sql);
        }
        catch(QException e)
        {
            is_ok=false;
        }
    }
    else
    {
        is_ok=false;
    }
    //close_con();
    if(is_ok)
    {
        return 0;
    }
    else
    {
        return -1;
    }
}

int Mysql_Util::check_login(QString user_name, QString pwd)
{

    int n_right=0;
    //oxe_user` (id,username,password,captcha,right1,rights
    QString table_name="oxe_user";
    Mysql_Util* mu = new Mysql_Util();
    QString sql="select username,captcha,right1,rights from "+table_name+" where username='"+user_name+"' and password='"+pwd+"'";

    qDebug()<<sql;
    QList<QStringList>rt_list=mu->query_sql(sql);
    if(rt_list.length()>0)
    {
        n_right = rt_list[0][2].toInt();
    }
    else
    {
        n_right = -1;

    }
    //mu->close_con();
    delete mu;
    mu = nullptr;
    return n_right;
}

int Mysql_Util:: close_con()
{
    if(db.isOpen())
    {
        db.close();
    }
}
int Mysql_Util::fill_table_view(QString sql, QStandardItemModel* model, int col_size)
{
    int rt_code=get_con();
    qDebug().noquote()<<"sql connect:\n\t"+sql;
    bool is_ok=false;
    if(rt_code==0)
    {
        QSqlQuery query(db)    ;
        if(model!=NULL&&model->rowCount()>0)
        {
            model->removeRows(0,model->rowCount());
        }
        try
        {
            is_ok=query.exec(sql);
            int row=0;
            while(query.next())
            {

                for(int i=0;i<col_size;i++)
                {

                    QVariant var = query.value(i);
                    QStandardItem* item =new QStandardItem();
                    if(i < 4)
                        item->setTextAlignment(Qt::AlignCenter);
                    else
                        item->setTextAlignment(Qt::AlignCenter);

                      QString val;
                     bool b = var.canConvert<QDateTime>();
                    if(b)
                        val = var.toDateTime().toString("yyyy-MM-dd hh:mm:ss");
                    if(val.length() < 1)
                         val = query.value(i).toString();

                    item->setText(val);
                    model->setItem(row,i,item);


                }
                row++;
            }
        }
        catch(QException e)
        {
            is_ok=false;
        }
    }
    else
    {
        is_ok=false;
    }
    close_con();
    if(is_ok)
    {
        return 0;
    }
    else
    {
        return -1;
    }

}
