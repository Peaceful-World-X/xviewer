#ifndef DLG_PARANET_H
#define DLG_PARANET_H

#include <QDialog>
#include <QTreeWidget>
#include "para.h"

namespace Ui {
class Dlg_ParaNet;
}

class Dlg_ParaNet : public QDialog
{
    Q_OBJECT

public:
    explicit Dlg_ParaNet(QWidget *parent = 0);
    ~Dlg_ParaNet();
signals:
    void AddConvx(int id,QString snet);
    void delteConvx(int id,QString snet);
    void ModifyConvx(int id,QString snet);

private:
    Ui::Dlg_ParaNet *ui;

public:
    SetPara(QTreeWidgetItem* in1, int in2,QTreeWidget *tree_widget,QString snnet);
    SetPara(TREE_SELECT* tree_select);

    QTreeWidgetItem *root = nullptr;
    QTreeWidgetItem *rootParent = nullptr;
    QIcon icon_root;
    QIcon icon_sub_net;
    QIcon icon_sub_para;

    QString SNet;

    QTreeWidget *tree_widget1=nullptr;

private slots:
    void on_pBtn_Add_clicked();
    void on_pBtn_Modify_clicked();
    void on_pBtn_delete_clicked();
};

#endif // DLG_PARANET_H
