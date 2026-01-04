#include "dlg_syspara.h"
#include "ui_dlg_syspara.h"
#include <QTableView>
#include "para.h"
#include "globalpara.h"

extern QString GetConfigPath();
extern Conv_PARA* GetMap_ConvPara(QString key);
extern void LoadSysPara();

extern QList<Conv_Para_Sys*> g_sysOpate;
extern QList<Conv_Para_Sys*> g_sysPara;
extern QList<Conv_Para_Sys*> g_sysAlarm;
extern QList<Conv_Para_Sys*> g_sysWarn;

Dlg_SysPara::Dlg_SysPara(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dlg_SysPara)
{
    ui->setupUi(this);
    this->setWindowIcon(QIcon(":/img/Ltd1"));


    List1 << QStringLiteral("电网电压 A相") <<QStringLiteral("电网电压 B相") <<QStringLiteral("电网电压 C相")
          << QStringLiteral("电网电流 A相") <<QStringLiteral("电网电流 B相") <<QStringLiteral("电网电流 C相")
               << QStringLiteral("电网频率") << QStringLiteral("直流电压")
               << QStringLiteral("直流电流")<< QStringLiteral("直流功率")
               << QStringLiteral("系统效率")
               << QStringLiteral("交流有功") << QStringLiteral("交流无功")
               << QStringLiteral("功率因数") << QStringLiteral("模块温度")
               << QStringLiteral("柜体温度")<< QStringLiteral("运行状态")
               << QStringLiteral("运行模式");
    List2<<"复位按钮"<<"绿色指示灯"<<"橙色指示灯"<<"红色指示灯"<<"开机"<<"停机"<<"参数固化";
    List2<<"直流预充-状态"<<"直流预充-控制ON"<<"直流预充-控制OFF";
    List2<<"直流主开关-状态"<<"直流主开关-控制ON"<<"直流主开关-控制OFF";
    List2<<"交流预充-状态"<<"交流预充-控制ON"<<"交流预充-控制OFF";
    List2<<"交流主开关-状态"<<"交流主开关-控制ON"<<"交流主开关-控制OFF";
    List2<<"风扇-状态位"<<"风扇-控制ON"<<"风扇-控制OFF";
    List2<<"未定义-状态"<<"未定义-控制ON"<<"未定义-控制OFF";
    //List2<<"主控控制"<<"单机控制"<<"并网控制"<<"运行方式 PQ"<<"运行方式 CV"<<"运行方式 CC"<<"运行方式 VF"<<"运行方式 DP";


    LoadAlarm(ui->tWAlarm);
    LoadWarn(ui->tWWarn);
    LoadPara(ui->tWPara);
    LoadOprate(ui->tWOpra);

    Load1();

    InitButtonStyleSheet(ui->pBtn_Add,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_Save,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_Ok,new QColor(0, 170, 0));}

Dlg_SysPara::~Dlg_SysPara()
{
    delete ui;
}

void Dlg_SysPara::on_pBtn_Save_clicked()
{
    Save1();
}

void Dlg_SysPara::customContextMenuRequested(QPoint pos)
{
    menuView1->exec(QCursor::pos());//菜单出现位置为鼠标右键点击的位置}
}

void Dlg_SysPara::cMenuRequestedOperate(QPoint pos)
{
  menuViewOperate->exec(QCursor::pos());//菜单出现位置为鼠标右键点击的位置}
}

void Dlg_SysPara::cMenuRequestedAlarm(QPoint pos)
{
    menuViewAlarm->exec(QCursor::pos());//菜单出现位置为鼠标右键点击的位置}

}

void Dlg_SysPara::cMenuRequestedWarn(QPoint pos)
{
  menuViewWarn->exec(QCursor::pos());//菜单出现位置为鼠标右键点击的位置}
}

void Dlg_SysPara::cMenuRequestedPara(QPoint pos)
{
  menuViewPara->exec(QCursor::pos());//菜单出现位置为鼠标右键点击的位置}
}

void Dlg_SysPara::Parste1()
{
    QTableView* pView = ui->tWAlarm;
    int nrow = pView->currentIndex().row();
    if(nrow<0)
        return;

    QClipboard *clipboard = QApplication::clipboard();
    QString text = clipboard->text().trimmed();

    QStringList list = text.split(';');
    if(list.count()<3)
        return;
    if(list.at(0) != "5566")
        return;

     QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
     QStandardItem* item = model2->item(nrow,1);
    item->setText(list.at(1));
    item = model2->item(nrow,2);
    item->setText(list.at(2));
}
void Dlg_SysPara::Delet1()
{

}

