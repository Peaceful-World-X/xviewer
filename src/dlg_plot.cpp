#include "dlg_plot.h"
#include "ui_dlg_plot.h"
#include "globalpara.h"
#include <QColorDialog>

Dlg_Plot::Dlg_Plot(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dlg_Plot)
{
    ui->setupUi(this);
    this->setWindowIcon(QIcon(":/img/Ltd1"));

     InitButtonStyleSheet(ui->pButton_OK,new QColor(0, 170, 0));
}

Dlg_Plot::~Dlg_Plot()
{
    delete ui;
}

void Dlg_Plot::SetButtonColor(QPushButton *button,QColor color)
{
    button->setAutoFillBackground(true);
    button->setStyleSheet(QString("background-color: rgb(%1, %2, %3);").arg(color.red()).arg(color.green()).arg(color.blue()));
}


void Dlg_Plot::SetPara(PLOT_PARA *para)
{
   m_para = *para;   
   //m_para.color.setRgb(para->color.red(),para->color.green(),para->color.blue());
   SetButtonColor(ui->pButton_color,m_para.color);

   ui->lEdit_lv->setText(QString().sprintf("%0.2f",para->lv));
   ui->lEdit_offset->setText(QString().sprintf("%0.2f",para->offset));
}


void Dlg_Plot::on_pButton_color_clicked()
{
    QColorDialog myColorDialog(m_para.color,this);
    myColorDialog.exec() ;
    m_para.color.setRgb(myColorDialog.currentColor().red(),
                        myColorDialog.currentColor().green(),
                        myColorDialog.currentColor().blue());
    SetButtonColor(ui->pButton_color,m_para.color);

}

void Dlg_Plot::on_pButton_OK_clicked()
{
    m_para.lv = ui->lEdit_lv->text().toDouble();
    m_para.offset = ui->lEdit_offset->text().toDouble();
}
