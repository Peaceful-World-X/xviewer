#include "push_button.h"
#include <QPixmap>
#include <QIcon>
#include <QDebug>

PushButton::PushButton(QWidget *parent)
    :QPushButton(parent)
{
    // 默认扁平化
    this->setFlat(true);
}

PushButton::~PushButton()
{

}

void PushButton::setPicName(QString pic_name)
{
    this->pic_name = pic_name;

    // 设置图标而不是自定义绘制
    QPixmap pix(pic_name);
    if (!pix.isNull()) {
        this->setIcon(QIcon(pix));
        this->setIconSize(pix.size());
        this->setFixedSize(pix.size());
    }
}

