#include "welcomewidget.h"

#include <QGridLayout>
#include <QLabel>
#include <QPushButton>

WelcomeWidget::WelcomeWidget(QWidget* parent)
    : BasePage(QStringLiteral("欢迎"), parent)
{
    QVBoxLayout* layout = new QVBoxLayout(body());

    QLabel* tip = new QLabel(QStringLiteral("请选择要管理的功能模块"));
    tip->setAlignment(Qt::AlignCenter);

    QPushButton* deptButton = new QPushButton(QStringLiteral("科室管理"));
    QPushButton* doctorButton = new QPushButton(QStringLiteral("医生管理"));
    QPushButton* patientButton = new QPushButton(QStringLiteral("患者管理"));

    QFont buttonFont = deptButton->font();
    buttonFont.setPointSize(14);
    for (QPushButton* btn : {deptButton, doctorButton, patientButton}) {
        btn->setFont(buttonFont);
        btn->setMinimumSize(160, 120);
    }

    QGridLayout* grid = new QGridLayout;
    grid->setSpacing(30);
    grid->addWidget(deptButton, 0, 0);
    grid->addWidget(doctorButton, 0, 1);
    grid->addWidget(patientButton, 0, 2);

    layout->addSpacing(40);
    layout->addWidget(tip);
    layout->addStretch(1);
    layout->addLayout(grid);
    layout->addStretch(1);
    layout->setContentsMargins(60, 0, 60, 0);

    connect(patientButton, &QPushButton::clicked, this, &WelcomeWidget::patientManagementRequested);
    connect(doctorButton, &QPushButton::clicked, this, &WelcomeWidget::doctorManagementRequested);
    connect(deptButton, &QPushButton::clicked, this, &WelcomeWidget::departmentManagementRequested);
}
