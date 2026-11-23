#include "basepage.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QStyle>
#include <QToolButton>
#include <QVBoxLayout>

BasePage::BasePage(const QString& title, QWidget* parent)
    : QWidget(parent)
{
    // 顶部导航栏：返回 | 标题（居中） | 全屏
    QHBoxLayout* header = new QHBoxLayout;
    header->setContentsMargins(8, 4, 8, 4);

    QToolButton* backButton = new QToolButton;
    backButton->setIcon(style()->standardIcon(QStyle::SP_ArrowBack));
    backButton->setAutoRaise(true);
    backButton->setToolTip(QStringLiteral("返回"));
    connect(backButton, &QToolButton::clicked, this, &BasePage::backRequested);

    QLabel* titleLabel = new QLabel(title);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(12);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    titleLabel->setAlignment(Qt::AlignCenter);

    QToolButton* fullButton = new QToolButton;
    fullButton->setIcon(style()->standardIcon(QStyle::SP_TitleBarMaxButton));
    fullButton->setAutoRaise(true);
    fullButton->setToolTip(QStringLiteral("全屏/还原"));
    connect(fullButton, &QToolButton::clicked, this, &BasePage::fullscreenToggled);

    header->addWidget(backButton);
    header->addStretch(1);
    header->addWidget(titleLabel);
    header->addStretch(1);
    header->addWidget(fullButton);

    m_body = new QWidget;

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);
    mainLayout->addLayout(header);
    mainLayout->addWidget(m_body, 1);
}
