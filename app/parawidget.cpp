#include "parawidget.h"

#include <QSqlDriver>
#include <QSqlRecord>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QApplication>
#include <QMessageBox>
#include <QToolTip>
#include <tooltip.h>
#include <QtXml>
#include <QClipboard>

#include "dlg_paranet.h"
#include "dlg_paras.h"
#include "dlg_write.h"
#include "dlg_writedi.h"
#include "dlg_syspara.h"
#include "globalpara.h"


ParaWidget::ParaWidget(QWidget *parent) : QWidget(parent)
{

    this->setWindowIcon(QIcon(":/img/Ltd1"));
    mysql_ptr = new Mysql_Util();

    main_splitter = new QSplitter();
    main_splitter->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    main_splitter->setOrientation(Qt::Horizontal);
    main_splitter->setHandleWidth(2);

    sub_splitter = new QSplitter();
    sub_splitter->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    sub_splitter->setOrientation(Qt::Vertical);
    sub_splitter->setHandleWidth(2);


    main_splitter->setStyleSheet("QSplitter::handle{background-color: #EEF7DF}");
    left_tree_widget = new QTreeWidget();
    left_tree_widget->setStyle(QStyleFactory::create("windows"));

    left_tree_widget->setColumnCount(1); //设置列数
    left_tree_widget->setHeaderLabel(tr("参数列表")); //设置头的标题
    left_tree_widget->setHeaderHidden(true);

    //Pressed 事件相应左键和右键；itemClicked 只响应鼠标左键单击
    //鼠标右键 弹出菜单
    connect(left_tree_widget, SIGNAL(itemPressed(QTreeWidgetItem*,int)), this, SLOT(treeitemPressedSlot(QTreeWidgetItem*,int)));
    //鼠标左键单击动作
    connect(left_tree_widget,SIGNAL(itemClicked(QTreeWidgetItem*,int)),this,SLOT(treeItemClicked(QTreeWidgetItem*,int)));



    //根节点
    root = new QTreeWidgetItem(left_tree_widget,QStringList(QString("参数列表")));

    icon_root.addPixmap(QPixmap(":/tree/img/root2.png"), QIcon::Selected);
    icon_root.addPixmap(QPixmap(":/img/otian"), QIcon::Normal);
    root->setIcon(0, icon_root);


    icon_sub_net.addPixmap(QPixmap(":/img/read"), QIcon::Selected);
    icon_sub_net.addPixmap(QPixmap(":/img/rm"), QIcon::Normal);

    icon_sub_para.addPixmap(QPixmap(":/mg/read"), QIcon::Selected);
    icon_sub_para.addPixmap(QPixmap(":/img/rm"), QIcon::Normal);

    //子节点
    sub_A= new QTreeWidgetItem(root,QStringList(QString("CONV.A"))); //子节点1
    root->addChild(sub_A); //添加子节点
    sub_A->setIcon(0, icon_sub_net);

    sub_R= new QTreeWidgetItem(root,QStringList(QString("CONV.B"))); //子节点1
    root->addChild(sub_R); //添加子节点
    sub_R->setIcon(0, icon_sub_net);

    sub_C= new QTreeWidgetItem(root,QStringList(QString("CONV.C"))); //子节点1
    root->addChild(sub_C); //添加子节点
    sub_C->setIcon(0, icon_sub_net);

    /*
    left_tree_widget->expandAll(); //结点全部展开
    */
    left_tree_widget->expandItem(root);
    left_tree_widget->setFixedWidth(350);
    main_splitter->addWidget(left_tree_widget);


    right_tableview = new QTableView();
    InitTableView(right_tableview);
    main_splitter->addWidget(right_tableview);
    right_tableview->setContextMenuPolicy(Qt::CustomContextMenu);


    QHBoxLayout *main_layout = new QHBoxLayout();
    main_layout->addWidget(main_splitter);
    main_layout->setSpacing(0);
    main_layout->setContentsMargins(0, 0, 0, 0);

    this->setLayout(main_layout);

   icon_read.addPixmap(QPixmap(":/img/read"));
   icon_write.addPixmap(QPixmap(":/img/write"));
   icon_rw.addPixmap(QPixmap(":/img/rm"));

    LoadNet();

    LoadPara(1,"G");



    actionGroup = new QAction("参数组...", left_tree_widget);   //因为是在QTreeWidget内实现右键，所以以其作为父类
    actionGroup->setIcon(QPixmap(":/tree/root"));
    connect(actionGroup,SIGNAL(triggered()),this,SLOT(ParaGroupSlot()));
    actionItem = new QAction("数据项...", left_tree_widget);   //因为是在QTreeWidget内实现右键，所以以其作为父类
    actionItem->setIcon(QPixmap(":/img/Allsafe"));
    connect(actionItem,SIGNAL(triggered()),this,SLOT(ParaItemSlot()));


    connect(right_tableview, &QTableView::doubleClicked, this, &ParaWidget::onDoubleClicked);

    initMenu();

    connect(&tm,&QTimer::timeout,this,&ParaWidget::RefreshViewValue2);
    tm.setInterval(100);
    tm.start();

    right_tableview->setMouseTracking(true);    
    right_tableview->setFont(QFont("微软雅黑",9));
    left_tree_widget->setFont(QFont("微软雅黑",9));
    connect(right_tableview, SIGNAL(entered(QModelIndex)),this, SLOT(showToolTip(QModelIndex)));

    hideButton();
    RoleChange();
}
void ParaWidget::showToolTip(const QModelIndex &index)
{
    if (!index.isValid())
    {
        qDebug() << "Invalid index";
        return;
    }
    if(index.column()==2)
    {
        //QToolTip::showText(QCursor::pos(), index.data().toString() );
        //QToolTip::showText(QCursor::pos(), index.data().toString() + "\n\ngoto hell");
        //Tooltip::popup(QCursor::pos(), index.data().toString());

        QTableView* pView = right_tableview;
        int nrow = index.row();
        if(nrow<0)
            return;
        if(nrow<m_pconv->listPara.count())
        {
            Conv_PARA *vpara = m_pconv->listPara.at(nrow);
            Tooltip::popup(QCursor::pos(), index.data().toString(),vpara);
        }
    }
}