void Dlg_SysPara::About1()
{

}



void Dlg_SysPara::AddOperate()
{
    QTableView* pView = ui->tWOpra;
    int nrow = pView->currentIndex().row();
    if(nrow<0)
        return;

    QClipboard *clipboard = QApplication::clipboard();
    QString text = clipboard->text().trimmed();

    QStringList list = text.split(';');
    if(list.count()<3)
        return;
    if(list.at(0) != "5566")
        return;

     QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
     QStandardItem* item = model2->item(nrow,2);
    item->setText(list.at(1));
    item = model2->item(nrow,3);
    item->setText(list.at(2));
}

void Dlg_SysPara::ParsteOperate()
{
    QTableView* pView = ui->tWOpra;
    int nrow = pView->currentIndex().row();
    if(nrow<0)
        return;

    QClipboard *clipboard = QApplication::clipboard();
    QString text = clipboard->text().trimmed();

    QStringList list = text.split(';');
    if(list.count()<3)
        return;
    if(list.at(0) != "5566")
        return;

     QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
     QStandardItem* item = model2->item(nrow,2);
    item->setText(list.at(1));
    item = model2->item(nrow,3);
    item->setText(list.at(2));
}

void Dlg_SysPara::DeletOperate()
{

    QTableView* pView = ui->tWOpra;
    int nrow = pView->currentIndex().row();
    if(nrow<0)
        return;

    QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
    QStandardItem* item = model2->item(nrow,2);
   item->setText("");
   item = model2->item(nrow,3);
   item->setText("");
}

void Dlg_SysPara::AddPara()
{
    QTableView* pView = ui->tWPara;

    QClipboard *clipboard = QApplication::clipboard();
    QString text = clipboard->text().trimmed();

    QStringList list = text.split(';');
    if(list.count()<3)
        return;
    if(list.at(0) != "5566")
        return;


    QStandardItemModel* model2 =(QStandardItemModel*)pView->model();

    int nRows = model2->rowCount();
    model2->setRowCount(nRows+1);

    QString sid ;
    QString sch ;
    int i = nRows;
    int col = 0;

    QStandardItem* item = model2->item(i,col);
    sid = QString().sprintf("%02d",nRows+1);

    if(!item)
    {
        item =new QStandardItem(sid);
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
    }

    col = 1;
    item = model2->item(i,col);
    if(!item)
    {
        item =new QStandardItem(list.at(1));
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
    }
    col = 2;
    item = model2->item(i,col);
    if(!item)
    {
        item =new QStandardItem(list.at(2));
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
    }
}

void Dlg_SysPara::ParstePara()
{
    QTableView* pView = ui->tWPara;
    int nrow = pView->currentIndex().row();
    if(nrow<0)
        return;

    QClipboard *clipboard = QApplication::clipboard();
    QString text = clipboard->text().trimmed();

    QStringList list = text.split(';');
    if(list.count()<3)
        return;
    if(list.at(0) != "5566")
        return;

     QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
     QStandardItem* item = model2->item(nrow,2);
    item->setText(list.at(1));
    item = model2->item(nrow,3);
    item->setText(list.at(2));
}

void Dlg_SysPara::DeletPara()
{
    QTableView* pView = ui->tWPara;
    int nrow = pView->currentIndex().row();
    if(nrow<0)
        return;

    QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
    QStandardItem* item = model2->item(nrow,2);
   item->setText("");
   item = model2->item(nrow,3);
   item->setText("");
}

void Dlg_SysPara::AddAlarm()
{
    QTableView* pView = ui->tWAlarm;

    QClipboard *clipboard = QApplication::clipboard();
    QString text = clipboard->text().trimmed();

    QStringList list = text.split(';');
    if(list.count()<3)
        return;
    if(list.at(0) != "5566")
        return;


    QStandardItemModel* model2 =(QStandardItemModel*)pView->model();

    int nRows = model2->rowCount();
    model2->setRowCount(nRows+1);

    QString sid ;
    QString sch ;
    int i = nRows;
    int col = 0;

    QStandardItem* item = model2->item(i,col);
    sid = QString().sprintf("%02d",nRows+1);

    if(!item)
    {
        item =new QStandardItem(sid);
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
    }

    col = 1;
    item = model2->item(i,col);
    if(!item)
    {
        item =new QStandardItem(list.at(1));
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
    }
    col = 2;
    item = model2->item(i,col);
    if(!item)
    {
        item =new QStandardItem(list.at(2));
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
    }
}

