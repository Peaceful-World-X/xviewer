#include "chconfig.h"
#include "ui_chconfig.h"
#include "para.h"
#include "globalpara.h"
extern QString GetConfigPath();
extern Conv_PARA* GetMap_ConvPara(QString key);

ChConfig::ChConfig(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ChConfig)
{
    ui->setupUi(this);
    this->setWindowIcon(QIcon(":/img/Ltd1"));

    LoadPlotChannel();
    LoadPara(ui->tView1);
    InitButtonStyleSheet(ui->pBtn_Save,new QColor(0, 170, 0));
}

ChConfig::~ChConfig()
{
    delete ui;
}

void ChConfig::LoadPara(QTableView* pView)
{

    QStringList strList;
    strList.push_back("序号");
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

   int nMaxRow = 56;
   model2->setRowCount(nMaxRow);

   QString sid ;
   QStandardItem* item;
   for(int i=0;i<nMaxRow;i++)
   {

       if(i>=50)
           sid = QString().sprintf("故障字%02d",i-50+1);
       else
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
           item =new QStandardItem(chstrPara[i]);
           model2->setItem(i,col,item);
           item->setTextAlignment(Qt::AlignCenter);
       }

       col = 2;
       item = model2->item(i,col);
       if(!item)
       {
           item =new QStandardItem(chstrName[i]);
           model2->setItem(i,col,item);
           item->setTextAlignment(Qt::AlignCenter);
       }

   }

   pView->setModel(model2);
   //pView->setColumnWidth(1,250);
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

void ChConfig::Parste1()
{
    QTableView* pView = ui->tView1;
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

    chstrPara[nrow] = list.at(1);
    chstrName[nrow] = list.at(2);

}

void ChConfig::Delet1()
{
    QTableView* pView = ui->tView1;
    int nrow = pView->currentIndex().row();
    if(nrow<0)
        return;
    chstrPara[nrow] = "";
    chstrName[nrow] = "";

    QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
    QStandardItem* item = model2->item(nrow,1);
   item->setText(chstrName[nrow]);
   item = model2->item(nrow,2);
   item->setText(chstrPara[nrow]);
}

void ChConfig::Save1()
{
   SavePlotChannel();
}

void ChConfig::About1()
{
   QMessageBox::information(this,"系统信息","操作: 参数监控->右侧参数列表->右键菜单->复制");
}

void ChConfig::customContextMenuRequested(QPoint pos)
{
    menuView1->exec(QCursor::pos());//菜单出现位置为鼠标右键点击的位置}
}

void ChConfig::LoadPlotChannel()
{
    QString sfile = GetConfigPath()+"/PlotFaultChannel.ini";
    QSettings settings(sfile, QSettings::IniFormat);

    //Conv_PARA* GetMap_ConvPara(QString key);
    Conv_PARA* para=nullptr;
    for(int i=0;i<56;i++)
    {
        chstrName[i] ="";
        //chstrName[i] =  settings.value(QString("CH/NAME/VName_%1").arg(i),"").toString();
        chstrPara[i] =  settings.value(QString("CH/Para/NetID_%1").arg(i),"").toString();
        para = GetMap_ConvPara(chstrPara[i] );
        if(para)
            chstrName[i] = para->VName;
    }
}

void ChConfig::SavePlotChannel()
{
    QString sfile = GetConfigPath()+"/PlotFaultChannel.ini";
    QSettings settings(sfile,QSettings::IniFormat);

    for(int i=0;i<56;i++)
    {
        //settings.setValue(QString("CH/NAME/VName_%1").arg(i),chstrName[i]);
        settings.setValue(QString("CH/Para/NetID_%1").arg(i),chstrPara[i]);
    }


}


void ChConfig::on_pBtn_Save_clicked()
{
    Save1();
}
