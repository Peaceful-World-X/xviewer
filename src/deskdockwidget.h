#ifndef DESKDOCKWIDGET_H
#define DESKDOCKWIDGET_H

#include "push_button.h"
#include "qtinclude.h"
#include "tool_button.h"
#include "para.h"

#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QClipboard>
#include <QSettings>


class FloatingWidget : public QWidget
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
	explicit FloatingWidget(FloatingFeature D, QWidget * parent = nullptr, Qt::WindowFlags flags = 0);

protected:
	virtual void paintEvent(QPaintEvent *) Q_DECL_OVERRIDE;
	virtual void mousePressEvent(QMouseEvent *) Q_DECL_OVERRIDE;
	virtual void mouseMoveEvent(QMouseEvent *) Q_DECL_OVERRIDE;
	virtual void mouseReleaseEvent(QMouseEvent *) Q_DECL_OVERRIDE;
	virtual void enterEvent(QEvent *) Q_DECL_OVERRIDE;
	virtual void leaveEvent (QEvent *) Q_DECL_OVERRIDE;

    //QSize sizeHint() const{ return QSize(128, 242);}
    QSize sizeHint() const{ return QSize(600, 400);}

private slots:
	void setDirection(FloatingFeature D);
	void HideDockWidget();
	void ShowDockWidget();
    void cMenuRequestedPara(QPoint pos);

    void DeletOperate();
    void ParsteOperate();
    void Save1();
    void Load1();
    void InsertPara(QStringList list, int row);
    void FunStart();
    void FunStop();
    void FunHide();
    void FunRefreshValue();
private:
	void MoveWindow(const QPoint & start, const QPoint & end, unsigned int step = 5);

private:
	bool m_IsVisible = true;
	FloatingFeature m_feature;
	QPoint m_dragPosition;
	QPoint m_RecoverPosition;
	QTimer * m_timer = nullptr;
    QTimer * m_timerupdate = nullptr;

public:
    QPoint press_point;//鼠标按下去的点
    bool is_move;
    int ncc = 0;

    QList<ToolButton *> button_list;
    void load1();

    int screen_width;
    int screen_height;

    void initview();
    void initControl();
    int GetNullRow();
    void setWindowPos1();
public slots:
    void setFloatWin(Conv_PARA *para, int nChannal);
    void WritePara(int index);
    void onDoubleClicked(const QModelIndex &index);    
    void RoleChange();
signals:
    void SetParaValue(Conv_PARA *vpara,QString sValue);
    void sin_Operate(QString oprater, QString sdev, QString host, QString log1, QString log2, QString tTime, int nWriteFlag);
private:
    QVBoxLayout *main_vLayout;
    QHBoxLayout *horizontalLayout;
    QHBoxLayout *hLayoutTop;
    QSpacerItem *horizontalSpacer;
    QSpacerItem *hSpacerTop;
    QPushButton *pButton_Run;
    QPushButton *pButton_Stop;
    QPushButton *pButton_Hide;
    QSpacerItem *horizontalSpacer_2;
    QVBoxLayout *paraWriteLayout;
    QLabel *lb_title;
    QHBoxLayout *horizontalLayout_2;
    QLineEdit *lEdit_Value;
    QPushButton *pButton_Write;
    QTableView *tableView;

    QMenu* menuViewPara;
    QStringList List1;
    //Conv_PARA* paraStart = nullptr;
    //Conv_PARA* paraStop  = nullptr;
    Conv_PARA* paraData[8] = {nullptr};
};

#endif // DESKDOCKWIDGET_H
