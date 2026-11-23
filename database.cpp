#include "database.h"

#include <QCoreApplication>
#include <QDateTime>
#include <QFile>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

bool DatabaseManager::open()
{
    if (!QSqlDatabase::isDriverAvailable(QStringLiteral("QSQLITE"))) {
        m_error = QStringLiteral("找不到 SQLite 数据库驱动（QSQLITE）");
        return false;
    }

    m_db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"));
    const QString dbPath = QCoreApplication::applicationDirPath()
                           + QStringLiteral("/hospital.db");
    m_db.setDatabaseName(dbPath);

    if (!m_db.open()) {
        m_error = m_db.lastError().text();
        return false;
    }
    return true;
}

static bool execSql(QSqlQuery& query, const QString& sql, QString* error)
{
    if (!query.exec(sql)) {
        if (error) *error = query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::initTables()
{
    QString err;
    QSqlQuery query;

    const QStringList ddl = {
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS User ("
            "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
            "FULLNAME VARCHAR(50) NOT NULL,"
            "USERNAME VARCHAR(30) NOT NULL UNIQUE,"
            "PASSWORD VARCHAR(64) NOT NULL)"),
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS Department ("
            "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
            "NAME VARCHAR(50) NOT NULL UNIQUE)"),
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS Doctor ("
            "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
            "EMPLOYEENO VARCHAR(20) NOT NULL UNIQUE,"
            "NAME VARCHAR(50) NOT NULL,"
            "DEPARTMENT_ID INTEGER NOT NULL,"
            "FOREIGN KEY (DEPARTMENT_ID) REFERENCES Department(ID))"),
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS Patient ("
            "ID VARCHAR(32) PRIMARY KEY,"
            "ID_CARD VARCHAR(20) NOT NULL,"
            "NAME VARCHAR(50) NOT NULL,"
            "SEX INTEGER NOT NULL DEFAULT 0,"
            "DOB VARCHAR(20),"
            "HEIGHT REAL,"
            "WEIGHT REAL,"
            "MOBILEPHONE VARCHAR(20),"
            "AGE INTEGER,"
            "CREATEDTIMESTAMP VARCHAR(30))"),
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS History ("
            "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
            "USER_ID INTEGER,"
            "EVENT VARCHAR(200),"
            "TIMESTAMP VARCHAR(30))")
    };

    for (const QString& sql : ddl) {
        if (!execSql(query, sql, &err)) {
            m_error = err;
            return false;
        }
    }

    // 初始数据：只在用户表为空时写入，避免重复运行程序时重复插入
    query.exec(QStringLiteral("SELECT COUNT(*) FROM User"));
    if (query.next() && query.value(0).toInt() == 0)
        seedData();

    return true;
}

void DatabaseManager::seedData()
{
    QSqlQuery q;

    // 默认管理员账号 admin / 123456
    q.prepare(QStringLiteral(
        "INSERT INTO User (FULLNAME, USERNAME, PASSWORD) VALUES (?, ?, ?)"));
    q.addBindValue(QStringLiteral("系统管理员"));
    q.addBindValue(QStringLiteral("admin"));
    q.addBindValue(QStringLiteral("123456"));
    q.exec();

    const QStringList departments = {
        QStringLiteral("内科"), QStringLiteral("外科"), QStringLiteral("儿科"),
        QStringLiteral("妇产科"), QStringLiteral("骨科"), QStringLiteral("眼科")
    };
    for (const QString& name : departments) {
        q.prepare(QStringLiteral("INSERT INTO Department (NAME) VALUES (?)"));
        q.addBindValue(name);
        q.exec();
    }

    struct Doc { const char* no; const char* name; int dept; };
    const Doc doctors[] = {
        {"D2023001", "王建国", 1}, {"D2023002", "李秀兰", 2},
        {"D2023003", "张伟", 3},   {"D2023004", "陈静", 4},
        {"D2023005", "刘志强", 5}
    };
    for (const Doc& d : doctors) {
        q.prepare(QStringLiteral(
            "INSERT INTO Doctor (EMPLOYEENO, NAME, DEPARTMENT_ID) VALUES (?, ?, ?)"));
        q.addBindValue(QString::fromLatin1(d.no));
        q.addBindValue(QString::fromUtf8(d.name));
        q.addBindValue(d.dept);
        q.exec();
    }

    struct Pat {
        const char* id; const char* idCard; const char* name; int sex;
        const char* dob; double height; double weight; const char* phone;
    };
    const Pat patients[] = {
        {"P20240001", "440305199203154321", "赵一鸣", 0, "1992-03-15", 1.75, 70.5, "13802234567"},
        {"P20240002", "440306199507084126", "钱多多", 1, "1995-07-08", 1.62, 52.0, "13912345678"},
        {"P20240003", "440307198811203311", "孙丽华", 1, "1988-11-20", 1.68, 55.5, "13723456789"},
        {"P20240004", "440308200001123512", "李明轩", 0, "2000-01-12", 1.80, 75.0, "13634567890"},
        {"P20240005", "440309199912304529", "周雅婷", 1, "1999-12-30", 1.60, 48.5, "13545678901"},
        {"P20240006", "440310197506184714", "吴国强", 0, "1975-06-18", 1.72, 80.0, "13456789012"}
    };
    for (const Pat& p : patients) {
        QDateTime dob = QDateTime::fromString(
            QString::fromLatin1(p.dob), QStringLiteral("yyyy-MM-dd"));
        int age = dob.isValid() ? (QDateTime::currentDateTime().date().year()
                                   - dob.date().year()) : 0;
        q.prepare(QStringLiteral(
            "INSERT INTO Patient (ID, ID_CARD, NAME, SEX, DOB, HEIGHT, WEIGHT,"
            " MOBILEPHONE, AGE, CREATEDTIMESTAMP) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?)"));
        q.addBindValue(QString::fromLatin1(p.id));
        q.addBindValue(QString::fromLatin1(p.idCard));
        q.addBindValue(QString::fromUtf8(p.name));
        q.addBindValue(p.sex);
        q.addBindValue(QString::fromLatin1(p.dob));
        q.addBindValue(p.height);
        q.addBindValue(p.weight);
        q.addBindValue(QString::fromLatin1(p.phone));
        q.addBindValue(age);
        q.addBindValue(QDateTime::currentDateTime().toString(QStringLiteral("yyyy-MM-dd HH:mm:ss")));
        q.exec();
    }
}

bool DatabaseManager::verifyLogin(const QString& username, const QString& password,
                                  QString* fullName, int* userId)
{
    QSqlQuery query;
    query.prepare(QStringLiteral(
        "SELECT ID, FULLNAME FROM User WHERE USERNAME = ? AND PASSWORD = ?"));
    query.addBindValue(username);
    query.addBindValue(password);
    if (!query.exec())
        return false;
    if (!query.next())
        return false;   // 用户名或密码不对
    if (userId)  *userId  = query.value(0).toInt();
    if (fullName) *fullName = query.value(1).toString();
    return true;
}

bool DatabaseManager::registerUser(const QString& fullName, const QString& username,
                                   const QString& password, QString* error)
{
    QSqlQuery query;
    query.prepare(QStringLiteral("SELECT COUNT(*) FROM User WHERE USERNAME = ?"));
    query.addBindValue(username);
    query.exec();
    if (query.next() && query.value(0).toInt() > 0) {
        if (error) *error = QStringLiteral("该用户名已被注册");
        return false;
    }

    query.prepare(QStringLiteral(
        "INSERT INTO User (FULLNAME, USERNAME, PASSWORD) VALUES (?, ?, ?)"));
    query.addBindValue(fullName);
    query.addBindValue(username);
    query.addBindValue(password);
    if (!query.exec()) {
        if (error) *error = query.lastError().text();
        return false;
    }
    return true;
}

void DatabaseManager::logEvent(int userId, const QString& event)
{
    QSqlQuery query;
    query.prepare(QStringLiteral(
        "INSERT INTO History (USER_ID, EVENT, TIMESTAMP) VALUES (?, ?, ?)"));
    query.addBindValue(userId);
    query.addBindValue(event);
    query.addBindValue(QDateTime::currentDateTime().toString(
                           QStringLiteral("yyyy-MM-dd HH:mm:ss")));
    query.exec();
}
