#ifndef DLG_PLOT_H
#define DLG_PLOT_H

#include <QDialog>
#include "para.h"

namespace Ui {
class Dlg_Plot;
}

class Dlg_Plot : public QDialog
{
    Q_OBJECT

public:
    explicit Dlg_Plot(QWidget *parent = 0);
    ~Dlg_Plot();

private slots:


    void on_pButton_color_clicked();

    void on_pButton_OK_clicked();

private:
    Ui::Dlg_Plot *ui;
public:
    PLOT_PARA m_para;
public slots:
    void SetButtonColor(QPushButton *button, QColor color);
    void SetPara(PLOT_PARA *para);

};

#endif // DLG_PLOT_H
