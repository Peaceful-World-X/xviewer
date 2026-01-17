#ifndef DLG_WRITE_H
#define DLG_WRITE_H

#include <QDialog>
#include "para.h"

namespace Ui {
class Dlg_Write;
}

class Dlg_Write : public QDialog
{
    Q_OBJECT

public:
    explicit Dlg_Write(QWidget *parent = 0);
    ~Dlg_Write();

signals:
    SetParaValue(Conv_PARA *vpara,QString sValue);
    void sin_Operate(QString oprater, QString sdev, QString host, QString log1, QString log2, QString tTime, int nWriteFlag);

private slots:
    void on_pButton_write_clicked();

private:
    Ui::Dlg_Write *ui;
public:
    Conv_PARA* m_para=nullptr;
    void SetPara(Conv_PARA* vpara);
    void updateTips(Conv_PARA *vpara, QString value);
};

#endif // DLG_WRITE_H
