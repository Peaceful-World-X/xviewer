#ifndef DLG_ROLE_H
#define DLG_ROLE_H

#include <QDialog>
#include <QCheckBox>

namespace Ui {
class Dlg_Role;
}

class Dlg_Role : public QDialog
{
    Q_OBJECT

public:
    explicit Dlg_Role(QWidget *parent = 0);
    ~Dlg_Role();

    void updaterole(int level, bool b);
private slots:
    void on_pBtn_close_clicked();

    void on_pBtn_Save_clicked();

    void on_cmBox_role_currentIndexChanged(int index);

private:
    Ui::Dlg_Role *ui;

public:
    QCheckBox* ckBox_func[16];
    QCheckBox* ckBox_data[16];
    QCheckBox* ckBox_operate[16];
    void init();
};

#endif // DLG_ROLE_H
