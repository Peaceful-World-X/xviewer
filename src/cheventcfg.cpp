#include "cheventcfg.h"
#include "ui_cheventcfg.h"

#include "globalpara.h"

ChEventCfg::ChEventCfg(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ChEventCfg)
{
    ui->setupUi(this);
    this->setWindowIcon(QIcon(":/img/Ltd1"));

    LoadPara(ui->tView1);

    readEventxml();
    updateView();

    InitButtonStyleSheet(ui->pBtn_Add,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_Alter,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_Delte,new QColor(0, 170, 0));
    InitButtonStyleSheet(ui->pBtn_Save,new QColor(0, 170, 0));
}

ChEventCfg::~ChEventCfg()
{
    delete ui;
}

void ChEventCfg::LoadPara(QTableView* pView)
{

    QStringList strList;
    strList.push_back("序号");
    strList.push_back("事件代码");
    strList.push_back("事件种类");
    strList.push_back("简称");
    strList.push_back("说明");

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
           item =new QStandardItem("");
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

   }

   pView->setModel(model2);
   //pView->setColumnWidth(1,250);
   pView->repaint();

   //pView->setContextMenuPolicy(Qt::CustomContextMenu);

}

int ChEventCfg::LoadAlarmUl()
{

    QString path = GetConfigPath()+"/AlarmUl.xml";

    QDomDocument doc;
    QFile file(path);
    QString error = "";
    int row = 0, column = 0;
    if (!file.open(QIODevice::ReadOnly)) return -2;

    if(!doc.setContent(&file, false, &error, &row, &column)){
        qDebug() << "parse file failed:" << row << "---" << column <<":" <<error;
        file.close();
        return -1;
    }
    file.close();
    QDomElement root = doc.documentElement();
    QDomNode node = root.firstChildElement();

    QString sname;
    while(!node.isNull())
    {
        QDomElement element = node.toElement();
        if (element.tagName() == "Event")
        {
            sname = element.attributeNode("name").value();
            QDomNodeList list = element.childNodes();
            for(int index = 0; index < list.count(); index++)
            {

            }


        }

    }

    /*
    _DEVICECFG *pDev;
    _TABLEDTCFG* Tbl;
    while(!node.isNull())
    {
        QDomElement element = node.toElement();
        if (element.tagName() == "dev")
        {
            sname = element.attributeNode("sdevname").value();
            pDev =  GetDevPtrByName(sname);
            if(!pDev)
            {
                node = node.nextSibling();
                continue;
            }

            QDomNodeList list = element.childNodes();
            for(int index = 0; index < list.count(); index++)
            {
                QDomNode list_node = list.item(index);
                QDomElement list_element = list_node.toElement();
                if (list_element.tagName() == "AlarmUl")
                {
                    QString sindex = list_element.attributeNode("index").value().trimmed();
                    if(sindex=="")
                        continue;
                    int n1  = sindex.toInt();
                    if(n1<0 || n1 > MAX_CTL_PANEL)
                        continue;

                    sname = list_element.attributeNode("sName").value().trimmed();
                    for(int i=0;i<pDev->_listui.count();i++)
                    {
                        if(pDev->_listui.at(i)->sDataName == sname)
                        {

                            Tbl=pDev->_listui.at(i);
                            pDev->_listAlramUL.append(Tbl);
                            Tbl->nEnAlarmLL = list_element.attributeNode("nEnAlarmLL").value().toInt();
                            Tbl->nEnAlarmUp = list_element.attributeNode("nEnAlarmUp").value().toInt();
                            Tbl->fAlarmVLL = list_element.attributeNode("fAlarmVLL").value().toDouble();
                            Tbl->fAlarmVUp = list_element.attributeNode("fAlarmVUp").value().toDouble();
                            Tbl->sAlarmDescUp = list_element.attributeNode("sAlarmDescUp").value();
                            Tbl->sAlarmDescVLL = list_element.attributeNode("sAlarmDescVLL").value();
                            Tbl->sAlarmDesc = list_element.attributeNode("sAlarmDesc").value();
                            Tbl->nAlarmLevel = list_element.attributeNode("nAlarmLevel").value().toInt();
                            Tbl->sAlarmLevel = list_element.attributeNode("sAlarmLevel").value();

                            break;
                        }

                    }

                }
            }
        }
        node = node.nextSibling();
    }*/

    file.close();
    return 0;
}

