#ifndef FLOATINGWIN_H
#define FLOATINGWIN_H

#include "qtinclude.h"

#include "push_button.h"
#include "qtinclude.h"
#include "tool_button.h"

namespace Ui {
class FloatingWin;
}

class FloatingWin : public QWidget
{
    Q_OBJECT
public:
    enum FloatingFeature
    {
        NoArea = 0x0,
        TopArea = 0x1,
        BottomArea = 0x2,
        LeftArea = 0x4,
        RightArea = 0x8,
        AllArea = 0xf,
    };

public:
    explicit FloatingWin(FloatingFeature D, QWidget * parent = nullptr, Qt::WindowFlags flags = 0);

protected:
    virtual void paintEvent(QPaintEvent *) Q_DECL_OVERRIDE;
    virtual void mousePressEvent(QMouseEvent *) Q_DECL_OVERRIDE;
    virtual void mouseMoveEvent(QMouseEvent *) Q_DECL_OVERRIDE;
    virtual void mouseReleaseEvent(QMouseEvent *) Q_DECL_OVERRIDE;
    virtual void enterEvent(QEvent *) Q_DECL_OVERRIDE;
    virtual void leaveEvent (QEvent *) Q_DECL_OVERRIDE;

    //QSize sizeHint() const{ return QSize(128, 242);}
    QSize sizeHint() const{ return QSize(500, 400);}

private slots:
    void setDirection(FloatingFeature D);
    void HideDockWidget();
    void ShowDockWidget();

    void slot_Timer();
private:
    void MoveWindow(const QPoint & start, const QPoint & end, unsigned int step = 5);

private:
    bool m_IsVisible = true;
    FloatingFeature m_feature;
    QPoint m_dragPosition;
    QPoint m_RecoverPosition;
    QTimer * m_timer = nullptr;

    QVBoxLayout *main_vLayout;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer;
    QPushButton *pButton_Run;
    QPushButton *pButton_Stop;
    QSpacerItem *horizontalSpacer_2;
    QVBoxLayout *paraWriteLayout;
    QLabel *lb_title;
    QHBoxLayout *horizontalLayout_2;
    QLineEdit *lEdit_Value;
    QPushButton *pButton_Write;
    QTableView *tableView;

private:
    Ui::FloatingWin *ui;

public:
    QPoint press_point;//鼠标按下去的点
    bool is_move;

    QList<ToolButton *> button_list;
    void load1();
    void getScreen(int &width, int &height);

    //刷新定时器
    QTimer tm;

public:
    // 初始化控件;
    void initControl();
    void initview();
    void initTime();

    int screen_width;
    int screen_height;
};

#endif // FLOATINGWIN_H
