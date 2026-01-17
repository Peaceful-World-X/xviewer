#include "XxwTracer.h"

XxwTracer::XxwTracer(QCustomPlot *_plot, TracerType _type, bool bValueDLT, QObject *parent)
    : QObject(parent),
      m_plot(_plot),
      m_type(_type)
{
    m_visible = true;
    m_tracer = Q_NULLPTR;// 跟踪的点
    m_label = Q_NULLPTR;// 显示的数值
    m_arrow = Q_NULLPTR;// 箭头
    if (m_plot)
    {

        QColor* clor;
        if(bValueDLT)
            clor = new QColor(Qt::red);
        else
            clor = new QColor(Qt::black);
        //QColor clrDefault(Qt::black);
        QBrush brushDefault(Qt::NoBrush);
        //QPen penDefault(clrDefault);
        QPen penDefault(*clor);
        //penDefault.setBrush(brushDefault);
        penDefault.setWidthF(0.5);

        m_tracer = new QCPItemTracer(m_plot);
        m_tracer->setStyle(QCPItemTracer::tsCircle);
        m_tracer->setPen(penDefault);
        m_tracer->setBrush(brushDefault);

        m_label = new QCPItemText(m_plot);
        m_label->setLayer("overlay");
        m_label->setClipToAxisRect(false);
       // m_label->setPadding(QMargins(5, 5, 5, 5));
        m_label->setBrush(brushDefault);
        m_label->setPen(penDefault);
        m_label->position->setParentAnchor(m_tracer->position);
        m_label->setFont(QFont("Arial", 8));
        //m_label->setColor(clrDefault);
        m_label->setColor(*clor);
        m_label->setText("");
        m_label->setTextAlignment(Qt::AlignLeft);
        m_label->setPositionAlignment(Qt::AlignLeft);
        //m_label->setPadding(QMargins(5, 5, 5, 5));

        m_arrow = new QCPItemLine(m_plot);
        QPen  arrowPen(*clor, 1);
        m_arrow->setPen(penDefault);
        m_arrow->setLayer("overlay");
        m_arrow->setClipToAxisRect(false);
        m_arrow->setHead(QCPLineEnding::esFlatArrow);//设置头部为箭头形状

        switch (m_type)
        {
        case XAxisTracer:
        {
            m_tracer->position->setTypeX(QCPItemPosition::ptPlotCoords);
            m_tracer->position->setTypeY(QCPItemPosition::ptAxisRectRatio);
            m_tracer->setSize(7);
            //m_label->setPositionAlignment(Qt::AlignTop | Qt::AlignHCenter);

            m_label->setPositionAlignment(Qt::AlignLeft);
            m_label->setTextAlignment(Qt::AlignLeft);

            m_arrow->end->setParentAnchor(m_tracer->position);
            m_arrow->start->setParentAnchor(m_arrow->end);
            m_arrow->start->setCoords(0, 20);//偏移量
            break;
        }
        case YAxisTracer:
        {
            m_tracer->position->setTypeX(QCPItemPosition::ptAxisRectRatio);
            m_tracer->position->setTypeY(QCPItemPosition::ptPlotCoords);
            m_tracer->setSize(7);
            //m_label->setPositionAlignment(Qt::AlignRight | Qt::AlignHCenter);
            m_label->setPositionAlignment(Qt::AlignLeft);
            m_label->setTextAlignment(Qt::AlignLeft);

            m_arrow->end->setParentAnchor(m_tracer->position);
            m_arrow->start->setParentAnchor(m_label->position);
            m_arrow->start->setCoords(-20, 0);//偏移量
            break;
        }
        case DataTracer:
        {
            m_tracer->position->setTypeX(QCPItemPosition::ptPlotCoords);
            m_tracer->position->setTypeY(QCPItemPosition::ptPlotCoords);
            m_tracer->setSize(5);

            m_label->setPositionAlignment(Qt::AlignLeft | Qt::AlignVCenter);

            m_arrow->end->setParentAnchor(m_tracer->position);
            m_arrow->start->setParentAnchor(m_arrow->end);
            m_arrow->start->setCoords(20, 0);
            break;
        }
        default:
            break;
        }
        setVisible(false);
    }
}

XxwTracer::~XxwTracer()
{
    if(m_plot)
    {
        if (m_tracer)
            m_plot->removeItem(m_tracer);
        if (m_label)
            m_plot->removeItem(m_label);
        if (m_arrow)
            m_plot->removeItem(m_arrow);
    }
}

void XxwTracer::setPen(const QPen &pen)
{
    if(m_tracer)
        m_tracer->setPen(pen);
    if(m_arrow)
        m_arrow->setPen(pen);
}

void XxwTracer::setBrush(const QBrush &brush)
{
    if(m_tracer)
        m_tracer->setBrush(brush);
}

void XxwTracer::setLabelPen(const QPen &pen)
{
    if(m_label)
    {
        m_label->setPen(pen);
        m_label->setBrush(Qt::NoBrush);
        m_label->setColor(pen.color());
    }
}