void ChEventCfg::SaveAlarmUl()
{

    QString path = GetConfigPath()+"/AlarmUl.xml";

    QFile file(path);
    file.open(QIODevice::WriteOnly);
    QXmlStreamWriter xmlstreamwriter(&file);
    xmlstreamwriter.setAutoFormatting(true);
    xmlstreamwriter.writeStartDocument();
    //A01------------------------------------------------------------------------------
    xmlstreamwriter.writeStartElement("device");

    /*
    _DEVICECFG *pDev;
    for(int i=0;i<p_list_dev->count();i++)
    {
        pDev = p_list_dev->at(i);
        xmlstreamwriter.writeStartElement("dev");
        xmlstreamwriter.writeAttribute("sdevname",pDev->sdevname);

        for(int i=0;i<pDev->_listAlramUL.count();i++)
        {
            xmlstreamwriter.writeStartElement("AlarmUl");
            xmlstreamwriter.writeAttribute("index",QString("%1").arg(i));
            xmlstreamwriter.writeAttribute("sName",pDev->_listAlramUL.at(i)->sDataName);
            xmlstreamwriter.writeAttribute("nEnAlarmLL",QString("%1").arg( pDev->_listAlramUL.at(i)->nEnAlarmLL));
            xmlstreamwriter.writeAttribute("nEnAlarmUp",QString("%1").arg( pDev->_listAlramUL.at(i)->nEnAlarmUp));
            xmlstreamwriter.writeAttribute("fAlarmVLL",QString().sprintf("%0.2f", pDev->_listAlramUL.at(i)->fAlarmVLL));
            xmlstreamwriter.writeAttribute("fAlarmVUp",QString().sprintf("%0.2f", pDev->_listAlramUL.at(i)->fAlarmVUp));
            xmlstreamwriter.writeAttribute("sAlarmDescVLL",pDev->_listAlramUL.at(i)->sAlarmDescVLL);
            xmlstreamwriter.writeAttribute("sAlarmDescUp",pDev->_listAlramUL.at(i)->sAlarmDescUp);
            xmlstreamwriter.writeAttribute("sAlarmDesc",pDev->_listAlramUL.at(i)->sAlarmDesc);
            xmlstreamwriter.writeAttribute("nAlarmLevel",QString("%1").arg( pDev->_listAlramUL.at(i)->nAlarmLevel));
            xmlstreamwriter.writeAttribute("sAlarmLevel",pDev->_listAlramUL.at(i)->sAlarmLevel);

            xmlstreamwriter.writeEndElement();
        }

        xmlstreamwriter.writeEndElement();
    }*/
    //A01------------------------------------------------------------------------------
    xmlstreamwriter.writeEndElement();
    xmlstreamwriter.writeEndDocument();
    file.close();
}