void ParaWidget::treeItemClicked(QTreeWidgetItem* in1,int in2)
{
    sConvx = "";
    sNets  = "";
    sPara  = "";
    //左键单击
    if(in1->parent())
    {
      if(in1->parent()->text(in2)=="CONV.A")
        {
            QString str = in1->text(in2).left(2);
            LoadPara2(str.toInt(),"A");
            sConvx = "CONV.A";
            sNets = in1->text(in2).trimmed();

            CONVX *pconvx = nullptr;
            int n1=0;
            int n2 = str.toInt();
            for(int i=0;i<g_convx.at(n1)->ConvX.count();i++)
            {
               if(n2==g_convx.at(n1)->ConvX.at(i)->id)
               {
                   pconvx = g_convx.at(n1)->ConvX.at(i);
                   emit SetConvX(pconvx);
                   m_pconv = pconvx;
                   break;
               }
            }

            //connect(para_widget,&ParaWidget::SetConvX,socket_widget,&SocketsWidget::SetConvX);
        }
        else if(in1->parent()->text(in2)=="CONV.B")
        {
            QString str = in1->text(in2).left(2);
            LoadPara(str.toInt(),"B");
            sConvx = "CONV.B";
            sNets = in1->text(in2).trimmed();

            CONVX *pconvx = nullptr;
            int n1=1;
            int n2 = str.toInt();
            for(int i=0;i<g_convx.at(n1)->ConvX.count();i++)
            {
               if(n2==g_convx.at(n1)->ConvX.at(i)->id)
               {
                   pconvx = g_convx.at(n1)->ConvX.at(i);
                   emit SetConvX(pconvx);
                   m_pconv = pconvx;
                   break;
               }
            }
        }
        else if(in1->parent()->text(in2)=="CONV.C")
        {
            QString str = in1->text(in2).left(2);
             LoadPara(str.toInt(),"C");

             sConvx = "CONV.C";
             sNets = in1->text(in2).trimmed();

             CONVX *pconvx = nullptr;
             int n1=2;
             int n2 = str.toInt();
             for(int i=0;i<g_convx.at(n1)->ConvX.count();i++)
             {
                if(n2==g_convx.at(n1)->ConvX.at(i)->id)
                {
                    pconvx = g_convx.at(n1)->ConvX.at(i);
                    emit SetConvX(pconvx);
                    m_pconv = pconvx;
                    break;
                }
             }

        }
    }

    RefreshViewValue2();
}

void ParaWidget::fucSlotTest2(QTreeWidgetItem* in1,int in2)
{

    if(in1->parent())
    {
        QString str;
        if(in1->parent()->text(in2)=="CONV.A")
        {
             if(!tree_select)
                tree_select = new TREE_SELECT();
            tree_select->in1 = in1;
            tree_select->in2 = in2;
            tree_select->snnet = "A";
            tree_select->tree_widget = left_tree_widget;



            Dlg_ParaNet*dlg = new Dlg_ParaNet(this);
            dlg->SetPara(in1,in2,left_tree_widget,"A");
            dlg->exec();

        }
        else if(in1->parent()->text(in2)=="CONV.B")
        {
            if(!tree_select)
                tree_select = new TREE_SELECT();
            tree_select->in1 = in1;
            tree_select->in2 = in2;
            tree_select->snnet = "A";
            tree_select->tree_widget = left_tree_widget;

            Cfg_Net_Widget* dlg =new Cfg_Net_Widget(this);
            dlg->initPara("CONV.B",1,in1->text(2));
            dlg->exec();

        }
        else if(in1->parent()->text(in2)=="CONV.C")
        {
            if(!tree_select)
                tree_select = new TREE_SELECT();
            tree_select->in1 = in1;
            tree_select->in2 = in2;
            tree_select->snnet = "A";
            tree_select->tree_widget = left_tree_widget;

            Cfg_Net_Widget* dlg =new Cfg_Net_Widget(this);
            dlg->show();

        }
    }
}


