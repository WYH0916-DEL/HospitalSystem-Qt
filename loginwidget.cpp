#include "loginwidget.h"

#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>

LoginWidget::LoginWidget(QWidget* parent)
    : BasePage(QStringLiteral("登录"), parent)
{
    QVBoxLayout* layout = new QVBoxLayout(body());

    QLabel* welcome = new QLabel(QStringLiteral("欢迎使用医院诊疗系统"));
    QFont font = welcome->font();
    font.setPointSize(16);
    font.setBold(true);
    welcome->setFont(font);
    welcome->setAlignment(Qt::AlignCenter);

    QFormLayout* form = new QFormLayout;
    m_userEdit = new QLineEdit;
    m_userEdit->setPlaceholderText(QStringLiteral("请输入用户名"));
    m_passEdit = new QLineEdit;
    m_passEdit->setPlaceholderText(QStringLiteral("请输入密码"));
    m_passEdit->setEchoMode(QLineEdit::Password);
    form->addRow(QStringLiteral("用户名："), m_userEdit);
    form->addRow(QStringLiteral("密码："), m_passEdit);

    QPushButton* registerButton = new QPushButton(QStringLiteral("注册"));
    QPushButton* loginButton = new QPushButton(QStringLiteral("登录"));
    loginButton->setDefault(true);
    QHBoxLayout* buttons = new QHBoxLayout;
    buttons->addWidget(registerButton);
    buttons->addWidget(loginButton);

    layout->addStretch(1);
    layout->addWidget(welcome);
    layout->addSpacing(30);
    layout->addLayout(form);
    layout->addLayout(buttons);
    layout->addStretch(2);
    form->setContentsMargins(120, 0, 120, 0);
    buttons->setContentsMargins(120, 10, 120, 0);

    connect(loginButton, &QPushButton::clicked, this, &LoginWidget::tryLogin);

    // 注册功能等数据库接上后再实现，先留个空槽位
    Q_UNUSED(registerButton);
}

void LoginWidget::tryLogin()
{
    const QString username = m_userEdit->text().trimmed();
    const QString password = m_passEdit->text();

    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("登录"),
                             QStringLiteral("请输入用户名和密码"));
        return;
    }

    // TODO: 之后在这里查询数据库验证用户名密码
    emit loginSucceeded();
}