void XxwTracer::setText(const QString &text)
{
    if(m_label)
        m_label->setText(text);
}

void XxwTracer::setVisible(bool vis)
{
    m_visible = vis;
    if(m_tracer)
        m_tracer->setVisible(m_visible);
    if(m_label)
        m_label->setVisible(m_visible);
    if(m_arrow)
        m_arrow->setVisible(m_visible);
}

void XxwTracer::updatePosition(double xValue, double yValue, double xValue2, double yValue2, bool bValueDLT, double xlower, double xupper,double zoom)
{
    if (!m_visible)
    {
        setVisible(true);
        m_visible = true;
    }

    if (yValue > m_plot->yAxis->range().upper)
        yValue = m_plot->yAxis->range().upper;

    switch (m_type)
    {
    case XAxisTracer:
    {
        m_tracer->position->setCoords(xValue, 1);
        double yValue3 = m_plot->yAxis->range().upper;
        m_label->position->setCoords(10, -20);

        m_arrow->start->setCoords(0, -30);
        m_arrow->end->setCoords(0, 0);

        QString axinfo;
        if(bValueDLT)
            axinfo = "x2 = " + QString().sprintf("% 0.0f",(xValue  - xlower)  * zoom) +", Δx = " + QString().sprintf("% 0.0f",(xValue-xValue2) * zoom);
        else
            axinfo = "x1 = "+ QString().sprintf("% 0.0f",(xValue  - xlower) * zoom);
        setText(axinfo);
        break;
    }
    case YAxisTracer:
    {
        m_tracer->position->setCoords(0, yValue);

        QString axinfo;

        if(bValueDLT)
            axinfo ="y2 = "+QString().sprintf("% 0.3f",yValue)+", Δy = "+ QString().sprintf("% 0.3f",yValue-yValue2);
        else
            axinfo ="y1 = "+ QString().sprintf("% 0.3f",yValue);

        setText(axinfo);

        m_label->position->setCoords(13, -20);

        m_arrow->start->setCoords(20, 20);
        m_arrow->end->setCoords(0, 0);

        break;
    }
    case DataTracer:
    {
        m_tracer->position->setCoords(xValue, yValue);
        m_label->position->setCoords(20, 0);
        setText(QString("x:%1,y:%2").arg(xValue).arg(yValue));
        break;
    }
    default:
        break;
    }
}

XxwTraceLine::XxwTraceLine(QCustomPlot *_plot, bool bValueDLT,LineType _type, QObject *parent)
    : QObject(parent),
      m_type(_type),
      m_plot(_plot)
{
    m_lineV = Q_NULLPTR;
    m_lineH = Q_NULLPTR;
    initLine(bValueDLT);
    m_bValueDLT = bValueDLT;
}

XxwTraceLine::~XxwTraceLine()
{
    if(m_plot)
    {
        if (m_lineV)
            m_plot->removeItem(m_lineV);
        if (m_lineH)
            m_plot->removeItem(m_lineH);
    }
}

void XxwTraceLine::initLine(bool bValueDLT)
{
    if(m_plot)
    {
        QPen* linesPen;
        if(bValueDLT)
            linesPen = new QPen(Qt::red, 1, Qt::DashDotLine);
        else
            linesPen = new QPen(Qt::black, 1, Qt::DashDotLine);

        //QPen linesPen(Qt::red, 1, Qt::DashDotLine);

        if(VerticalLine == m_type || Both == m_type)
        {
            m_lineV = new QCPItemStraightLine(m_plot);//垂直线
            m_lineV->setLayer("overlay");
            m_lineV->setPen(*linesPen);
            m_lineV->setClipToAxisRect(true);
            m_lineV->point1->setCoords(0, 0);
            m_lineV->point2->setCoords(0, 0);
        }

        if(HorizonLine == m_type || Both == m_type)
        {
            m_lineH = new QCPItemStraightLine(m_plot);//水平线
            m_lineH->setLayer("overlay");
            m_lineH->setPen(*linesPen);
            m_lineH->setClipToAxisRect(true);
            m_lineH->point1->setCoords(0, 0);
            m_lineH->point2->setCoords(0, 0);
        }
    }
}

void XxwTraceLine::updatePosition(double xValue, double yValue)
{
    if(VerticalLine == m_type || Both == m_type)
    {
        if(m_lineV)
        {
            m_lineV->point1->setCoords(xValue, m_plot->yAxis->range().lower);
            m_lineV->point2->setCoords(xValue, m_plot->yAxis->range().upper);
        }
    }

    if(HorizonLine == m_type || Both == m_type)
    {
        if(m_lineH)
        {
            m_lineH->point1->setCoords(m_plot->xAxis->range().lower, yValue);
            m_lineH->point2->setCoords(m_plot->xAxis->range().upper, yValue);
        }
    }
}


