#ifndef MYSQL_UTIL_H
#define MYSQL_UTIL_H
#include <QSqlDatabase>
#include <QSqlQuery>
#include <qsqlerror.h>
#include <QStringList>
#include <QList>
#include <QMessageBox>
#include <QMetaObject>
#include <QTableView>
#include <QStandardItem>
#include <QStandardItemModel>

class Mysql_Util
{
private :

public:
    Mysql_Ustil();
    QSqlDatabase db;
    int get_con();
    QList<QStringList>query_sql(QString sql,int col_size);
    QList<QStringList>query_sql(QString sql);
    int exc_sql(QString sql);
    int close_con();
    int fill_table_view(QString sql,QStandardItemModel* model,int col_size);
    int exc_sqls_with_trans(QStringList sqls);
    static void  success();
    static void  failed();
    static bool  ask_is_delte();
    static void  no_sel_data();
    //static int   Get_Power_with_name_detail(int detail_id,QString user_name);
    int exc_sql2(QString sql);
    int check_login(QString user_name, QString pwd);
};

#endif // MYSQL_UTIL_H