void ParaWidget::LoadNet()
{

    CONVX* vx=nullptr;
    QString snode;
    SYS_CONVX* convx_a = g_convx.at(0);
    SYS_CONVX* convx_b = g_convx.at(1);
    SYS_CONVX* convx_c = g_convx.at(2);
    for(int i=0;i<convx_a->ConvX.count();i++)
    {
        vx = convx_a->ConvX.at(i);
        snode =QString().sprintf("%02d: ",vx->id) + vx->name;
        QTreeWidgetItem* sub= new QTreeWidgetItem(sub_A,QStringList(snode)); //子节点1
        sub_A->addChild(sub); //添加子节点
        vx->treenode = sub;
        vx->parentnode = sub_A;
        sub->setIcon(0, icon_sub_net);
    }

    for(int i=0;i<convx_b->ConvX.count();i++)
    {
        vx = convx_b->ConvX.at(i);
        snode =QString().sprintf("%02d: ",vx->id) + vx->name;
        QTreeWidgetItem* sub= new QTreeWidgetItem(sub_R,QStringList(snode)); //子节点1
        sub_R->addChild(sub); //添加子节点
        vx->treenode = sub;
        vx->parentnode = sub_R;
        sub->setIcon(0, icon_sub_net);
    }

    for(int i=0;i<convx_c->ConvX.count();i++)
    {
        vx = convx_c->ConvX.at(i);
        snode =QString().sprintf("%02d: ",vx->id) + vx->name;
        QTreeWidgetItem* sub= new QTreeWidgetItem(sub_C,QStringList(snode)); //子节点1
        sub_R->addChild(sub); //添加子节点
        vx->treenode = sub;
        vx->parentnode = sub_C;
        sub->setIcon(0, icon_sub_net);
    }
    return;

    /*
    Mysql_Util* mu = mysql_ptr;
    QString sql = "select NetNo,NetName,Net from NetG order by NetNo ";
    QList<QStringList> list = mu->query_sql(sql);

    qDebug()<<"参数表：";
    int a=0,b=0,c=0;
    for (int i = 0; i < list.size(); ++i)
    {
        QStringList node = list.at(i);
        qDebug() <<node.count()<< ":"<<node.at(0)<<node.at(1)<<node.at(2);

        QString str0 =  node.at(0);
        //int n1 = atoi( str0.toInt());
        QString str =QString().sprintf("%02d: ",str0.toInt())  + node.at(1);
        qDebug()<<"参数表："<<str;

        if(node.at(2)=="A")
        {
            QTreeWidgetItem* sub= new QTreeWidgetItem(sub_G,QStringList(str)); //子节点1
            sub_G->addChild(sub); //添加子节点
            sub->setIcon(0, icon_sub_net);
            //sub->setData(0,0,a++);
        }
        else if(node.at(2)=="B")
        {
            QTreeWidgetItem* sub= new QTreeWidgetItem(sub_R,QStringList(str)); //子节点1
            sub_R->addChild(sub); //添加子节点
            sub->setIcon(0, icon_sub_net);
            //sub->setData(0,0,b++);
        }
        else
        {
            QTreeWidgetItem* sub= new QTreeWidgetItem(sub_A,QStringList(str)); //子节点1
            sub_A->addChild(sub); //添加子节点
            sub->setIcon(0, icon_sub_net);
            //sub->setData(0,0,c++);
        }

    }*/

}

void ParaWidget::InitTableView(QTableView* pView)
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
    pView->setStyleSheet("QTableView { font: 9pt '微软雅黑'; selection-background-color:lightblue;}");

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

}

void ParaWidget::LoadPara2(int nid,QString snet)
{

    SYS_CONVX* convx = nullptr;
    if(snet == "A")
        convx =   g_convx.at(0);
    else if(snet == "B")
        convx =   g_convx.at(1);
    else if(snet == "C")
        convx =   g_convx.at(2);
    else
    {
        convx = nullptr;
        return ;
    }

    CONVX* cvx = nullptr;
    for(int i=0;i<convx->ConvX.count();i++)
    {
        if(nid == convx->ConvX.at(i)->id)
        {
            cvx = convx->ConvX.at(i);
        }
    }
    if(!cvx)
        return;

    QTableView* pView = right_tableview;

    QStringList strList;
    strList.push_back("参数ID");
    strList.push_back("参数名称");
    strList.push_back("当前值");
    strList.push_back("默认值");
    strList.push_back("单位");
    strList.push_back("描述");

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
    //记录条数
    model2->setRowCount(cvx->listShow[g_sysuser->nlever].count());

    QStandardItem* item;
    int nCol = 0;
    QString id;
    QString key;
    Conv_PARA* para;
    for(int i=0;i<cvx->listShow[g_sysuser->nlever].count();i++)
    {

        para = cvx->listShow[g_sysuser->nlever].at(i);
        item = model2->item(i,4);
        key = para->sUUID;
        nCol = 0;
        if(!item)
        {
            int ntype = para->WRState.toInt();
            if(ntype == 0)
                item =new QStandardItem(icon_read,key);
            else if(ntype == 1)
                 item =new QStandardItem(icon_write,key);
            else if(ntype == 2)
                 item =new QStandardItem(icon_rw,key);
            else
                 item =new QStandardItem(icon_read,key);
            item->setData(ntype);
        }
        else
        {
            item =new QStandardItem(icon_read,key);
            item->setData(0);
        }
        model2->setItem(i,nCol,item);
        item->setTextAlignment(Qt::AlignCenter);
        model2->setItem(i,nCol,item);

        //第二列
        nCol = 1;
        item = model2->item(i,nCol);
        if(!item)
        {
            item =new QStandardItem();
            model2->setItem(i,nCol,item);
        }
        item->setText(para->VName);
        item->setTextAlignment(Qt::AlignLeft|Qt::AlignVCenter);

        //第三列 当前值
        nCol = 2;
        item = model2->item(i,nCol);
        if(!item)
        {
            item =new QStandardItem();
            model2->setItem(i,nCol,item);
        }
        item->setText(para->sValue);
        item->setTextAlignment(Qt::AlignCenter);

        nCol = 3;
        item = model2->item(i,nCol);
        if(!item)
        {
            item =new QStandardItem();
            model2->setItem(i,nCol,item);
        }
        item->setText(para->sDefaultValue);
        item->setTextAlignment(Qt::AlignCenter);

        nCol = 4;
        item = model2->item(i,nCol);
        if(!item)
        {
            item =new QStandardItem();
            model2->setItem(i,nCol,item);
        }
        item->setText(para->Unit);
        item->setTextAlignment(Qt::AlignCenter);

        nCol = 5;
        item = model2->item(i,nCol);
        if(!item)
        {
            item =new QStandardItem();
            model2->setItem(i,nCol,item);
        }
        item->setText(para->Desc);
        item->setTextAlignment(Qt::AlignCenter);

    }
    pView->setModel(model2);
    pView->setColumnWidth(0,150);
    pView->setColumnWidth(1,250);
    if(g_sysuser->nlever >=2)
        pView->setColumnHidden(3,false);
    else
        pView->setColumnHidden(3,true);
    RefreshViewValue2();

}