void Dlg_SysPara::DeletAlarm()
{
    QTableView* pView = ui->tWAlarm;
    int nrow = pView->currentIndex().row();
    if(nrow<0)
        return;

    QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
    QStandardItem* item = model2->item(nrow,1);
   item->setText("");
   item = model2->item(nrow,2);
   item->setText("");
}

void Dlg_SysPara::ParsteAlarm()
{

    QTableView* pView = ui->tWAlarm;
    int nrow = pView->currentIndex().row();
    if(nrow<0)
        return;

    QClipboard *clipboard = QApplication::clipboard();
    QString text = clipboard->text().trimmed();

    QStringList list = text.split(';');
    if(list.count()<3)
        return;
    if(list.at(0) != "5566")
        return;

     QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
     QStandardItem* item = model2->item(nrow,1);
    item->setText(list.at(1));
    item = model2->item(nrow,2);
    item->setText(list.at(2));
}

void Dlg_SysPara::AddWarn()
{
    QTableView* pView = ui->tWWarn;

    QClipboard *clipboard = QApplication::clipboard();
    QString text = clipboard->text().trimmed();

    QStringList list = text.split(';');
    if(list.count()<3)
        return;
    if(list.at(0) != "5566")
        return;


    QStandardItemModel* model2 =(QStandardItemModel*)pView->model();

    int nRows = model2->rowCount();
    model2->setRowCount(nRows+1);

    QString sid ;
    QString sch ;
    int i = nRows;
    int col = 0;

    QStandardItem* item = model2->item(i,col);
    sid = QString().sprintf("%02d",nRows+1);

    if(!item)
    {
        item =new QStandardItem(sid);
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
    }

    col = 1;
    item = model2->item(i,col);
    if(!item)
    {
        item =new QStandardItem(list.at(1));
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
    }
    col = 2;
    item = model2->item(i,col);
    if(!item)
    {
        item =new QStandardItem(list.at(2));
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
    }

}

void Dlg_SysPara::InsertAlarm(QStringList list)
{
    QTableView* pView = ui->tWAlarm;

    QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
    int nRows = model2->rowCount();
    model2->setRowCount(nRows+1);

    QString sid ;
    QString sch ;
    int i = nRows;
    int col = 0;

    QStandardItem* item = model2->item(i,col);
    sid = QString().sprintf("%02d",nRows+1);

    if(!item)
    {
        item =new QStandardItem(sid);
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
    }

    col = 1;
    item = model2->item(i,col);
    if(!item)
    {
        item =new QStandardItem(list.at(1));
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
    }
    col = 2;
    item = model2->item(i,col);
    if(!item)
    {
        item =new QStandardItem(list.at(2));
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
    }
}

void Dlg_SysPara::InsertPara(QStringList list,int row)
{
    QTableView* pView = ui->tWPara;

    QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
    int nRows = model2->rowCount();
    if(row < nRows)
        ;
    else
        model2->setRowCount(nRows+1);

    QString sid ;
    QString sch ;
    int i = row;
    int col = 0;

    QStandardItem* item;

    col = 2;
    item = model2->item(i,col);
    if(!item)
    {
        item =new QStandardItem(list.at(1));
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
    }
    else
    {
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
        item->setText(list.at(1));
    }

    col = 3;
    item = model2->item(i,col);
    if(!item)
    {
        item =new QStandardItem(list.at(2));
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
    }
    else
    {
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
        item->setText(list.at(2));
    }
}

