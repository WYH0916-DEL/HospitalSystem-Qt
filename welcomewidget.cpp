#include "welcomewidget.h"

#include "appinfo.h"

#include <QGridLayout>
#include <QLabel>
#include <QPushButton>

WelcomeWidget::WelcomeWidget(QWidget* parent)
    : BasePage(QStringLiteral("欢迎"), parent)
{
    QVBoxLayout* layout = new QVBoxLayout(body());

    QLabel* tip = new QLabel(QStringLiteral("请选择要管理的功能模块"));
    tip->setAlignment(Qt::AlignCenter);
    QFont font = tip->font();
    font.setPointSize(11);
    tip->setFont(font);

    QPushButton* deptButton = new QPushButton(QStringLiteral("科室管理"));
    QPushButton* doctorButton = new QPushButton(QStringLiteral("医生管理"));
    QPushButton* patientButton = new QPushButton(QStringLiteral("患者管理"));
    QPushButton* historyButton = new QPushButton(QStringLiteral("操作记录"));

    QFont buttonFont = deptButton->font();
    buttonFont.setPointSize(14);
    for (QPushButton* btn : {deptButton, doctorButton, patientButton, historyButton}) {
        btn->setFont(buttonFont);
        btn->setMinimumSize(160, 120);
    }

    QGridLayout* grid = new QGridLayout;
    grid->setSpacing(30);
    grid->addWidget(deptButton, 0, 0);
    grid->addWidget(doctorButton, 0, 1);
    grid->addWidget(patientButton, 1, 0);
    grid->addWidget(historyButton, 1, 1);

    QLabel* devLabel = new QLabel(
        QStringLiteral("开发者：") + AppInfo::developerInfo());
    devLabel->setAlignment(Qt::AlignCenter);
    devLabel->setStyleSheet(QStringLiteral("color: #888; padding-bottom: 8px;"));

    layout->addSpacing(30);
    layout->addWidget(tip);
    layout->addStretch(1);
    layout->addLayout(grid);
    layout->addStretch(1);
    layout->addWidget(devLabel);
    layout->setContentsMargins(60, 0, 60, 0);

    connect(patientButton, &QPushButton::clicked, this, &WelcomeWidget::patientManagementRequested);
    connect(doctorButton, &QPushButton::clicked, this, &WelcomeWidget::doctorManagementRequested);
    connect(deptButton, &QPushButton::clicked, this, &WelcomeWidget::departmentManagementRequested);
    connect(historyButton, &QPushButton::clicked, this, &WelcomeWidget::historyRequested);
}