void ParaWidget::LoadPara(int nid,QString snet)
{
    LoadPara2(nid,snet);
    return ;
    //mutex.lock();
    Mysql_Util* mu = mysql_ptr;
    QString sql = "select NetID,VName,VType,Desc,No,Net,Unit,Bit,VTState,LCUP,LCDW,LSUP,LSDW,WRState,nReg,nCMD,RType,NRight,xMin,xMax,Desc1,Desc2,Desc3,Desc4,Desc5,Desc6,Desc7,Desc8,Desc9,Desc10,Desc11,Desc12,Desc13,Desc14,Desc15,Desc16 from NetData ";
    QString sql1 =  QString(" where NetID = %1 and Net = '%2' order by No").arg(nid).arg(snet);
    QString sqlStr = sql + sql1;

    QTableView* pView = right_tableview;

    QStringList strList;
    strList.push_back("参数ID");
    strList.push_back("参数名称");
    strList.push_back("当前值");
    strList.push_back("默认值");
    strList.push_back("单位");
    strList.push_back("描述");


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

   //int n = mu->fill_table_view(sqlStr,model2,model2->columnCount());
   QList<QStringList> list = mu->query_sql(sqlStr);
   model2->setRowCount(list.count());


   QStringList strlist1;
   QStandardItem* item;
   int nCol = 0;


   for(int i=0;i<list.count();i++)
   {
       strlist1 = list.at(i);

       QString id=strlist1.at(4);
       QString key = snet+QString().sprintf("-%02d:%02d",nid,id.toInt());
       Conv_PARA* para = GetMap_ConvPara(key);
       nCol = 0;
       item = model2->item(i,4);
       if(!item)
       {
           if(para)
           {
               int ntype = para->WRState.toInt();
               if(ntype == 0)
                   item =new QStandardItem(icon_read,key);
               else if(ntype == 1)
                    item =new QStandardItem(icon_write,key);
               else if(ntype == 2)
                    item =new QStandardItem(icon_rw,key);
               else
                    item =new QStandardItem(icon_read,key);
               item->setData(ntype);
           }
           else
           {
               item =new QStandardItem(icon_read,key);
               item->setData(0);
           }
           model2->setItem(i,nCol,item);
           item->setTextAlignment(Qt::AlignCenter);
           model2->setItem(i,nCol,item);
       }

       nCol = 1;       
       item = model2->item(i,nCol);
       if(!item)
       {
           item =new QStandardItem();
           model2->setItem(i,nCol,item);
       }
       item->setText(strlist1.at(1));
       item->setTextAlignment(Qt::AlignLeft|Qt::AlignVCenter);

       nCol = 2;
       item = model2->item(i,nCol);
       if(!item)
       {
           item =new QStandardItem();
           model2->setItem(i,nCol,item);
       }
       item->setText("--");
       item->setTextAlignment(Qt::AlignCenter);

       nCol = 3;
       item = model2->item(i,nCol);
       if(!item)
       {
           item =new QStandardItem();
           model2->setItem(i,nCol,item);
       }
       item->setText("--");
       item->setTextAlignment(Qt::AlignCenter);

       nCol = 4;
       item = model2->item(i,nCol);
       if(!item)
       {
           item =new QStandardItem();
           model2->setItem(i,nCol,item);
       }
       item->setText(strlist1.at(6));
       item->setTextAlignment(Qt::AlignCenter);

       nCol = 5;
       item = model2->item(i,nCol);
       if(!item)
       {
           item =new QStandardItem();
           model2->setItem(i,nCol,item);
       }
       item->setText(strlist1.at(3));
       item->setTextAlignment(Qt::AlignCenter);
   }

   pView->setModel(model2);
   pView->setColumnWidth(0,150);
   pView->setColumnWidth(1,250);
   if(g_sysuser->nlever >=2)
       pView->setColumnHidden(3,false);
   else
       pView->setColumnHidden(3,true);
   RefreshViewValue2();
   //mutex.unlock();

}