void Dlg_SysPara::InsertOpera(QStringList list, int row)
{
    QTableView* pView = ui->tWOpra;

    QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
    int nRows = model2->rowCount();
    if(row < nRows)
        ;
    else
        model2->setRowCount(nRows+1);

    QString sid ;
    QString sch ;
    int i = row;
    int col = 0;

    QStandardItem* item;

    col = 2;
    item = model2->item(i,col);
    if(!item)
    {
        item =new QStandardItem(list.at(1));
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
    }
    else
    {
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
        item->setText(list.at(1));
    }

    col = 3;
    item = model2->item(i,col);
    if(!item)
    {
        item =new QStandardItem(list.at(2));
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
    }
    else
    {
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
        item->setText(list.at(2));
    }

    col = 4;
    item = model2->item(i,col);
    if(!item)
    {
        item =new QStandardItem(list.at(4));
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
    }
    else
    {
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
        item->setText(list.at(4));
    }
    col = 5;
    item = model2->item(i,col);
    if(!item)
    {
        item =new QStandardItem(list.at(3));
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
    }
    else
    {
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
        item->setText(list.at(3));
    }
}

void Dlg_SysPara::InsertWarn(QStringList list)
{
    QTableView* pView = ui->tWWarn;

    QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
    int nRows = model2->rowCount();
    model2->setRowCount(nRows+1);

    QString sid ;
    QString sch ;
    int i = nRows;
    int col = 0;

    QStandardItem* item = model2->item(i,col);
    sid = QString().sprintf("%02d",nRows+1);

    if(!item)
    {
        item =new QStandardItem(sid);
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
    }

    col = 1;
    item = model2->item(i,col);
    if(!item)
    {
        item =new QStandardItem(list.at(1));
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
    }
    col = 2;
    item = model2->item(i,col);
    if(!item)
    {
        item =new QStandardItem(list.at(2));
        model2->setItem(i,col,item);
        item->setTextAlignment(Qt::AlignCenter);
    }

}

void Dlg_SysPara::ParsteWarn()
{
    QTableView* pView = ui->tWWarn;
    int nrow = pView->currentIndex().row();
    if(nrow<0)
        return;

    QClipboard *clipboard = QApplication::clipboard();
    QString text = clipboard->text().trimmed();

    QStringList list = text.split(';');
    if(list.count()<3)
        return;
    if(list.at(0) != "5566")
        return;

     QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
     QStandardItem* item = model2->item(nrow,1);
    item->setText(list.at(1));
    item = model2->item(nrow,2);
    item->setText(list.at(2));
}

void Dlg_SysPara::DeletWarn()
{
    QTableView* pView = ui->tWWarn;
    int nrow = pView->currentIndex().row();
    if(nrow<0)
        return;
    //chstrPara[nrow] = "";
    //chstrName[nrow] = "";

    QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
    QStandardItem* item = model2->item(nrow,1);
   item->setText("");
   item = model2->item(nrow,2);
   item->setText("");
}

void Dlg_SysPara::CopyWarn()
{
    QTableView* pView = ui->tWWarn;
    int nrow = pView->currentIndex().row();
    if(nrow<0)
        return;

    QClipboard *clipboard = QApplication::clipboard();
    clipboard->clear();

    QString str = "";
    str = "5566;";
    QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
    QStandardItem* item = model2->item(nrow,1);
    str =str+ item->text().trimmed() + ";";
    item = model2->item(nrow,2);
    str =str+ item->text().trimmed() + ";";
    str  += ";";
    clipboard->setText(str);
}

void Dlg_SysPara::CopyAlarm()
{
    QTableView* pView = ui->tWAlarm;
    int nrow = pView->currentIndex().row();
    if(nrow<0)
        return;

    QClipboard *clipboard = QApplication::clipboard();
    clipboard->clear();

    QString str = "";
    str = "5566;";
    QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
    QStandardItem* item = model2->item(nrow,1);
    str =str+ item->text().trimmed() + ";";
    item = model2->item(nrow,2);
    str =str+ item->text().trimmed() + ";";
    str  += ";";
    clipboard->setText(str);

}

void Dlg_SysPara::CopyOpra()
{
    QTableView* pView = ui->tWOpra;
    int nrow = pView->currentIndex().row();
    if(nrow<0)
        return;

    QClipboard *clipboard = QApplication::clipboard();
    clipboard->clear();

    QString str = "";
    str = "5566;";
    QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
    QStandardItem* item = model2->item(nrow,2);
    str =str+ item->text().trimmed() + ";";
    item = model2->item(nrow,3);
    str =str+ item->text().trimmed() + ";";
    item = model2->item(nrow,4);
    str =str+ item->text().trimmed() + ";";
    clipboard->setText(str);
}

