#ifndef DLG_COMMUNIX_H
#define DLG_COMMUNIX_H

#include <QDialog>
#include <QStatusBar>
#include <QSettings>

namespace Ui {
class Dlg_Communix;
}

class Dlg_Communix : public QDialog
{
    Q_OBJECT

public:
    explicit Dlg_Communix(QWidget *parent = 0);
    ~Dlg_Communix();

    QString StrAndNum(QString str, int i);
signals:
    void sign_TcpConnect(QString sip,QString port);
    void sign_clearip(int index);
public slots:
    void loadip();
    void SaveCofigfile();
    void slot_tcpinfo(QString info);
    void appendLog(QString str);
    void SaveCofig(QString ip, QString port);

private slots:
    void on_pushConnect_clicked();

    void on_pButton_clearip_clicked();

    void on_cmbIp_currentIndexChanged(int index);

private:
    Ui::Dlg_Communix *ui;

private:
    QStatusBar *statusBar;
};

#endif // DLG_COMMUNIX_H