void ParaWidget::RefreshViewValue2()
{
    QTableView* pView = right_tableview;
    QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
    if(!model2)
        return;

    if(!m_pconv)
        return;

    int n1 = model2->rowCount();
    int n2 = m_pconv->listShow[g_sysuser->nlever].count();
    if(n1<n2)
        n2=n1;
    n1=0;
    QStandardItem* item;
    while (n1<n2) {
        int nCol = 2;
        item = model2->item(n1,nCol);
        item->setText(m_pconv->listShow[g_sysuser->nlever].at(n1)->sValue);
        nCol=3;
        item = model2->item(n1,nCol);
        item->setText(m_pconv->listShow[g_sysuser->nlever].at(n1)->sDefaultValue);
        if(m_pconv->listShow[g_sysuser->nlever].at(n1)->sDefaultValue != "--")
        {
            if(m_pconv->listShow[g_sysuser->nlever].at(n1)->sValue != m_pconv->listShow[g_sysuser->nlever].at(n1)->sDefaultValue)
            {
                item->setBackground(QBrush(QColor(255, 170, 250)));
            }
            else
            {
                item->setBackground(model2->item(n1,2)->background());
            }
        }
        n1++;
    }
    right_tableview->setModel(model2);
}

void ParaWidget::RefreshViewValue()
{
    QTableView* pView = right_tableview;
    QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
    if(!model2)
        return;

    if(!m_pconv)
        return;

    int n1 = model2->rowCount();
    int n2 = m_pconv->listPara.count();
    if(n1<n2)
        n2=n1;
    n1=0;
    QStandardItem* item;
    while (n1<n2) {
        int nCol = 2;
        item = model2->item(n1,nCol);
        item->setText(m_pconv->listPara.at(n1)->sValue);
        nCol=3;
        item = model2->item(n1,nCol);
        item->setText(m_pconv->listPara.at(n1)->sDefaultValue);
        if(m_pconv->listPara.at(n1)->sDefaultValue != "--")
        {
            if(m_pconv->listPara.at(n1)->sValue != m_pconv->listPara.at(n1)->sDefaultValue)
            {
                item->setBackground(QBrush(QColor(255, 170, 250)));
            }
            else
            {
                item->setBackground(model2->item(n1,2)->background());
            }
        }
        n1++;
    }
    right_tableview->setModel(model2);
}

//树型控件 单机触发
void ParaWidget::treeitemPressedSlot(QTreeWidgetItem * in1, int column)
{
    //不是鼠标右键 返回
    if(qApp->mouseButtons() != Qt::RightButton)
        return;
    //根节点
    if(in1 == root)
        return;

    int RoleIoTagPermit();

    if(CFG_PERMIT_ZERO == RoleIoTagPermit())
        return ;
    //一级树节点
    if(in1 == sub_A)
    {
    }
    else if(in1 == sub_R)
    {
    }
    else if(in1 == sub_C)
    {
    }

    //二级树节点


    //如果是根节点
    if(in1->parent()==nullptr)
        return;


    if(in1->parent() == sub_A)
    {

    }
    else if(in1->parent() == sub_R)
    {

    }
    else if(in1->parent() == sub_C)
    {

    }


    if(in1->text(column)=="CONV.A")
    {
        if(!tree_select)
            tree_select = new TREE_SELECT();
        tree_select->in1 = nullptr;
        tree_select->in1Parent = in1;
        tree_select->in2 = column;
        tree_select->snnet = "A";
        tree_select->tree_widget = left_tree_widget;
        RightMenu(1);
        return;
    }

    if(in1->text(column)=="CONV.B")
    {

        if(!tree_select)
            tree_select = new TREE_SELECT();
        tree_select->in1 = nullptr;
        tree_select->in1Parent = in1;
        tree_select->in2 = column;
        tree_select->snnet = "B";
        tree_select->tree_widget = left_tree_widget;
         RightMenu(1);
        return;
    }

    if(in1->text(column)=="CONV.C")
    {
        if(!tree_select)
            tree_select = new TREE_SELECT();
        tree_select->in1 = nullptr;
        tree_select->in1Parent = in1;
        tree_select->in2 = column;
        tree_select->snnet = "C";
        tree_select->tree_widget = left_tree_widget;
        RightMenu(1);
        return;
    }
    if(in1->parent()==nullptr)
        return;

    if(in1->parent()->text(column)=="CONV.A")
    {
        if(!tree_select)
            tree_select = new TREE_SELECT();
        tree_select->in1 = in1;
        tree_select->in1Parent = in1->parent();
        tree_select->in2 = column;
        tree_select->snnet = "A";
        tree_select->tree_widget = left_tree_widget;
        RightMenu(2);
    }
    else if(in1->parent()->text(column)=="CONV.B")
    {
        if(!tree_select)
            tree_select = new TREE_SELECT();
        tree_select->in1 = in1;
        tree_select->in1Parent = in1->parent();
        tree_select->in2 = column;
        tree_select->snnet = "B";
        tree_select->tree_widget = left_tree_widget;
        RightMenu(2);
    }
    else if(in1->parent()->text(column)=="CONV.C")
    {
        if(!tree_select)
            tree_select = new TREE_SELECT();
        tree_select->in1 = in1;
        tree_select->in1Parent = in1->parent();
        tree_select->in2 = column;
        tree_select->snnet = "C";
        tree_select->tree_widget = left_tree_widget;
        RightMenu(2);
    }

}

void ParaWidget::RightMenu(int n)
{
    QMenu*menu = new QMenu(left_tree_widget);
    {
        if(!RoleIoTagPermit())
            return;
        menu->addAction(actionGroup);
        menu->addAction(actionItem);
        menu->exec(QCursor::pos());   //菜单弹出位置为鼠标点击位置
    }
}