void Dlg_SysPara::CopyPara()
{
    QTableView* pView = ui->tWPara;
    int nrow = pView->currentIndex().row();
    if(nrow<0)
        return;

    QClipboard *clipboard = QApplication::clipboard();
    clipboard->clear();

    QString str = "";
    str = "5566;";
    QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
    QStandardItem* item = model2->item(nrow,2);
    str =str+ item->text().trimmed() + ";";
    item = model2->item(nrow,3);
    str =str+ item->text().trimmed() + ";";
    str  += ";";
    clipboard->setText(str);

}

void Dlg_SysPara::LoadPara(QTableView* pView)
{

    QStringList strList;
    strList.push_back("通道");
    strList.push_back("名称");
    strList.push_back("参数ID");
    strList.push_back("参数名称");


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
    pView->setStyleSheet("selection-background-color:lightblue;"); //设置选中背景色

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


   QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
   if(!model2)
       model2 = new QStandardItemModel();
   else
       model2->clear();

   model2->setColumnCount(strList.count());
   int col = 0;
   for(int i=0;i<strList.count();i++)
   {
      model2->setHeaderData(col++,Qt::Horizontal,strList.at(i));
   }

   int nMaxRow = List1.count();
   model2->setRowCount(nMaxRow);

   QString sid ;
   QString sch ;
   QStandardItem* item;
   for(int i=0;i<nMaxRow;i++)
   {
       sid = QString().sprintf("%02d",i+1);
       col = 0;
       item = model2->item(i,col);
       if(!item)
       {
           item =new QStandardItem(sid);
           model2->setItem(i,col,item);
           item->setTextAlignment(Qt::AlignCenter);
       }

       col = 1;
       item = model2->item(i,col);
       if(!item)
       {
           item =new QStandardItem(List1[i]);
           model2->setItem(i,col,item);
           item->setTextAlignment(Qt::AlignCenter);
       }
       col = 2;
       item = model2->item(i,col);
       if(!item)
       {
           sch = "";
           item =new QStandardItem(sch);
           model2->setItem(i,col,item);
           item->setTextAlignment(Qt::AlignCenter);
       }
       col = 3;
       item = model2->item(i,col);
       if(!item)
       {
           sch = "";
           item =new QStandardItem(sch);
           model2->setItem(i,col,item);
           item->setTextAlignment(Qt::AlignCenter);
       }
   }

   pView->setModel(model2);
   pView->setColumnWidth(0,60);
   pView->setColumnWidth(1,150);
   pView->repaint();

   pView->setContextMenuPolicy(Qt::CustomContextMenu);
   connect(pView,SIGNAL(customContextMenuRequested(QPoint)),this,SLOT(cMenuRequestedPara(QPoint)));



   menuViewPara = new QMenu(pView);
   menuViewPara->addAction("粘贴", this, SLOT(ParstePara()));
   menuViewPara->addAction("复制", this, SLOT(CopyPara()));
   menuViewPara->addAction("删除", this, SLOT(DeletPara()));
   menuViewPara->addSeparator();
   menuViewPara->addAction("保存", this, SLOT(Save1()));
   menuViewPara->addSeparator();
   menuViewPara->addAction("使用说明", this, SLOT(About1()));

}



