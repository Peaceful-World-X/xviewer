#ifndef UTIL_H
#define UTIL_H

#include <QBrush>
#include <QColor>
#include <QFontMetrics>
#include <QLinearGradient>
#include <QRect>
#include <QSettings>
#include "common.h"

struct ThemePalette
{
    QColor background;
    QColor background_alt;
    QColor surface;
    QColor surface_alt;
    QColor stroke;
    QColor primary;
    QColor primary_hover;
    QColor primary_pressed;
    QColor danger;
};

class Util
{

public:

    static bool writeInit(QString path, QString user_key, QString user_value);
    static bool readInit(QString path, QString user_key, QString &user_value);
    static bool updateText(QString text, int max_width, QString &elided_text);
    static QString getSkinName();
    static ThemePalette theme();
    static QBrush createBackgroundBrush(const QRect &rect);

};

#endif
