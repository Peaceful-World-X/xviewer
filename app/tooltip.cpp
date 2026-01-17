#include "tooltip.h"
#include <QLabel>
#include <QHBoxLayout>
#include <QEvent>
#include <QDebug>
#include "para.h"

Tooltip::Tooltip(QWidget *parent)
    : QDialog(parent)
{
    setWindowFlags(Qt::FramelessWindowHint | Qt::Dialog);
    setAttribute(Qt::WA_DeleteOnClose);

    label_ = new QLabel(this);
    QHBoxLayout *mLayout = new QHBoxLayout(this);
    mLayout->addWidget(label_);

    this->installEventFilter(this);

    /*
    QPalette pa;
    pa.setColor(QPalette::WindowText,Qt::blue);
    label_->setPalette(pa);
    */

    //this->setStyleSheet("QWidget { background:  darkseagreen; }");
    this->setStyleSheet("QWidget { background:  beige; }");


}

Tooltip::~Tooltip()
{
}

void Tooltip::setText(const QString &text,int flag)
{
    if(flag)
    {
        QPalette pa;
        pa.setColor(QPalette::WindowText,Qt::black);
        label_->setPalette(pa);
    }
    else
    {
        QPalette pa;
        pa.setColor(QPalette::WindowText,Qt::blue);
        label_->setPalette(pa);
    }
    label_->setText(text);
}

bool Tooltip::eventFilter(QObject *obj, QEvent *e)
{
    if (obj == this){
        if (QEvent::WindowDeactivate == e->type()){
            this->close();
            e->accept();
            return true;
        }
    }
    return QWidget::eventFilter(obj, e);
}

void Tooltip::popup(QPoint pos, const QString &text)
{
    int offset = 50;
    pos.setX(pos.rx() + offset);
    pos.setY(pos.ry() - offset);
    Tooltip *t = new Tooltip();
    t->setText(text,0);
    t->show();
    t->move(pos);

    //Conv_PARA *vpara
}

void Tooltip::popup(QPoint pos, const QString &text,Conv_PARA *vpara)
{
    Tooltip *t = new Tooltip();
    QString str="";
    str = "    "+vpara->VName+":  " + text;
    QString str1="";
    int flag =0;

    if(vpara->VType.toInt() == 0)
    {
        QStringList slist;
        slist.append(vpara->Desc1);
        slist.append(vpara->Desc2);
        slist.append(vpara->Desc3);
        slist.append(vpara->Desc4);
        slist.append(vpara->Desc5);
        slist.append(vpara->Desc6);
        slist.append(vpara->Desc7);
        slist.append(vpara->Desc8);
        slist.append(vpara->Desc9);
        slist.append(vpara->Desc10);
        slist.append(vpara->Desc11);
        slist.append(vpara->Desc12);
        slist.append(vpara->Desc13);
        slist.append(vpara->Desc14);
        slist.append(vpara->Desc15);
        slist.append(vpara->Desc16);


        str+="\n";
        for(int i=0;i<16;i++)
        {
            str+="\n";
            flag = (vpara->nValue >> i) & 0x01;
            if(flag)
                str1 = "[■] "+slist[i];
            else
                str1 = "[□] "+slist[i];

            str+= str1;
        }

    }
    t->setText(str,vpara->VType.toInt());
    t->show();
    t->move(pos);
    //Conv_PARA *vpara
}

