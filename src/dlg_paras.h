#ifndef DLG_PARAS_H
#define DLG_PARAS_H

#include <QDialog>
#include <QRadioButton>
#include <QButtonGroup>
#include "para.h"

namespace Ui {
class Dlg_paras;
}

class Dlg_paras : public QDialog
{
    Q_OBJECT

public:
    explicit Dlg_paras(QWidget *parent = 0);
    ~Dlg_paras();

private:
    Ui::Dlg_paras *ui;
public:

signals:
    void msgParaChange(int l1, int l2, int l3, QString str1, QString str2, QString str3);

public:
    void initConv(int index);
    void initConv2(int index);
    void initConv3(int index);

    QButtonGroup* p_group_a;
    QButtonGroup* p_group_b;
    void NewConvPara();
    bool NewParaSql(Conv_PARA *para);
    bool DeletePara();
    bool UpdatePara();
    bool UpdatePara(Conv_PARA *para);
    bool SetPara(QString sconvx, QString snet, QString spara, int index1, int index2);
    bool Parachange();
private slots:
    void on_cmBox_Conv_currentIndexChanged(int index);
    void on_cmBox_convx_currentIndexChanged(int index);
    void on_cmBox_Paras_currentIndexChanged(int index);
    void on_pButton_add_clicked();
    void on_pButton_delete_clicked();
    void on_pButton_modify_clicked();
};

#endif // DLG_PARAS_H
