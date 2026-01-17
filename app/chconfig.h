#ifndef CHCONFIG_H
#define CHCONFIG_H

#include <QDialog>
#include <QTableView>
#include <QScrollBar>
#include <QStandardItemModel>
#include <QClipboard>
#include <QMenu>
#include <QMessageBox>
#include <QSettings>


namespace Ui {
class ChConfig;
}

class ChConfig : public QDialog
{
    Q_OBJECT

public:
    explicit ChConfig(QWidget *parent = 0);
    ~ChConfig();

    void LoadPara(QTableView *pView);
public slots:
    void customContextMenuRequested(QPoint pos);
    void Parste1();
    void Delet1();
    void Save1();
    void About1();

    void SavePlotChannel();
    void LoadPlotChannel();
private:
    Ui::ChConfig *ui;

public:
    QMenu* menuView1;

public:
    QString chstrPara[56];
    QString chstrName[56];
private slots:
    void on_pBtn_Save_clicked();
};

#endif // CHCONFIG_H
