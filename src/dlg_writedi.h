#ifndef DLG_WRITEDI_H
#define DLG_WRITEDI_H

#include <QDialog>
#include <QCheckBox>
#include "para.h"

namespace Ui {
class Dlg_WriteDi;
}

class Dlg_WriteDi : public QDialog
{
    Q_OBJECT

public:
    explicit Dlg_WriteDi(QWidget *parent = 0);
    ~Dlg_WriteDi();

signals:
    SetParaValue(Conv_PARA *vpara,QString sValue);
    void sin_Operate(QString oprater, QString sdev, QString host, QString log1, QString log2, QString tTime, int nWriteFlag);

public slots:
    void SetPara(Conv_PARA *vpara);
    void RefreshData();
private slots:
    void checkbox_change();
private:
    Ui::Dlg_WriteDi *ui;

public:
    Conv_PARA* m_para=nullptr;

    int GetCheckState(QCheckBox* pbox);
    void SetCheckState(QCheckBox* pbox ,int nv);
    void updateTips(Conv_PARA *vpara,QString value);
private slots:
    void on_pButton_refresh_clicked();
    void on_pButton_write_clicked();
};

#endif // DLG_WRITEDI_H
