#ifndef DLG_SYSPARA_H
#define DLG_SYSPARA_H

#include <QDialog>
#include <QTableView>
#include <QScrollBar>
#include <QStandardItemModel>
#include <QMenu>
#include <QClipboard>


namespace Ui {
class Dlg_SysPara;
}

class Dlg_SysPara : public QDialog
{
    Q_OBJECT

public:
    explicit Dlg_SysPara(QWidget *parent = 0);
    ~Dlg_SysPara();

    void LoadAlarm(QTableView *pView);
    void LoadPara(QTableView *pView);
    void LoadWarn(QTableView *pView);
    void LoadOprate(QTableView *pView);
private slots:
    void on_pBtn_Save_clicked();
    void customContextMenuRequested(QPoint pos);
    void cMenuRequestedOperate(QPoint pos);
    void cMenuRequestedAlarm(QPoint pos);
    void cMenuRequestedWarn(QPoint pos);
    void cMenuRequestedPara(QPoint pos);

    void Parste1();
    void Delet1();
    void Save1();
    void About1();
    void Load1();


    void AddOperate();
    void ParsteOperate();
    void DeletOperate();
    void AddPara();
    void ParstePara();
    void DeletPara();
    void AddAlarm();
    void DeletAlarm();
    void ParsteAlarm();
    void AddWarn();
    void ParsteWarn();
    void DeletWarn();
    void CopyWarn();
    void CopyAlarm();
    void CopyOpra();
    void CopyPara();

    void on_tWOpra_clicked(const QModelIndex &index);

    void on_pBtn_Add_clicked();

private:
    Ui::Dlg_SysPara *ui;


public:
    QMenu* menuView1;
    QMenu* menuViewOperate;
    QMenu* menuViewWarn;
    QMenu* menuViewPara;
    QMenu* menuViewAlarm;
public:
    QStringList List1;
    QStringList List2;


    void InsertWarn(QStringList list);
    void InsertAlarm(QStringList list);
    void InsertPara(QStringList list,int row);
    void InsertOpera(QStringList list,int row);
};

#endif // DLG_SYSPARA_H
