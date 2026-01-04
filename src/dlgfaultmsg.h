#ifndef DLGFAULTMSG_H
#define DLGFAULTMSG_H

#include <QDialog>
#include <QTableView>
#include <QScrollBar>
#include <QStandardItemModel>
#include <QClipboard>
#include <QMenu>
#include <QMessageBox>
#include <QSettings>

namespace Ui {
class DlgFaultMsg;
}

class DlgFaultMsg : public QDialog
{
    Q_OBJECT

public:
    explicit DlgFaultMsg(QString file, QString source, QString code, QString stime,QStringList list,QWidget *parent = 0);
    ~DlgFaultMsg();

    void LoadPara(QTableView *pView, QString file, QString source, QString code, QStringList list);
private:
    Ui::DlgFaultMsg *ui;

public:
    QString chstrPara[56];
    QString chstrName[56];
};

#endif // DLGFAULTMSG_H
