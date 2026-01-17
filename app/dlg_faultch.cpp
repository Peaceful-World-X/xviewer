#include "dlg_faultch.h"
#include "ui_dlg_faultch.h"
#include "globalpara.h"

extern QString GetConfigPath();
extern Conv_PARA* GetMap_ConvPara(QString key);

Dlg_Faultch::Dlg_Faultch(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dlg_Faultch)
{
    ui->setupUi(this);
    this->setWindowIcon(QIcon(":/img/Ltd1"));

    LoadPlotChannel();
    LoadParaL(ui->tView1);
    LoadParaR(ui->tView2);

    InitButtonStyleSheet(ui->pBtn_Add,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_Delete,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_Save,new QColor(0, 170, 0));
}

Dlg_Faultch::~Dlg_Faultch()
{
    delete ui;
}

void Dlg_Faultch::LoadPlotChannel()
{
    QString sfile = GetConfigPath()+"/PlotFaultChannel.ini";
    QSettings settings(sfile, QSettings::IniFormat);

    Conv_PARA* para;

    for(int i=0;i<50;i++)
    {
        chstrName[i] ="";
        chstrPara[i] =  settings.value(QString("CH/Para/NetID_%1").arg(i),"").toString();
        para = GetMap_ConvPara(chstrPara[i] );
        if(para)
            chstrName[i] = para->VName;

    }

    for(int i=0;i<12;i++)
    {
        para= nullptr;
         Displaychstr[i] = "";
        Displaych[i] =  settings.value(QString("CH/Display/n_%1").arg(i),"-1").toInt();            
        if(Displaych[i] >= 0 && Displaych[i] <= 56)
            para = GetMap_ConvPara(chstrPara[Displaych[i]] );
        if(para)
        {
             Displaychstr[i] = para->VName;
             DisplayPtr[i] = para;
        }
    }

}

void Dlg_Faultch::SavePlotChannel()
{
    QString sfile = GetConfigPath()+"/PlotFaultChannel.ini";
    QSettings settings(sfile,QSettings::IniFormat);

    for(int i=0;i<50;i++)
    {
        //settings.setValue(QString("CH/NAME/VName_%1").arg(i),chstrName[i]);
        settings.setValue(QString("CH/Para/NetID_%1").arg(i),chstrPara[i]);
    }



    for(int i=0;i<12;i++)
    {
        if(Displaychstr[i].trimmed().length()<1)
            Displaych[i] = -1;
        settings.setValue(QString("CH/Display/n_%1").arg(i),QString("%1").arg(Displaych[i]));
        //settings.setValue(QString("CH/Display/str_%1").arg(i),Displaychstr[i]);
    }



}



void Dlg_Faultch::LoadParaL(QTableView* pView)
{

    QStringList strList;
    strList.push_back("序号");
    strList.push_back("参数名称");
    strList.push_back("参数ID");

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

   int nMaxRow = 50;
   model2->setRowCount(nMaxRow);

   QString sid ;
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
           item =new QStandardItem(chstrName[i]);
           model2->setItem(i,col,item);
           item->setTextAlignment(Qt::AlignCenter);
       }

       col = 2;
       item = model2->item(i,col);
       if(!item)
       {
           item =new QStandardItem(chstrPara[i]);
           model2->setItem(i,col,item);
           item->setTextAlignment(Qt::AlignCenter);
       }



   }

   pView->setModel(model2);
   pView->setColumnWidth(0,60);
   pView->setColumnWidth(1,150);
   pView->repaint();

   pView->setContextMenuPolicy(Qt::CustomContextMenu);
   connect(pView,SIGNAL(customContextMenuRequested(QPoint)),this,SLOT(customContextMenuRequested(QPoint)));

   menuView1 = new QMenu(pView);
   menuView1->addAction("粘贴", this, SLOT(Parste1()));
   menuView1->addAction("删除", this, SLOT(Delet1()));
   menuView1->addSeparator();
   menuView1->addAction("保存", this, SLOT(Save1()));
   menuView1->addSeparator();
   menuView1->addAction("使用说明", this, SLOT(About1()));

}



