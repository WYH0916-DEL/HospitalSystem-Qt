#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QStackedWidget;
class LoginWidget;
class WelcomeWidget;

// 主窗口：用 QStackedWidget 管理登录、欢迎等页面
class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    MainWindow();

private slots:
    void goToWelcome();
    void goBack();

private:
    QStackedWidget* m_stack;
    LoginWidget* m_loginPage;
    WelcomeWidget* m_welcomePage;

    int m_welcomeIndex;
};

#endif // MAINWINDOW_H