void Dlg_SysPara::LoadWarn(QTableView* pView)
{

    QStringList strList;
    strList.push_back("通道");
    strList.push_back("参数ID");
    strList.push_back("参数名称");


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
    //pView->horizontalHeader()->setFixedHeight(25); //设置表头的高度


    pView->setStyleSheet("selection-background-color:lightblue;"); //设置选中背景色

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
      //pView->setStyleSheet( "QTableView{background-color: rgb(255, 255, 255);"
      //     "alternate-background-color: rgb(167, 220, 168);}" );



   QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
   if(!model2)
       model2 = new QStandardItemModel();
   else
       model2->clear();

   model2->setColumnCount(strList.count());
   int col = 0;
   for(int i=0;i<strList.count();i++)
   {
      model2->setHeaderData(col++,Qt::Horizontal,strList.at(i));
   }

   int nMaxRow = 0;
   model2->setRowCount(nMaxRow);

   QString sid ;
   QString sch ;
   QStandardItem* item;
   for(int i=0;i<nMaxRow;i++)
   {
       sid = QString().sprintf("%02d",i+1);
       col = 0;
       item = model2->item(i,col);
       if(!item)
       {
           item =new QStandardItem(sid);
           model2->setItem(i,col,item);
           item->setTextAlignment(Qt::AlignCenter);
       }


       col = 1;
       item = model2->item(i,col);
       if(!item)
       {
           item =new QStandardItem("");
           model2->setItem(i,col,item);
           item->setTextAlignment(Qt::AlignCenter);
       }



       col = 2;
       item = model2->item(i,col);
       if(!item)
       {
           /*
           if(Displaych[i]>=0)
               sch = QString().sprintf("%02d",Displaych[i]+1);
           else
               sch ="";
           */
           sch ="";
           item =new QStandardItem(sch);
           model2->setItem(i,col,item);
           item->setTextAlignment(Qt::AlignCenter);
       }
   }

   pView->setModel(model2);
   pView->setColumnWidth(0,60);
   pView->setColumnWidth(1,150);
   pView->repaint();

   pView->setContextMenuPolicy(Qt::CustomContextMenu);
   connect(pView,SIGNAL(customContextMenuRequested(QPoint)),this,SLOT(cMenuRequestedWarn(QPoint)));



   menuViewWarn = new QMenu(pView);
   menuViewWarn->addAction("添加", this, SLOT(AddWarn()));
   menuViewWarn->addAction("粘贴", this, SLOT(ParsteWarn()));
   menuViewWarn->addAction("复制", this, SLOT(CopyWarn()));
   menuViewWarn->addAction("删除", this, SLOT(DeletWarn()));
   menuViewWarn->addSeparator();
   menuViewWarn->addAction("保存", this, SLOT(Save1()));
   menuViewWarn->addSeparator();
   menuViewWarn->addAction("使用说明", this, SLOT(About1()));

}



void Dlg_SysPara::LoadAlarm(QTableView* pView)
{

    QStringList strList;
    strList.push_back("通道");
    strList.push_back("参数ID");
    strList.push_back("参数名称");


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

    pView->setStyleSheet("selection-background-color:lightblue;"); //设置选中背景色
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



   QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
   if(!model2)
       model2 = new QStandardItemModel();
   else
       model2->clear();

   model2->setColumnCount(strList.count());
   int col = 0;
   for(int i=0;i<strList.count();i++)
   {
      model2->setHeaderData(col++,Qt::Horizontal,strList.at(i));
   }

   int nMaxRow = 0;
   model2->setRowCount(nMaxRow);

   QString sid ;
   QString sch ;
   QStandardItem* item;
   for(int i=0;i<nMaxRow;i++)
   {
       sid = QString().sprintf("%02d",i+1);
       col = 0;
       item = model2->item(i,col);
       if(!item)
       {
           item =new QStandardItem(sid);
           model2->setItem(i,col,item);
           item->setTextAlignment(Qt::AlignCenter);
       }     
   }

   pView->setModel(model2);
   pView->setColumnWidth(0,60);
   pView->setColumnWidth(1,150);
   pView->repaint();

   pView->setContextMenuPolicy(Qt::CustomContextMenu);
   connect(pView,SIGNAL(customContextMenuRequested(QPoint)),this,SLOT(cMenuRequestedAlarm(QPoint)));

   menuViewAlarm = new QMenu(pView);
   menuViewAlarm->addAction("添加", this, SLOT(AddAlarm()));
   menuViewAlarm->addAction("粘贴", this, SLOT(ParsteAlarm()));
   menuViewAlarm->addAction("复制", this, SLOT(CopyAlarm()));
   menuViewAlarm->addAction("删除", this, SLOT(DeletAlarm()));
   menuViewAlarm->addSeparator();
   menuViewAlarm->addAction("保存", this, SLOT(Save1()));
   menuViewAlarm->addSeparator();
   menuViewAlarm->addAction("使用说明", this, SLOT(About1()));


}


