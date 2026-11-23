#include "mainwindow.h"

#include "database.h"
#include "loginwidget.h"
#include "session.h"
#include "welcomewidget.h"

#include <QStackedWidget>

MainWindow::MainWindow()
{
    setWindowTitle(QStringLiteral("医院诊疗系统"));
    resize(800, 560);

    m_loginPage = new LoginWidget;
    m_welcomePage = new WelcomeWidget;

    m_stack = new QStackedWidget;
    m_stack->addWidget(m_loginPage);      // 0 登录
    m_welcomeIndex = m_stack->addWidget(m_welcomePage);
    setCentralWidget(m_stack);

    // 欢迎页返回则退出登录
    connect(m_welcomePage, &WelcomeWidget::backRequested, this, [this]() {
        DatabaseManager::instance().logEvent(Session::instance().userId,
            QStringLiteral("用户 [%1] 退出登录").arg(Session::instance().userName));
        Session::instance().logout();
        m_stack->setCurrentWidget(m_loginPage);
    });
    connect(m_loginPage, &LoginWidget::loginSucceeded, this, &MainWindow::goToWelcome);
}

void MainWindow::goToWelcome()
{
    m_stack->setCurrentIndex(m_welcomeIndex);
}

void MainWindow::goBack()
{
    m_stack->setCurrentIndex(m_welcomeIndex);
}
