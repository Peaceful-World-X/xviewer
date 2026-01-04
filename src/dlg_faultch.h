#ifndef DLG_FAULTCH_H
#define DLG_FAULTCH_H

#include <QDialog>
#include <QTableView>
#include <QScrollBar>
#include <QStandardItemModel>
#include <QClipboard>
#include <QMenu>
#include <QMessageBox>
#include <QSettings>
#include "para.h"

namespace Ui {
class Dlg_Faultch;
}

class Dlg_Faultch : public QDialog
{
    Q_OBJECT

public:
    explicit Dlg_Faultch(QWidget *parent = 0);
    ~Dlg_Faultch();

    void LoadParaL(QTableView *pView);
    void LoadParaR(QTableView *pView);
    void LoadPlotChannel();
    void SavePlotChannel();
private:
    Ui::Dlg_Faultch *ui;

public:
    QString chstrPara[56];
    QString chstrName[56];

    QString Displaychstr[12];
    int Displaych[12]={-1};
    Conv_PARA* chParaPtr[56];
    Conv_PARA* DisplayPtr[12];

    QMenu* menuView1;

    void LoadPararR(QTableView *pView);
    void ItemInsert(int row, QString text);
    void ItemDelete(int row, QString text);
private slots:
    void on_pBtn_Save_clicked();
    void on_tView1_doubleClicked(const QModelIndex &index);
    void on_tView2_doubleClicked(const QModelIndex &index);
    void on_pBtn_Add_clicked();
    void on_pBtn_Delete_clicked();
};

#endif // DLG_FAULTCH_H
