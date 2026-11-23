#ifndef DATABASE_H
#define DATABASE_H

#include <QSqlDatabase>
#include <QString>

// 数据库访问单例，参考 C++ Singleton 写法：
// https://stackoverflow.com/questions/1008019/c-singleton-design-pattern
class DatabaseManager
{
public:
    static DatabaseManager& instance()
    {
        static DatabaseManager manager;
        return manager;
    }

    // 打开数据库文件（不存在则创建），失败时错误信息存在 errorString() 里
    bool open();
    bool isOpen() const { return m_db.isOpen(); }
    QString errorString() const { return m_error; }

    // 建表并写入初始数据（仅在表为空时写入）
    bool initTables();

    // 登录验证，成功时返回 true 并带出姓名和用户ID
    bool verifyLogin(const QString& username, const QString& password,
                     QString* fullName, int* userId);
    // 注册新用户，重名时返回 false
    bool registerUser(const QString& fullName, const QString& username,
                      const QString& password, QString* error);

    // 记录一条用户操作日志
    void logEvent(int userId, const QString& event);

private:
    DatabaseManager() = default;
    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;

    void seedData();

    QSqlDatabase m_db;
    QString m_error;
};

#endif // DATABASE_H