void ChEventCfg::updateView()
{

    QTableView* pView = ui->tView1;


    QStandardItemModel* model2 =(QStandardItemModel*)pView->model();

    /*
    if(!model2)
        model2 = new QStandardItemModel();
    else
        model2->clear();
     */

    int nMaxRow = m_Eventlist.count() ;
    model2->setRowCount(nMaxRow);

    EVENT_INFO info;
    QString sid ;
    QStandardItem* item;
    int col =0;
    for(int i=0;i<nMaxRow;i++)
    {
        info = m_Eventlist.at(i);
        col = 0;
        item = model2->item(i,col);
        if(!item)
        {
            item =new QStandardItem("");
            model2->setItem(i,col,item);
            item->setTextAlignment(Qt::AlignCenter);
        }
        item->setText(QString("%1").arg(i+1));

        col = 1;
        item = model2->item(i,col);
        if(!item)
        {
            item =new QStandardItem("");
            model2->setItem(i,col,item);
            item->setTextAlignment(Qt::AlignCenter);
        }
        item->setText(QString("%1").arg(info.index));

        col = 2;
        item = model2->item(i,col);
        if(!item)
        {
            item =new QStandardItem("");
            model2->setItem(i,col,item);
            item->setTextAlignment(Qt::AlignCenter);
        }
        item->setText(info.sType);

        col = 3;
        item = model2->item(i,col);
        if(!item)
        {
            item =new QStandardItem("");
            model2->setItem(i,col,item);
            item->setTextAlignment(Qt::AlignCenter);
        }
        item->setText(info.sname);

        col = 4;
        item = model2->item(i,col);
        if(!item)
        {
            item =new QStandardItem("");
            model2->setItem(i,col,item);
            item->setTextAlignment(Qt::AlignCenter);
        }
        item->setText(info.sDesc);


    }

    pView->setModel(model2);
    //pView->setColumnWidth(1,250);
    pView->repaint();

}

void ChEventCfg::readEventxml()
{

    QString filename= GetConfigPath()+"/EventCfg.xml";
    EVENT_INFO tmpInfo;
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly|QIODevice::Text))
    {
    return;
    }
    //清除缓冲
    m_Eventlist.clear();

    QDomDocument doc;  //xml格式文件
    if (!doc.setContent(&file))
    {
    file.close();
    return;
    }
    file.close();
    QDomElement root = doc.documentElement(); //节点 ALL
    if (!root.isNull())
    {
        QDomNode node_a = root.firstChild(); //节点DATA
        while (!node_a.isNull())
        {
            QDomElement node_all = node_a.toElement(); //QDomnode转成QDomElement
            if (!node_all.isNull())
            {

                /*
                int  index;
                int  type;
                QString sname;
                QString sDesc;
                 */
                tmpInfo.clear(); //清空
                tmpInfo.sname = node_all.attribute("sname","");
                tmpInfo.sDesc = node_all.attribute("sDesc","");
                tmpInfo.index = node_all.attribute("index","0").toInt();
                tmpInfo.type = node_all.attribute("type","0").toInt();
                tmpInfo.sType = node_all.attribute("sType","");


                /*
                QDomElement s_name = node_all.firstChildElement("sname"); //sname

                if (!s_name.isNull())
                {
                    tmpInfo.sname = s_name.text();
                }
                QDomElement n_index = node_all.firstChildElement("index"); //index
                if (!n_index.isNull())
                {
                    tmpInfo.index = n_index.text().toInt();
                }
                QDomElement s_describe = node_all.firstChildElement("sDesc"); //sDesc
                if (!s_describe.isNull())
                {
                    tmpInfo.sDesc = s_describe.text();
                }
                QDomElement n_type = node_all.firstChildElement("type"); //type
                if (!n_type.isNull())
                {
                    tmpInfo.type  = n_type.text().toInt();
                }*/
                m_Eventlist.push_back(tmpInfo);
            }
            node_a = node_a.nextSibling();       //读取下一个DATA节点
        }
    }
}


