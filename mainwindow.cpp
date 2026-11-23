#include "mainwindow.h"

#include "appinfo.h"
#include "database.h"
#include "departmentwidget.h"
#include "doctorwidget.h"
#include "historywidget.h"
#include "loginwidget.h"
#include "patientwidget.h"
#include "session.h"
#include "welcomewidget.h"

#include <QLabel>
#include <QStackedWidget>
#include <QStatusBar>

// 通用接线：页面返回按钮 -> 跳到目标页（欢迎页），全屏按钮 -> 主窗口切换
template <typename Page>
void MainWindow::wirePage(Page* page, int index)
{
    connect(page, &BasePage::backRequested, this, [this, index]() {
        m_stack->setCurrentIndex(index);
    });
}

MainWindow::MainWindow()
{
    setWindowTitle(QStringLiteral("医院诊疗系统 - ") + AppInfo::developerInfo());
    resize(800, 560);

    m_loginPage = new LoginWidget;
    m_welcomePage = new WelcomeWidget;
    m_patientPage = new PatientWidget;
    m_doctorPage = new DoctorWidget;
    m_deptPage = new DepartmentWidget;
    m_historyPage = new HistoryWidget;

    m_stack = new QStackedWidget;
    m_stack->addWidget(m_loginPage);      // 0 登录
    m_welcomeIndex = m_stack->addWidget(m_welcomePage);
    m_patientIndex = m_stack->addWidget(m_patientPage);
    m_doctorIndex  = m_stack->addWidget(m_doctorPage);
    m_deptIndex    = m_stack->addWidget(m_deptPage);
    m_historyIndex = m_stack->addWidget(m_historyPage);
    setCentralWidget(m_stack);

    // 底部状态栏显示开发者信息
    statusBar()->addPermanentWidget(new QLabel(
        QStringLiteral("开发者：") + AppInfo::developerInfo()));

    // 各页面返回按钮统一回到欢迎页；欢迎页返回则退出登录
    wirePage(m_patientPage, m_welcomeIndex);
    wirePage(m_doctorPage, m_welcomeIndex);
    wirePage(m_deptPage, m_welcomeIndex);
    wirePage(m_historyPage, m_welcomeIndex);
    connect(m_welcomePage, &WelcomeWidget::backRequested, this, [this]() {
        DatabaseManager::instance().logEvent(Session::instance().userId,
            QStringLiteral("用户 [%1] 退出登录").arg(Session::instance().userName));
        Session::instance().logout();
        m_stack->setCurrentWidget(m_loginPage);
    });
    const QList<BasePage*> pages = {m_loginPage, m_welcomePage, m_patientPage,
                                    m_doctorPage, m_deptPage, m_historyPage};
    for (BasePage* page : pages) {
        connect(page, &BasePage::fullscreenToggled,
                this, &MainWindow::toggleFullscreen);
    }

    connect(m_loginPage, &LoginWidget::loginSucceeded, this, &MainWindow::goToWelcome);
    connect(m_welcomePage, &WelcomeWidget::patientManagementRequested, this, [this]() {
        m_patientPage->refresh();
        m_stack->setCurrentIndex(m_patientIndex);
    });
    connect(m_welcomePage, &WelcomeWidget::doctorManagementRequested, this, [this]() {
        m_stack->setCurrentIndex(m_doctorIndex);
    });
    connect(m_welcomePage, &WelcomeWidget::departmentManagementRequested, this, [this]() {
        m_deptPage->refresh();
        m_stack->setCurrentIndex(m_deptIndex);
    });
    connect(m_welcomePage, &WelcomeWidget::historyRequested, this, [this]() {
        m_historyPage->reload();
        m_stack->setCurrentIndex(m_historyIndex);
    });
}

void MainWindow::goToWelcome()
{
    m_stack->setCurrentIndex(m_welcomeIndex);
}

void MainWindow::goBack()
{
    m_stack->setCurrentIndex(m_welcomeIndex);
}

void MainWindow::toggleFullscreen()
{
    isFullScreen() ? showNormal() : showFullScreen();
}