void ParaWidget::ParaGroupSlot()
{

    Dlg_ParaNet*dlg = new Dlg_ParaNet(this);
    connect(dlg,&Dlg_ParaNet::AddConvx,this,&ParaWidget::AddConvx);
    connect(dlg,&Dlg_ParaNet::delteConvx,this,&ParaWidget::delteConvx);
    connect(dlg,&Dlg_ParaNet::ModifyConvx,this,&ParaWidget::ModifyConvx);
    dlg->SetPara(tree_select);
    dlg->exec();

}

void ParaWidget::ParaItemSlot()
{

    Dlg_paras* dlg = new Dlg_paras(this);
    //消息处理
    connect(dlg,&Dlg_paras::msgParaChange,this,&ParaWidget::fucParaChange);
    dlg->exec();

}

void ParaWidget :: onDoubleClicked(const QModelIndex &index)
{

    if(!RoleWritePermit())
        return;

    QTableView* pView = right_tableview;
    int nrow = pView->currentIndex().row();
    if(m_pconv)
    {
        if(nrow<0)
            return;

        if(nrow<m_pconv->listPara.count())
        {
            Conv_PARA *vpara = m_pconv->listPara.at(nrow);
            if(vpara->VType.toInt() == 0)
            {
                Dlg_WriteDi*dlg = new Dlg_WriteDi(this);
                dlg->SetPara(vpara);
                QObject::connect(dlg,&Dlg_WriteDi::SetParaValue,g_socket,&SocketsWidget::SetParaValue);
                dlg->exec();
            }
            else
            {
                Dlg_Write*dlg = new Dlg_Write(this);
                dlg->SetPara(vpara);
                QObject::connect(dlg,&Dlg_Write::SetParaValue,g_socket,&SocketsWidget::SetParaValue);
                dlg->exec();
            }

        }
    }

}


void ParaWidget ::initMenu()
{

    tableviewMenue = new QMenu(right_tableview);

    //tableviewMenue->setAttribute(Qt::WA_DeleteOnClose);
    QString  str ="QMenu{font: 10pt '微软雅黑';background:rgba(227,248,198,1); border:none;}\
    QMenu::item{padding:3px 32px; color:rgba(51,51,51,1);font-size:12px; }\
    QMenu::item:hover{ background-color:#409CE1;}\
    QMenu::item:selected{background-color:#409CE1;}";


        pWriteAction = new QAction("写操作");
        tableviewMenue->addAction(pWriteAction);
        connect(pWriteAction,SIGNAL(triggered()),this,SLOT(WriteAction_triggered()));
        tableviewMenue->addSeparator();

        plot1 = tableviewMenue->addAction("添加曲线1",this,SLOT(addPlot1()));
        plot2 = tableviewMenue->addAction("添加曲线2",this,SLOT(addPlot1()));
        plot3 = tableviewMenue->addAction("添加曲线3",this,SLOT(addPlot1()));
        plot4= tableviewMenue->addAction("添加曲线4",this,SLOT(addPlot1()));
        plot5 = tableviewMenue->addAction("添加曲线5",this,SLOT(addPlot1()));
        plot6 = tableviewMenue->addAction("添加曲线6",this,SLOT(addPlot1()));
        plot7 = tableviewMenue->addAction("添加曲线7",this,SLOT(addPlot1()));
        plot8 = tableviewMenue->addAction("添加曲线8",this,SLOT(addPlot1()));
        plot9 = tableviewMenue->addAction("添加曲线9",this,SLOT(addPlot1()));
        plot10 = tableviewMenue->addAction("添加曲线10",this,SLOT(addPlot1()));
        plot11 = tableviewMenue->addAction("添加曲线11",this,SLOT(addPlot1()));
        plot12 = tableviewMenue->addAction("添加曲线12",this,SLOT(addPlot1()));
        tableviewMenue->addSeparator();
        plot1->setData(1);
        plot2->setData(2);
        plot3->setData(3);
        plot4->setData(4);
        plot5->setData(5);
        plot6->setData(6);
        plot7->setData(7);
        plot8->setData(8);
        plot9->setData(9);
        plot10->setData(10);
        plot11->setData(11);
        plot12->setData(12);

        tableviewMenue->addSeparator();
        pcfgAction = tableviewMenue->addAction("添加 [数据项]",this,SLOT(CfgAction_triggered()));
        pActWatch = tableviewMenue->addAction("添加 [监视参数]",this,SLOT(addActWatch()));
        pActFloatWin = tableviewMenue->addAction("添加 [浮动参数]",this,SLOT(addActFloatWin()));
        tableviewMenue->addSeparator();
        pActSys   = tableviewMenue->addAction("系统参数 ...",this,SLOT(addActSys()));
        pActDebug = tableviewMenue->addAction("调试参数 ...",this,SLOT(addActDebug()));
        pActWatch->setVisible(false);

        tableviewMenue->addSeparator();
        pActDefault = tableviewMenue->addAction("设为默认值",this,SLOT(addActDefault()));
        tableviewMenue->addSeparator();

        pcopy = tableviewMenue->addAction("复  制", this, SLOT(CopytoClipboard()));
        tableviewMenue->setStyleSheet(str);

        connect(right_tableview,SIGNAL(customContextMenuRequested(QPoint)),this,SLOT(on_tableView_customContextMenuRequested(QPoint)));
}

