#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QStackedWidget;
class LoginWidget;
class WelcomeWidget;
class PatientWidget;
class DoctorWidget;
class DepartmentWidget;
class HistoryWidget;

// 主窗口：用 QStackedWidget 管理登录、欢迎、患者/医生/科室/记录等页面
class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    MainWindow();

private slots:
    void goToWelcome();
    void goBack();
    void toggleFullscreen();

private:
    template <typename Page>
    void wirePage(Page* page, int index);

    QStackedWidget* m_stack;
    LoginWidget* m_loginPage;
    WelcomeWidget* m_welcomePage;
    PatientWidget* m_patientPage;
    DoctorWidget* m_doctorPage;
    DepartmentWidget* m_deptPage;
    HistoryWidget* m_historyPage;

    int m_welcomeIndex;
    int m_patientIndex;
    int m_doctorIndex;
    int m_deptIndex;
    int m_historyIndex;
};

#endif // MAINWINDOW_H
