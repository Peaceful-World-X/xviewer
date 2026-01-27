#include "util.h"

namespace {
constexpr char kColorPrimary[] = "#00A676";
constexpr char kColorPrimaryHover[] = "#14B78A";
constexpr char kColorPrimaryPressed[] = "#00805E";
constexpr char kColorBackground[] = "#F5F8F7";
constexpr char kColorBackgroundAlt[] = "#E8F3EF";
constexpr char kColorSurface[] = "#FFFFFF";
constexpr char kColorSurfaceAlt[] = "#FDFDFD";
constexpr char kColorStroke[] = "#C6DAD2";
constexpr char kColorDanger[] = "#E54848";
}  // namespace

bool Util::writeInit(QString path, QString user_key, QString user_value)
{
    if(path.isEmpty() || user_key.isEmpty())
    {
        return false;
    }
    else
    {
        //创建配置文件操作对象
        QSettings *config = new QSettings(path, QSettings::IniFormat);

        //将信息写入配置文件
        config->beginGroup("config");
        config->setValue(user_key, user_value);
        config->endGroup();

        return true;
    }
}

bool Util::readInit(QString path, QString user_key, QString &user_value)
{
    user_value = QString("");
    if(path.isEmpty() || user_key.isEmpty())
    {
        return false;
    }
    else
    {
        //创建配置文件操作对象
        QSettings *config = new QSettings(path, QSettings::IniFormat);

        //读取用户配置信息
        user_value = config->value(QString("config/") + user_key).toString();

        return true;
    }
}

bool Util::updateText(QString text, int max_width, QString &elided_text)
{
    elided_text = QString("");
    if(text.isEmpty() || max_width <= 0)
    {
        return false;
    }

    QFont ft;
    QFontMetrics fm(ft);
    elided_text = fm.elidedText(text, Qt::ElideRight, max_width);

    return true;
}

QString Util::getSkinName()
{
    QString skin_name = DEFAULT_SKIN;
    bool is_read = Util::readInit(QString("./user.ini"), QString("skin"), skin_name);

    return skin_name;
}

ThemePalette Util::theme()
{
    static const ThemePalette theme_palette{
        QColor(kColorBackground),
        QColor(kColorBackgroundAlt),
        QColor(kColorSurface),
        QColor(kColorSurfaceAlt),
        QColor(kColorStroke),
        QColor(kColorPrimary),
        QColor(kColorPrimaryHover),
        QColor(kColorPrimaryPressed),
        QColor(kColorDanger)};
    return theme_palette;
}

QBrush Util::createBackgroundBrush(const QRect &rect)
{
    const ThemePalette palette = theme();
    QLinearGradient gradient(rect.topLeft(), rect.bottomRight());
    gradient.setColorAt(0.0, palette.background);
    gradient.setColorAt(1.0, palette.background_alt);
    return QBrush(gradient);
}