void ParaWidget::hideButton()
{
    bool enable = false;
    pActSys->setVisible(enable);
    pActDebug->setVisible(enable);
    pActWatch->setVisible(enable);
    pActFloatWin->setVisible(enable);
    pcfgAction->setVisible(enable);
    pcopy->setVisible(enable);
}

void ParaWidget::RoleChange(bool enable)
{
    //普通用户和高级用户 显示部分树型列表 研发和超级用户显示所有的列表
    CONVX* convx;
    for(int i=0;i<g_convx.count();i++)
    {
        for(int j=0;j<g_convx.at(i)->ConvX.count();j++)
        {
            convx = g_convx.at(i)->ConvX.at(j);
            if((g_sysuser->nlever == 0 ) || g_sysuser->nlever == 1)
            {
                if(convx->listShow[g_sysuser->nlever].count() > 0)
                    convx->treenode->setHidden(false);
                else
                    convx->treenode->setHidden(true);
            }
            else
                convx->treenode->setHidden(false);

        }

    }
    left_tree_widget->repaint();
}


void ParaWidget::SetActions(Conv_PARA* para,QAction *plot1,int n)
{
    if(!para)
        plot1->setText(QString("添加 [曲线%1]").arg(n));
    else
        plot1->setText(QString("曲线%1-[%2]").arg(n).arg(para->VName));

}

void ParaWidget::on_tableView_customContextMenuRequested(QPoint pos)
{
    int n=1;
    SetActions(g_plot_para[n-1],plot1,n);
    n++;
    SetActions(g_plot_para[n-1],plot2,n);
    n++;
    SetActions(g_plot_para[n-1],plot3,n);
    n++;
    SetActions(g_plot_para[n-1],plot4,n);
    n++;
    SetActions(g_plot_para[n-1],plot5,n);
    n++;
    SetActions(g_plot_para[n-1],plot6,n);
    n++;
    SetActions(g_plot_para[n-1],plot7,n);
    n++;
    SetActions(g_plot_para[n-1],plot8,n);
    n++;
    SetActions(g_plot_para[n-1],plot9,n);
    n++;
    SetActions(g_plot_para[n-1],plot10,n);
    n++;
    SetActions(g_plot_para[n-1],plot11,n);
    n++;
    SetActions(g_plot_para[n-1],plot12,n);

    QModelIndex index = right_tableview->indexAt(pos);

    if(index.isValid())
    {
        if(RoleConfigPermit())
        {

            pActSys->setVisible(true);
            pActDebug->setVisible(false);
            pActWatch->setVisible(false);
            pActFloatWin->setVisible(true);
            pcopy->setVisible(true);


        }
        else
        {
            pActSys->setVisible(false);
            pActDebug->setVisible(false);
            pActWatch->setVisible(false);
            pActFloatWin->setVisible(false);            
            pcopy->setVisible(false);
        }
        if(RoleWritePermit())
        {
            pWriteAction->setVisible(true);
        }
        else
        {
             pWriteAction->setVisible(false);
        }
        if(RoleIoTagPermit())
        {
            pcfgAction->setVisible(true);
        }
        else
        {
            pcfgAction->setVisible(false);
        }
        //参数配置权限
        tableviewMenue->exec(QCursor::pos());//菜单出现位置为鼠标右键点击的位置
    }
    else
    {
    }

}

void ParaWidget::WriteAction_triggered()
{
    QTableView* pView = right_tableview;
    int nrow = pView->currentIndex().row();
    if(m_pconv)
    {
        if(nrow<0)
            return;

        if(nrow<m_pconv->listPara.count())
        {
            Conv_PARA *vpara = m_pconv->listPara.at(nrow);
            if(vpara->VType.toInt() == 0)
            {
                Dlg_WriteDi*dlg = new Dlg_WriteDi(this);                
                dlg->SetPara(vpara);
                QObject::connect(dlg,&Dlg_WriteDi::SetParaValue,g_socket,&SocketsWidget::SetParaValue);
                dlg->exec();
            }
            else
            {
                Dlg_Write*dlg = new Dlg_Write(this);
                dlg->SetPara(vpara);
                QObject::connect(dlg,&Dlg_Write::SetParaValue,g_socket,&SocketsWidget::SetParaValue);
                dlg->exec();
            }

        }
    }
}

void ParaWidget::CfgAction_triggered()
{

    /*
    QTableView* pView = right_tableview;
    QAbstractItemModel *model = pView->model();
    QModelIndex index0 = model->index(index.row(),0);//选中行第一列的内容
    QVariant data = model->data(index0);

    Dlg_paras* dlg = new Dlg_paras(this);
    //消息处理
    connect(dlg,&Dlg_paras::msgParaChange,this,&ParaWidget::fucParaChange);

    int index2 = index.row();
    sPara = data.toString();
    dlg->SetPara(sConvx,sNets,sPara,index.row(),index2);
    dlg->exec();
    */

    QTableView* pView = right_tableview;
    QModelIndex index = pView->currentIndex();//选中行第一列的内容
    QVariant data = index.data();
    int nrow = pView->currentIndex().row();
    Dlg_paras* dlg = new Dlg_paras(this);
    //消息处理
    connect(dlg,&Dlg_paras::msgParaChange,this,&ParaWidget::fucParaChange);

    int index2 = index.row();
    sPara = data.toString();
    dlg->SetPara(sConvx,sNets,sPara,index.row(),index2);
    dlg->exec();
}




