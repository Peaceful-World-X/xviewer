#ifndef CHEVENTCFG_H
#define CHEVENTCFG_H

#include "globalpara.h"


namespace Ui {
class ChEventCfg;
}

class ChEventCfg : public QDialog
{
    Q_OBJECT

public:
    explicit ChEventCfg(QWidget *parent = 0);
    ~ChEventCfg();

    void LoadPara(QTableView *pView);
private slots:
    void on_pBtn_Save_clicked();
    void on_pBtn_Add_clicked();
    void on_pBtn_Alter_clicked();
    void on_pBtn_Delte_clicked();
    void on_tView1_doubleClicked(const QModelIndex &index);
    void on_tView1_clicked(const QModelIndex &index);

private:
    Ui::ChEventCfg *ui;

public:
    QList<EVENT_INFO> m_Eventlist;

public:
    void writeEventxml();
    void readEventxml();
    void SaveAlarmUl();
    int LoadAlarmUl();

    void updateView();
};

#endif // CHEVENTCFG_H
