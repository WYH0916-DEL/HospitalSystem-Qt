#ifndef SESSION_H
#define SESSION_H

#include <QString>

// 保存当前登录用户的信息，登录成功后由 LoginWidget 写入
class Session
{
public:
    static Session& instance()
    {
        static Session s;
        return s;
    }

    void login(int id, const QString& fullName, const QString& userName)
    {
        userId = id;
        this->fullName = fullName;
        this->userName = userName;
        loggedIn = true;
    }

    void logout()
    {
        userId = -1;
        fullName.clear();
        userName.clear();
        loggedIn = false;
    }

    int userId = -1;
    QString fullName;
    QString userName;
    bool loggedIn = false;

private:
    Session() = default;
    Session(const Session&) = delete;
    Session& operator=(const Session&) = delete;
};

#endif // SESSION_H
