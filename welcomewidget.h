#ifndef WELCOMEWIDGET_H
#define WELCOMEWIDGET_H

#include "basepage.h"

class WelcomeWidget : public BasePage
{
    Q_OBJECT
public:
    explicit WelcomeWidget(QWidget* parent = nullptr);

signals:
    void patientManagementRequested();
    void doctorManagementRequested();
    void departmentManagementRequested();
    void historyRequested();
};

#endif // WELCOMEWIDGET_H
