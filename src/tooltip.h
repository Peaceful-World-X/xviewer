#ifndef TOOLTIP_H
#define TOOLTIP_H

#include <QDialog>
#include "para.h"

class QLabel;
class Tooltip : public QDialog
{
public:
    Tooltip(QWidget *parent = nullptr);
    ~Tooltip();

    void setText(const QString &text, int flag);
    static void popup(QPoint pos, const QString &text);
    static void popup(QPoint pos, const QString &text,Conv_PARA *vpara);

    //void popup2(QPoint pos, const QString &text, Conv_PARA *vpara);
protected:
    bool eventFilter(QObject *obj, QEvent *e);

private:
    QLabel *label_;
};

#endif // TOOLTIP_H


