#include "dlg_win3.h"
#include "ui_dlg_win3.h"
#include "globalpara.h"

#include <QDir>
#include <QDebug>


Dlg_Win3::Dlg_Win3(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dlg_Win3)
{
    ui->setupUi(this);
    this->setWindowIcon(QIcon(":/img/Ltd1"));
    LoadComux();
    InitButtonStyleSheet(ui->pBtn_ok,new QColor(0, 170, 0));

}

Dlg_Win3::~Dlg_Win3()
{
    delete ui;
}


void Dlg_Win3::LoadComux()
{
    QStringList fileList;
    QStringList filel2;
    QString dirPath;
    dirPath = GetAppPath() + g_sDIR_1 + "/";

    QDir dir(dirPath);

    QFileInfoList fileInfoList = dir.entryInfoList(QDir::Files | QDir::NoDotAndDotDot | QDir::Dirs);
    foreach (auto fileInfo, fileInfoList) {
        if(fileInfo.isDir())
        {
            qDebug() << fileInfo.absoluteFilePath();
            filel2 = fileInfo.absoluteFilePath().split("/");
            ui->cmb_cmx->addItem(filel2.at(filel2.count()-1));

            //getFileListUnderDir(fileInfo.absoluteFilePath());
        }
    }
    //return fileList;

}



void Dlg_Win3::on_pBtn_ok_clicked()
{
    g_sDIR_2 = ui->cmb_cmx->currentText();
    MakeDataDir();
    this->accept();

}