void ChEventCfg::writeEventxml()
{
    QString filename= GetConfigPath()+"/EventCfg.xml";
    //写入xml
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly|QIODevice::Text|QIODevice::Truncate))
    {
        return;
    }
    QDomDocument doc;
    QDomProcessingInstruction instruction;
    instruction = doc.createProcessingInstruction("xml", "version = \"1.0\" encoding = \"UTF-8\"");
    doc.appendChild(instruction);         //写入文件头

    QDomElement root = doc.createElement("ALL");
    doc.appendChild(root);
    /*
    int  index;
    int  type;
    QString sname;
    QString sDesc;
    */
    int sum = m_Eventlist.size();


    for (int i = 0; i < sum; ++i)
    {
        QDomElement node_data = doc.createElement("DATA");

        //QDomElement node_name = doc.createElement("sname");
        node_data.setAttribute("sname",m_Eventlist[i].sname);
        node_data.setAttribute("type",m_Eventlist[i].type);
        node_data.setAttribute("sDesc",m_Eventlist[i].sDesc);
        node_data.setAttribute("index",m_Eventlist[i].index);
        node_data.setAttribute("sType",m_Eventlist[i].sType);

        //QDomElement node_type = doc.createElement("type");
        //QDomElement node_describe = doc.createElement("sDesc");
        //QDomElement node_index = doc.createElement("index");
        //QDomElement node_stype = doc.createElement("stype");


        //node_name.appendChild(doc.createTextNode(m_Eventlist[i].sname));
        //node_type.appendChild(doc.createTextNode(QString::number(m_Eventlist[i].type)));
        //node_describe.appendChild(doc.createTextNode(m_Eventlist[i].sDesc));
        //node_index.appendChild(doc.createTextNode(QString::number(m_Eventlist[i].index)));
        //node_stype.appendChild(doc.createTextNode(m_Eventlist[i].sType));

        //node_data.appendChild(node_name);
        //node_data.appendChild(node_type);
        //node_data.appendChild(node_describe);
        //node_data.appendChild(node_index);
        //node_data.appendChild(node_stype);

        root.appendChild(node_data);
    }
    QTextStream out(&file);
    doc.save(out, 4);     //写入文件中
    file.close();
}



void ChEventCfg::on_pBtn_Save_clicked()
{

    writeEventxml();

}

void ChEventCfg::on_pBtn_Add_clicked()
{
    EVENT_INFO info;
    info.index = ui->lEdit_index->text().toInt();
    info.type  = ui->cmBoxtype->currentIndex();
    info.sname = ui->lEdit_name->text().trimmed();
    info.sDesc = ui->lEdit_desc->text().trimmed();
    info.sType = ui->cmBoxtype->currentText();
    m_Eventlist.push_back(info);

    updateView();


}

void ChEventCfg::on_pBtn_Alter_clicked()
{
    int row = ui->tView1->currentIndex().row();
    if(row <0)
        return ;

    EVENT_INFO info;
    info.index = ui->lEdit_index->text().toInt();
    info.type  = ui->cmBoxtype->currentIndex();
    info.sname = ui->lEdit_name->text().trimmed();
    info.sDesc = ui->lEdit_desc->text().trimmed();
    info.sType = ui->cmBoxtype->currentText();
    m_Eventlist[row] = info;

    updateView();

}

void ChEventCfg::on_pBtn_Delte_clicked()
{
    int row = ui->tView1->currentIndex().row();
    if(row <0)
        return ;

    EVENT_INFO info;
    info.index = ui->lEdit_index->text().toInt();
    info.type  = ui->cmBoxtype->currentIndex();
    info.sname = ui->lEdit_name->text().trimmed();
    info.sDesc = ui->lEdit_desc->text().trimmed();
    info.sType = ui->cmBoxtype->currentText();
    m_Eventlist.removeAt(row);

    updateView();
}

void ChEventCfg::on_tView1_doubleClicked(const QModelIndex &index)
{
    int row = index.row();
    if(row <0)
        return ;
    if(m_Eventlist.count()<= row)
        return;

    EVENT_INFO infov=m_Eventlist.at(row);
    ui->lEdit_index->setText(QString("%1").arg(infov.index));
    ui->cmBoxtype->setCurrentIndex(infov.type);
    ui->lEdit_name->setText(infov.sname);
    ui->lEdit_desc->setText(infov.sDesc);

}

void ChEventCfg::on_tView1_clicked(const QModelIndex &index)
{
    on_tView1_doubleClicked(index);
}
