#ifndef PATIENTEDITDIALOG_H
#define PATIENTEDITDIALOG_H

#include <QDialog>
#include <QVariantMap>

class QComboBox;
class QDateEdit;
class QDoubleSpinBox;
class QLineEdit;

// 患者信息编辑对话框：添加和修改共用
class PatientEditDialog : public QDialog
{
    Q_OBJECT
public:
    explicit PatientEditDialog(QWidget* parent = nullptr);

    void setPatientData(const QVariantMap& data);   // 修改时回填
    QVariantMap patientData() const;                  // 读取编辑结果
    bool validate(QString* error) const;              // 必要字段与格式检查

private:
    QLineEdit* m_idEdit;
    QLineEdit* m_nameEdit;
    QLineEdit* m_idCardEdit;
    QComboBox* m_sexCombo;
    QDateEdit* m_dobEdit;
    QDoubleSpinBox* m_heightSpin;
    QDoubleSpinBox* m_weightSpin;
    QLineEdit* m_mobileEdit;
};

#endif // PATIENTEDITDIALOG_H
