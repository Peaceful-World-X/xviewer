#ifndef DLG_WIN1_H
#define DLG_WIN1_H

#include <QDialog>


namespace Ui {
class Dlg_Win1;
}

class Dlg_Win1 : public QDialog
{
    Q_OBJECT

public:
    explicit Dlg_Win1(QWidget *parent = 0);
    ~Dlg_Win1();

private:
    Ui::Dlg_Win1 *ui;
};

#endif // DLG_WIN1_H