void Dlg_Faultch::LoadParaR(QTableView* pView)
{

    QStringList strList;
    strList.push_back("通道");
    strList.push_back("参数名称");
    strList.push_back("参数ID");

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

   int nMaxRow = 12;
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
           item =new QStandardItem(Displaychstr[i]);
           model2->setItem(i,col,item);
           item->setTextAlignment(Qt::AlignCenter);
       }



       col = 2;
       item = model2->item(i,col);
       if(!item)
       {
           if(Displaych[i]>=0)
               sch = QString().sprintf("%02d",Displaych[i]+1);
           else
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
   connect(pView,SIGNAL(customContextMenuRequested(QPoint)),this,SLOT(customContextMenuRequested(QPoint)));

   menuView1 = new QMenu(pView);
   menuView1->addAction("粘贴", this, SLOT(Parste1()));
   menuView1->addAction("删除", this, SLOT(Delet1()));
   menuView1->addSeparator();
   menuView1->addAction("保存", this, SLOT(Save1()));
   menuView1->addSeparator();
   menuView1->addAction("使用说明", this, SLOT(About1()));

}

void Dlg_Faultch::on_pBtn_Save_clicked()
{
    SavePlotChannel();
}

void Dlg_Faultch::on_tView1_doubleClicked(const QModelIndex &index)
{
    int nRow = index.row();
    if(nRow<0)
        return;
    QStandardItemModel* model =(QStandardItemModel*)ui->tView1->model();
    QString text = model->item(nRow,1)->text().trimmed();
    if(text.length() <0)
        return ;
    ItemInsert(nRow,text);

}

void Dlg_Faultch::on_tView2_doubleClicked(const QModelIndex &index)
{
    int nRow = index.row();
    if(nRow<0)
        return;
    QStandardItemModel* model =(QStandardItemModel*)ui->tView1->model();
    QString text = model->item(nRow,1)->text().trimmed();
    if(text.length() <0)
        return ;
    ItemDelete(nRow,text);

}

void Dlg_Faultch::ItemInsert(int row,QString text)
{
   bool bfind = false;
   int  n1 = -1;
  for(int i=0;i<12;i++)
  {
      if( Displaych[i] == -1)
      {
          n1 = i;
          bfind = true;
          break;
      }

  }
  if(bfind)
  {
      Displaychstr[n1] = text;
      Displaych[n1] = row;
      LoadParaR(ui->tView2);
  }
  else
  {
      n1 = 11;
      Displaychstr[n1] = text;
      Displaych[n1] = row;
      LoadParaR(ui->tView2);

  }
}

void Dlg_Faultch::ItemDelete(int row, QString text)
{
    bool bfind = false;
    int  n1 = -1;
    if(row>=0 && row < 12)
    {
        Displaych[row] = -1;
        Displaychstr[row] = "";
        /*
       for(int i=row;i<11;i++)
       {
            Displaych[i] = Displaych[i+1];
            Displaychstr[i] = Displaychstr[i+1];
       }
       Displaych[11] = -1;
       Displaychstr[11] = "";
      */
    }
   LoadParaR(ui->tView2);

}




void Dlg_Faultch::on_pBtn_Add_clicked()
{
    int nRow = ui->tView1->currentIndex().row();
    if(nRow<0)
        return;
    QStandardItemModel* model =(QStandardItemModel*)ui->tView1->model();
    QString text = model->item(nRow,1)->text().trimmed();
    if(text.length() <0)
        return ;
    ItemInsert(nRow,text);


}

void Dlg_Faultch::on_pBtn_Delete_clicked()
{
    int nRow = ui->tView2->currentIndex().row();
    if(nRow<0)
        return;
    QStandardItemModel* model =(QStandardItemModel*)ui->tView2->model();
    QString text = model->item(nRow,1)->text().trimmed();
    if(text.length() <0)
        return ;
    ItemDelete(nRow,text);
}