void ParaWidget::addPlot1()
{
    QAction *action1 = (QAction*)sender();

    /*
    int n1 = action1->data().toInt();
    QMessageBox::information(NULL, "Title->" +QString("%1").arg(n1),
                             "Content: "+QString("%1").arg(action1->text()),
                             QMessageBox::Yes | QMessageBox::No, QMessageBox::Yes);
                             */
    QTableView* pView = right_tableview;
    int nrow = pView->currentIndex().row();
    if(m_pconv)
    {
        if(nrow<0)
            return;

        if(nrow<m_pconv->listPara.count())
        {
            Conv_PARA *vpara = m_pconv->listPara.at(nrow);
            int n1 = action1->data().toInt();
            g_plot_para[n1-1]=vpara;
            emit setWavePlot(vpara,n1);

        }
    }
}

void ParaWidget::CopytoClipboard ()
{
    QAction *action1 = (QAction*)sender();

    //QClipboard
    QTableView* pView = right_tableview;
    int nrow = pView->currentIndex().row();
    if(m_pconv)
    {
        if(nrow<0)
            return;

        if(nrow<m_pconv->listPara.count())
        {

            QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
            QStandardItem* item;
            QString text;

            item = model2->item(nrow,0);
            if(!item)
                return;
            text = item->text();

            item = model2->item(nrow,1);
            if(!item)
                return;
            text ="5566;"+text +  ";"+ item->text();
            QClipboard *clipboard = QApplication::clipboard();
            clipboard->setText(text);

        }
    }
}

void ParaWidget::addActSys()
{
    Dlg_SysPara* dlg = new Dlg_SysPara(this);
    dlg->show();

    /*
    QTableView* pView = right_tableview;
    int nrow = pView->currentIndex().row();
    if(m_pconv)
    {
        if(nrow<0)
            return;

        if(nrow<m_pconv->listPara.count())
        {
            Conv_PARA *vpara = m_pconv->listPara.at(nrow);
            bool bfind = false;
            Conv_PARA *vpara2;
            for(int i=0;i<g_sysSpy.count();i++)
            {
                vpara2 = g_sysSpy.at(i);
                if(vpara2 == vpara)
                {
                    bfind = true;
                }
            }
            if(!bfind)
                g_sysSpy.push_back(vpara);

        }
    }*/

}

void ParaWidget::addActDebug()
{

    QTableView* pView = right_tableview;
    int nrow = pView->currentIndex().row();
    if(m_pconv)
    {
        if(nrow<0)
            return;

        if(nrow<m_pconv->listPara.count())
        {
            Conv_PARA *vpara = m_pconv->listPara.at(nrow);
            bool bfind = false;
            Conv_PARA *vpara2;
            for(int i=0;i<g_sysDebug.count();i++)
            {
                vpara2 = g_sysDebug.at(i);
                if(vpara2 == vpara)
                {
                    bfind = true;
                }
            }
            if(!bfind)
                g_sysDebug.push_back(vpara);

        }
    }
}

void ParaWidget::addActFloatWin()
{
    QTableView* pView = right_tableview;
    int nrow = pView->currentIndex().row();
    if(m_pconv)
    {
        if(nrow<0)
            return;

        if(nrow<m_pconv->listPara.count())
        {
            Conv_PARA *vpara = m_pconv->listPara.at(nrow);
            emit setFloatWin(vpara,0);
        }
    }
}

void ParaWidget::addActWatch()
{
    QTableView* pView = right_tableview;
    int nrow = pView->currentIndex().row();
    if(m_pconv)
    {
        if(nrow<0)
            return;

        if(nrow<m_pconv->listPara.count())
        {
            Conv_PARA *vpara = m_pconv->listPara.at(nrow);
            bool bfind = false;
            Conv_PARA *vpara2;
            for(int i=0;i<g_sysWatch.count();i++)
            {
                vpara2 = g_sysWatch.at(i);
                if(vpara2 == vpara)
                {
                    bfind = true;
                }
            }
            if(!bfind)
                g_sysWatch.push_back(vpara);

        }
    }
}

//addActDefault
void ParaWidget::addActDefault()
{
    QTableView* pView = right_tableview;
    int nrow = pView->currentIndex().row();
    QStandardItemModel* model2 =(QStandardItemModel*)pView->model();
    if(m_pconv)
    {
        if(nrow<0)
            return;
        QStandardItem* item;
        QString text;

        item = model2->item(nrow,2);
        if(!item)
            return;
        text = item->text();
        model2->item(nrow,3)->setText(text);
        pView->setModel(model2);
        if(nrow<m_pconv->listPara.count())
        {
            Conv_PARA *vpara = m_pconv->listPara.at(nrow);
            vpara->sDefaultValue = text;
            SaveDefaultConvx(vpara);
        }
    }
}


void ParaWidget::fucParaChange(int l1, int l2, int l3, QString str1,QString str2,QString str3)
{
    int n2 = 1;

    if(str2.length()>2)
        n2 = str2.left(2).toInt();

    switch (l1) {
    case 0:
        LoadPara(n2,"A");
        break;
    case 1:
        LoadPara(n2,"B");
        break;
    case 2:
        LoadPara(n2,"C");
        break;
    default:
        break;
    }

}

void ParaWidget::AddConvx(int id, QString snet)
{

}

void ParaWidget::delteConvx(int id, QString snet)
{

}

void ParaWidget::ModifyConvx(int id, QString snet)
{

}

