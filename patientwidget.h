#ifndef PATIENTWIDGET_H
#define PATIENTWIDGET_H

#include "basepage.h"

#include <QSqlTableModel>
#include <QStyledItemDelegate>

class QLabel;
class QLineEdit;
class QTableView;

// 性别列代理：把数据库里的 0/1 显示成 男/女，编辑时用下拉框
class SexDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    explicit SexDelegate(QObject* parent = nullptr);

    QString displayText(const QVariant& value, const QLocale& locale) const override;
    QWidget* createEditor(QWidget* parent, const QStyleOptionViewItem& option,
                          const QModelIndex& index) const override;
    void setEditorData(QWidget* editor, const QModelIndex& index) const override;
    void setModelData(QWidget* editor, QAbstractItemModel* model,
                      const QModelIndex& index) const override;
};

// 患者管理页：查询、添加、删除、修改
class PatientWidget : public BasePage
{
    Q_OBJECT
public:
    explicit PatientWidget(QWidget* parent = nullptr);

    void refresh();   // 重新加载数据并更新状态栏

private slots:
    void search();
    void showAll();
    void addPatient();
    void editPatient();
    void deletePatient();

private:
    QVariantMap currentRowData() const;    // 当前选中行的数据
    bool patientExists(const QString& id) const;
    void applyFilter(const QString& keyword);

    QSqlTableModel* m_model;
    QTableView* m_view;
    QLineEdit* m_searchEdit;
    QLabel* m_statusLabel;
};

#endif // PATIENTWIDGET_H
