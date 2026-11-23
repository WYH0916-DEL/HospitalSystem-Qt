#include "patienteditdialog.h"

#include <QComboBox>
#include <QDateEdit>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpression>
#include <QVBoxLayout>

PatientEditDialog::PatientEditDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle(QStringLiteral("编辑患者信息"));
    setMinimumWidth(360);

    QVBoxLayout* layout = new QVBoxLayout(this);

    QFormLayout* form = new QFormLayout;
    m_idEdit = new QLineEdit;
    m_idEdit->setPlaceholderText(QStringLiteral("如 P20240007"));
    m_nameEdit = new QLineEdit;
    m_idCardEdit = new QLineEdit;
    m_idCardEdit->setPlaceholderText(QStringLiteral("18位身份证号"));
    m_idCardEdit->setMaxLength(18);

    m_sexCombo = new QComboBox;
    m_sexCombo->addItem(QStringLiteral("男"), 0);
    m_sexCombo->addItem(QStringLiteral("女"), 1);

    m_dobEdit = new QDateEdit(QDate(2000, 1, 1));
    m_dobEdit->setDisplayFormat(QStringLiteral("yyyy-MM-dd"));
    m_dobEdit->setCalendarPopup(true);
    m_dobEdit->setMaximumDate(QDate::currentDate());

    m_heightSpin = new QDoubleSpinBox;
    m_heightSpin->setRange(0.5, 2.5);
    m_heightSpin->setDecimals(2);
    m_heightSpin->setSuffix(QStringLiteral(" 米"));
    m_heightSpin->setValue(1.70);

    m_weightSpin = new QDoubleSpinBox;
    m_weightSpin->setRange(1.0, 300.0);
    m_weightSpin->setDecimals(1);
    m_weightSpin->setSuffix(QStringLiteral(" 公斤"));
    m_weightSpin->setValue(60.0);

    m_mobileEdit = new QLineEdit;
    m_mobileEdit->setPlaceholderText(QStringLiteral("11位手机号"));
    m_mobileEdit->setMaxLength(11);

    form->addRow(QStringLiteral("ID："), m_idEdit);
    form->addRow(QStringLiteral("姓名："), m_nameEdit);
    form->addRow(QStringLiteral("身份证："), m_idCardEdit);
    form->addRow(QStringLiteral("性别："), m_sexCombo);
    form->addRow(QStringLiteral("出生日期："), m_dobEdit);
    form->addRow(QStringLiteral("身高："), m_heightSpin);
    form->addRow(QStringLiteral("体重："), m_weightSpin);
    form->addRow(QStringLiteral("手机号："), m_mobileEdit);

    QPushButton* saveButton = new QPushButton(QStringLiteral("保存"));
    QPushButton* cancelButton = new QPushButton(QStringLiteral("取消"));
    saveButton->setDefault(true);
    QHBoxLayout* buttons = new QHBoxLayout;
    buttons->addStretch(1);
    buttons->addWidget(saveButton);
    buttons->addWidget(cancelButton);

    layout->addLayout(form);
    layout->addLayout(buttons);

    connect(saveButton, &QPushButton::clicked, this, [this]() {
        QString error;
        if (!validate(&error)) {
            QMessageBox::warning(this, QStringLiteral("输入有误"), error);
            return;
        }
        accept();
    });
    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
}

void PatientEditDialog::setPatientData(const QVariantMap& data)
{
    m_idEdit->setText(data.value(QStringLiteral("ID")).toString());
    m_idEdit->setEnabled(false);   // 主键不允许修改
    m_nameEdit->setText(data.value(QStringLiteral("NAME")).toString());
    m_idCardEdit->setText(data.value(QStringLiteral("ID_CARD")).toString());
    m_sexCombo->setCurrentIndex(data.value(QStringLiteral("SEX")).toInt() == 1 ? 1 : 0);
    const QDate dob = QDate::fromString(data.value(QStringLiteral("DOB")).toString(),
                                        QStringLiteral("yyyy-MM-dd"));
    if (dob.isValid()) m_dobEdit->setDate(dob);
    m_heightSpin->setValue(data.value(QStringLiteral("HEIGHT")).toDouble());
    m_weightSpin->setValue(data.value(QStringLiteral("WEIGHT")).toDouble());
    m_mobileEdit->setText(data.value(QStringLiteral("MOBILEPHONE")).toString());
}

QVariantMap PatientEditDialog::patientData() const
{
    QVariantMap map;
    map.insert(QStringLiteral("ID"), m_idEdit->text().trimmed());
    map.insert(QStringLiteral("NAME"), m_nameEdit->text().trimmed());
    map.insert(QStringLiteral("ID_CARD"), m_idCardEdit->text().trimmed());
    map.insert(QStringLiteral("SEX"), m_sexCombo->currentData().toInt());
    map.insert(QStringLiteral("DOB"), m_dobEdit->date().toString(QStringLiteral("yyyy-MM-dd")));
    map.insert(QStringLiteral("HEIGHT"), m_heightSpin->value());
    map.insert(QStringLiteral("WEIGHT"), m_weightSpin->value());
    map.insert(QStringLiteral("MOBILEPHONE"), m_mobileEdit->text().trimmed());
    const int age = QDate::currentDate().year() - m_dobEdit->date().year();
    map.insert(QStringLiteral("AGE"), age);
    return map;
}

bool PatientEditDialog::validate(QString* error) const
{
    if (m_idEdit->text().trimmed().isEmpty()) {
        if (error) *error = QStringLiteral("患者ID不能为空");
        return false;
    }
    if (m_nameEdit->text().trimmed().isEmpty()) {
        if (error) *error = QStringLiteral("姓名不能为空");
        return false;
    }
    // 身份证：18位，前17位数字，最后一位数字或X
    static const QRegularExpression idCardRe(
        QStringLiteral("^\\d{17}[0-9Xx]$"));
    if (!idCardRe.match(m_idCardEdit->text().trimmed()).hasMatch()) {
        if (error) *error = QStringLiteral("身份证号格式不正确，应为18位（末位可为X）");
        return false;
    }
    // 手机号：11位数字，以1开头
    static const QRegularExpression mobileRe(QStringLiteral("^1\\d{10}$"));
    if (!mobileRe.match(m_mobileEdit->text().trimmed()).hasMatch()) {
        if (error) *error = QStringLiteral("手机号格式不正确，应为11位数字");
        return false;
    }
    return true;
}
