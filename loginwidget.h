#ifndef LOGINWIDGET_H
#define LOGINWIDGET_H

#include "basepage.h"

class QLineEdit;
class QPushButton;

class LoginWidget : public BasePage
{
    Q_OBJECT
public:
    explicit LoginWidget(QWidget* parent = nullptr);

signals:
    void loginSucceeded();   // 登录成功后发给 MainWindow 切换页面

private slots:
    void tryLogin();
    void tryRegister();

private:
    QLineEdit* m_userEdit;
    QLineEdit* m_passEdit;
};

#endif // LOGINWIDGET_H
