#ifndef DOCTORWIDGET_H
#define DOCTORWIDGET_H

#include "basepage.h"

class QTableView;
class QSqlRelationalTableModel;

// 医生管理页：QSqlRelationalTableModel + QSqlRelationalDelegate
// 科室列直接以下拉框形式在表格里编辑
class DoctorWidget : public BasePage
{
    Q_OBJECT
public:
    explicit DoctorWidget(QWidget* parent = nullptr);

private slots:
    void addDoctor();
    void deleteDoctor();

private:
    QSqlRelationalTableModel* m_model;
    QTableView* m_view;
};

#endif // DOCTORWIDGET_H
