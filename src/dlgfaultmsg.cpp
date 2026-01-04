#include "dlgfaultmsg.h"
#include "ui_dlgfaultmsg.h"

DlgFaultMsg::DlgFaultMsg(QString file, QString source, QString code, QString stime, QStringList list, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DlgFaultMsg)
{
    ui->setupUi(this);
    this->setWindowIcon(QIcon(":/img/Ltd1"));

    LoadPara(ui->tView1,file,source,code,list);
    ui->label_file->setText(file);
    ui->label_source->setText(source);
    ui->label_code->setText(code);
    ui->label_time->setText(stime);
}

DlgFaultMsg::~DlgFaultMsg()
{
    delete ui;
}

void DlgFaultMsg::LoadPara(QTableView* pView, QString file, QString source, QString code, QStringList list)
{

    QStringList strList;
    strList.push_back("ID");
    strList.push_back("描述");
    //strList.push_back("参数名称");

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

   int nMaxRow = list.count();
   model2->setRowCount(nMaxRow);

   QString sid ;
   QStandardItem* item;
   for(int i=0;i<nMaxRow;i++)
   {

       sid = QString().sprintf("%02d",i);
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
           item =new QStandardItem(list.at(i));
           model2->setItem(i,col,item);
           item->setTextAlignment(Qt::AlignCenter);
       }

   }

   pView->setModel(model2);
   //pView->setColumnWidth(1,250);
   pView->repaint();

   pView->setContextMenuPolicy(Qt::CustomContextMenu);
   connect(pView,SIGNAL(customContextMenuRequested(QPoint)),this,SLOT(customContextMenuRequested(QPoint)));

   /*
   menuView1 = new QMenu(pView);
   menuView1->addAction("粘贴", this, SLOT(Parste1()));
   menuView1->addAction("删除", this, SLOT(Delet1()));
   menuView1->addSeparator();
   menuView1->addAction("保存", this, SLOT(Save1()));
   menuView1->addSeparator();
   menuView1->addAction("使用说明", this, SLOT(About1()));
   */

}

