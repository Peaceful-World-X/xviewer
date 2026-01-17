#ifndef DLG_ABOUT_H
#define DLG_ABOUT_H

#include <QDialog>

namespace Ui {
class Dlg_About;
}

class Dlg_About : public QDialog
{
    Q_OBJECT

public:
    explicit Dlg_About(QWidget *parent = 0);
    ~Dlg_About();

private:
    Ui::Dlg_About *ui;
};

#endif // DLG_ABOUT_H
