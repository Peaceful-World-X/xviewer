#ifndef MD5_UTIL_H
#define MD5_UTIL_H
#include <QCryptographicHash>
#include <QString>


class MD5_Util
{
public:
    MD5_Util(){

    }
    QString md5_encry(QString source) {
        QByteArray bb;
        bb.append(source);
        QByteArray res=QCryptographicHash::hash(bb,QCryptographicHash::Md5);
        QString rt_str=res.toHex();
        return rt_str;
    }
};

#endif // MD5_UTIL_H