void Dlg_SysPara::LoadOprate(QTableView* pView)
{

    QStringList strList;
    strList.push_back("通道");
    strList.push_back("名称");
    strList.push_back("参数ID");
    strList.push_back("参数名称");    
    strList.push_back("数值类型");
    strList.push_back("参数值");
    strList.push_back("颜色");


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
    pView->setStyleSheet("selection-background-color:lightblue;"); //设置选中背景色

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


   QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
   if(!model2)
       model2 = new QStandardItemModel();
   else
       model2->clear();

   model2->setColumnCount(strList.count());
   int col = 0;
   for(int i=0;i<strList.count();i++)
   {
      model2->setHeaderData(col++,Qt::Horizontal,strList.at(i));
   }

   int nMaxRow = List2.count();
   model2->setRowCount(nMaxRow);

   QString sid ;
   QString sch ;
   QStandardItem* item;
   for(int i=0;i<nMaxRow;i++)
   {
       sid = QString().sprintf("%02d",i+1);
       col = 0;
       item = model2->item(i,col);
       if(!item)
       {
           item =new QStandardItem(sid);
           model2->setItem(i,col,item);
           item->setTextAlignment(Qt::AlignCenter);
       }

       col = 1;
       item = model2->item(i,col);
       if(!item)
       {
           item =new QStandardItem(List2[i]);
           model2->setItem(i,col,item);
           item->setTextAlignment(Qt::AlignCenter);
       }
       col = 2;
       item = model2->item(i,col);
       if(!item)
       {
           item =new QStandardItem("");
           model2->setItem(i,col,item);
           item->setTextAlignment(Qt::AlignCenter);
       }
       col = 3;
       item = model2->item(i,col);
       if(!item)
       {
           item =new QStandardItem("");
           model2->setItem(i,col,item);
           item->setTextAlignment(Qt::AlignCenter);
       }
       col = 4;
       item = model2->item(i,col);
       if(!item)
       {
           item =new QStandardItem("数值");
           model2->setItem(i,col,item);
           item->setTextAlignment(Qt::AlignCenter);
       }

       col = 5;
       item = model2->item(i,col);
       if(!item)
       {
           item =new QStandardItem("0");
           model2->setItem(i,col,item);
           item->setTextAlignment(Qt::AlignCenter);
       }
       col = 6;
       item = model2->item(i,col);
       if(!item)
       {
           item =new QStandardItem("");
           model2->setItem(i,col,item);
           item->setTextAlignment(Qt::AlignCenter);
       }

       if(i==0)
       {
           item->setText("--");
       }
       else if(i==1)
       {
           item->setText("绿");
       }
       else if(i==2)
       {
           item->setText("橙");
       }
       else if(i==3 )
       {
           item->setText("红");
       }
       else
       {
           item->setText("--");
       }      
   }

   pView->setModel(model2);
   pView->setColumnWidth(0,60);
   pView->setColumnWidth(1,150);
   pView->repaint();

   pView->setContextMenuPolicy(Qt::CustomContextMenu);
   connect(pView,SIGNAL(customContextMenuRequested(QPoint)),this,SLOT(cMenuRequestedOperate(QPoint)));

   menuViewOperate = new QMenu(pView);
   menuViewOperate->addAction("粘贴", this, SLOT(ParsteOperate()));
   menuViewOperate->addAction("复制", this, SLOT(CopyOpra()));
   menuViewOperate->addAction("删除", this, SLOT(DeletOperate()));
   menuViewOperate->addSeparator();
   menuViewOperate->addAction("保存", this, SLOT(Save1()));
   menuViewOperate->addSeparator();
   menuViewOperate->addAction("使用说明", this, SLOT(About1()));

}


void Dlg_SysPara::on_tWOpra_clicked(const QModelIndex &index)
{
    int nrow = index.row();
    if(nrow< 0)
        return;
    QString sch="";

    QTableView* pView = ui->tWOpra;
    QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
    ui->lEdit_tag->setText( model2->item(nrow,2)->text());
    ui->lEdit_val->setText( model2->item(nrow,5)->text());
    ui->cmb_boxType->setCurrentText(model2->item(nrow,4)->text());

}

void Dlg_SysPara::on_pBtn_Add_clicked()
{
    int nrow = ui->tWOpra->currentIndex().row();
    if(nrow< 0)
        return;
    QString sch="";
    QTableView* pView = ui->tWOpra;
    QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
    model2->item(nrow,2)->setText(ui->lEdit_tag->text().trimmed());
    model2->item(nrow,5)->setText(ui->lEdit_val->text().trimmed());
    model2->item(nrow,4)->setText(ui->cmb_boxType->currentText().trimmed());

}

