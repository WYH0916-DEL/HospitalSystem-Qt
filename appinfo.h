#ifndef APPINFO_H
#define APPINFO_H

#include <QString>

// 开发者信息：显示在界面状态栏和欢迎页
namespace AppInfo {
const QString developerName = QStringLiteral("王祎豪");   // 姓名
const QString studentId     = QStringLiteral("2024414300116");   // 学号
inline QString developerInfo()
{
    return developerName + QStringLiteral("（") + studentId + QStringLiteral("）");
}
}

#endif // APPINFO_H
