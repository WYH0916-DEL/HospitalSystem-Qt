#include "appinfo.h"
#include "database.h"
#include "mainwindow.h"

#include <QApplication>
#include <QMessageBox>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName(QStringLiteral("HospitalSystem"));
    QApplication::setApplicationDisplayName(
        QStringLiteral("医院诊疗系统 - ") + AppInfo::developerInfo());

    // 数据库连接失败要给出明确提示，而不是悄无声息地继续运行
    DatabaseManager& db = DatabaseManager::instance();
    if (!db.open()) {
        QMessageBox::critical(nullptr, QStringLiteral("数据库错误"),
            QStringLiteral("无法连接数据库 hospital.db：\n%1\n\n程序将退出。")
                .arg(db.errorString()));
        return 1;
    }
    if (!db.initTables()) {
        QMessageBox::critical(nullptr, QStringLiteral("数据库错误"),
            QStringLiteral("初始化数据表失败：\n%1\n\n程序将退出。").arg(db.errorString()));
        return 1;
    }

    MainWindow window;
    window.show();
    return app.exec();
}
