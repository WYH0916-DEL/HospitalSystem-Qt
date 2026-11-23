#include "loginwidget.h"

#include "appinfo.h"
#include "database.h"
#include "session.h"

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

    QLabel* devLabel = new QLabel(QStringLiteral("开发者：") + AppInfo::developerInfo());
    devLabel->setAlignment(Qt::AlignCenter);
    devLabel->setStyleSheet(QStringLiteral("color: #888;"));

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
    layout->addSpacing(20);
    layout->addWidget(devLabel);
    layout->addSpacing(30);
    layout->addLayout(form);
    layout->addLayout(buttons);
    layout->addStretch(2);
    // 整体居中：给表单和按钮加左右留白
    form->setContentsMargins(120, 0, 120, 0);
    buttons->setContentsMargins(120, 10, 120, 0);

    connect(loginButton, &QPushButton::clicked, this, &LoginWidget::tryLogin);
    connect(registerButton, &QPushButton::clicked, this, &LoginWidget::tryRegister);
    connect(m_passEdit, &QLineEdit::returnPressed, this, &LoginWidget::tryLogin);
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

    QString fullName;
    int userId = -1;
    if (!DatabaseManager::instance().verifyLogin(username, password, &fullName, &userId)) {
        QMessageBox::warning(this, QStringLiteral("登录失败"),
                             QStringLiteral("用户名或密码错误，请重新输入"));
        m_passEdit->clear();
        m_passEdit->setFocus();
        return;
    }

    Session::instance().login(userId, fullName, username);
    DatabaseManager::instance().logEvent(userId,
        QStringLiteral("用户 [%1] 登录系统").arg(username));

    m_passEdit->clear();
    emit loginSucceeded();
}

void LoginWidget::tryRegister()
{
    const QString username = m_userEdit->text().trimmed();
    const QString password = m_passEdit->text();

    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("注册"),
                             QStringLiteral("请先在上方输入要注册的用户名和密码"));
        return;
    }

    QString error;
    if (!DatabaseManager::instance().registerUser(username, username, password, &error)) {
        QMessageBox::warning(this, QStringLiteral("注册失败"), error);
        return;
    }
    QMessageBox::information(this, QStringLiteral("注册成功"),
                             QStringLiteral("注册成功，请使用新账号登录"));
}
