#ifndef DEPARTMENTWIDGET_H
#define DEPARTMENTWIDGET_H

#include "basepage.h"

class QTableView;
class QSqlTableModel;

// 科室管理页：科室的添加和删除
class DepartmentWidget : public BasePage
{
    Q_OBJECT
public:
    explicit DepartmentWidget(QWidget* parent = nullptr);

    void refresh();

private slots:
    void addDepartment();
    void deleteDepartment();

private:
    QSqlTableModel* m_model;
    QTableView* m_view;
};

#endif // DEPARTMENTWIDGET_H