void Dlg_SysPara::Save1()
{
    QString sfile = GetConfigPath()+"/SysInfoPara.ini";
    QSettings settings(sfile,QSettings::IniFormat);

    QStandardItemModel* model =(QStandardItemModel*)ui->tWWarn->model();
    int rows = model->rowCount();
    settings.setValue(QString("Warn/MAX/ROW"),QString("%1").arg(rows));
    for(int i=0;i<rows;i++)
    {
        settings.setValue(QString("Warn/ch/NetID_%1").arg(i),model->item(i,1)->text().trimmed());
    }

    model =(QStandardItemModel*)ui->tWAlarm->model();
    rows = model->rowCount();
    settings.setValue(QString("Alarm/MAX/ROW"),QString("%1").arg(rows));
    for(int i=0;i<rows;i++)
    {
        settings.setValue(QString("Alarm/ch/NetID_%1").arg(i),model->item(i,1)->text().trimmed());
    }
    model =(QStandardItemModel*)ui->tWOpra->model();
    rows = model->rowCount();
    settings.setValue(QString("Opra/MAX/ROW"),QString("%1").arg(rows));
    for(int i=0;i<rows;i++)
    {
        settings.setValue(QString("Opra/ch/NetID_%1").arg(i),model->item(i,2)->text().trimmed());
        settings.setValue(QString("Opra/ch/Value_%1").arg(i),model->item(i,5)->text().trimmed());
        settings.setValue(QString("Opra/ch/sType_%1").arg(i),model->item(i,4)->text().trimmed());
        settings.setValue(QString("Opra/ch/Desc_%1").arg(i),model->item(i,6)->text().trimmed());
    }

    model =(QStandardItemModel*)ui->tWPara->model();
    rows = model->rowCount();
    settings.setValue(QString("Para/MAX/ROW"),QString("%1").arg(rows));
    for(int i=0;i<rows;i++)
    {
        settings.setValue(QString("Para/ch/NetID_%1").arg(i),model->item(i,2)->text().trimmed());
    }

}

void Dlg_SysPara::Load1()
{
    QString sfile = GetConfigPath()+"/SysInfoPara.ini";
    QSettings settings(sfile,QSettings::IniFormat);

    QString key;
    QString Val;
    QString sType;
    Conv_PARA* para;

    QStringList list;
    int rows = settings.value(QString("Warn/MAX/ROW"),"0").toInt();
    for(int i=0;i<rows;i++)
    {
        list.clear();
        key = settings.value(QString("Warn/ch/NetID_%1").arg(i),"").toString();
        para = GetMap_ConvPara(key);
        if(para)
        {
            list.append("5566");
            list.append(key);
            list.append(para->VName);
            InsertWarn(list);
        }
    }

    rows = settings.value(QString("Alarm/MAX/ROW"),"0").toInt();
    for(int i=0;i<rows;i++)
    {
        list.clear();
        key = settings.value(QString("Alarm/ch/NetID_%1").arg(i),"").toString();
        para = GetMap_ConvPara(key);
        if(para)
        {
            list.append("5566");
            list.append(key);
            list.append(para->VName);
            InsertAlarm(list);
        }
    }

    rows = settings.value(QString("Opra/MAX/ROW"),"0").toInt();
    if(rows > List2.count())
        rows = List2.count();

    for(int i=0;i<rows;i++)
    {
        list.clear();
        key = settings.value(QString("Opra/ch/NetID_%1").arg(i),"").toString();
        Val = settings.value(QString("Opra/ch/Value_%1").arg(i),"").toString();        
        sType = settings.value(QString("Opra/ch/sType_%1").arg(i),"").toString();
          para = GetMap_ConvPara(key);
        if(para)
        {
            list.append("5566");
            list.append(key);
            list.append(para->VName);
            list.append(Val);
            list.append(sType);
            InsertOpera(list,i);
        }
    }


    rows = settings.value(QString("Para/MAX/ROW"),"0").toInt();
    for(int i=0;i<rows;i++)
    {
        list.clear();
        key = settings.value(QString("Para/ch/NetID_%1").arg(i),"").toString();
        para = GetMap_ConvPara(key);
        if(para)
        {
            list.append("5566");
            list.append(key);
            list.append(para->VName);
            InsertPara(list,i);
        }
    }

}
