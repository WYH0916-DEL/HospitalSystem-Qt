#include "departmentwidget.h"

#include "database.h"
#include "session.h"

#include <QHBoxLayout>
#include <QHeaderView>
#include <QInputDialog>
#include <QMessageBox>
#include <QPushButton>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlTableModel>
#include <QTableView>
#include <QVBoxLayout>

void DepartmentWidget::refresh()
{
    m_model->select();
}

DepartmentWidget::DepartmentWidget(QWidget* parent)
    : BasePage(QStringLiteral("科室管理"), parent)
{
    m_model = new QSqlTableModel(this);
    m_model->setTable(QStringLiteral("Department"));
    m_model->setEditStrategy(QSqlTableModel::OnManualSubmit);
    m_model->setHeaderData(0, Qt::Horizontal, QStringLiteral("编号"));
    m_model->setHeaderData(1, Qt::Horizontal, QStringLiteral("科室名称"));
    m_model->select();

    QHBoxLayout* toolbar = new QHBoxLayout;
    QPushButton* addButton = new QPushButton(QStringLiteral("添加"));
    QPushButton* deleteButton = new QPushButton(QStringLiteral("删除"));
    toolbar->addWidget(addButton);
    toolbar->addWidget(deleteButton);
    toolbar->addStretch(1);

    m_view = new QTableView;
    m_view->setModel(m_model);
    m_view->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_view->setSelectionMode(QAbstractItemView::SingleSelection);
    m_view->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_view->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    QVBoxLayout* layout = new QVBoxLayout(body());
    layout->setContentsMargins(10, 8, 10, 8);
    layout->addLayout(toolbar);
    layout->addWidget(m_view);

    connect(addButton, &QPushButton::clicked, this, &DepartmentWidget::addDepartment);
    connect(deleteButton, &QPushButton::clicked, this, &DepartmentWidget::deleteDepartment);
}

void DepartmentWidget::addDepartment()
{
    bool ok = false;
    const QString name = QInputDialog::getText(this, QStringLiteral("添加科室"),
                                               QStringLiteral("科室名称："),
                                               QLineEdit::Normal, QString(), &ok);
    if (!ok || name.trimmed().isEmpty()) return;

    QSqlQuery query;
    query.prepare(QStringLiteral("SELECT COUNT(*) FROM Department WHERE NAME = ?"));
    query.addBindValue(name.trimmed());
    query.exec();
    if (query.next() && query.value(0).toInt() > 0) {
        QMessageBox::warning(this, QStringLiteral("添加失败"),
                             QStringLiteral("科室「%1」已存在").arg(name.trimmed()));
        return;
    }

    const int row = m_model->rowCount();
    m_model->insertRow(row);
    m_model->setData(m_model->index(row, 1), name.trimmed());
    if (m_model->submitAll()) {
        DatabaseManager::instance().logEvent(Session::instance().userId,
            QStringLiteral("新增科室 [%1]").arg(name.trimmed()));
        m_model->select();
    } else {
        QMessageBox::critical(this, QStringLiteral("添加失败"), m_model->lastError().text());
        m_model->revertAll();
    }
}

void DepartmentWidget::deleteDepartment()
{
    const QModelIndex index = m_view->currentIndex();
    if (!index.isValid()) {
        QMessageBox::information(this, QStringLiteral("删除"),
                                 QStringLiteral("请先选择要删除的科室"));
        return;
    }
    const QString name = m_model->data(m_model->index(index.row(), 1)).toString();

    // 有医生挂在该科室下时不允许删除
    QSqlQuery query;
    query.prepare(QStringLiteral(
        "SELECT COUNT(*) FROM Doctor WHERE DEPARTMENT_ID = ?"));
    query.addBindValue(m_model->data(m_model->index(index.row(), 0)).toInt());
    query.exec();
    if (query.next() && query.value(0).toInt() > 0) {
        QMessageBox::warning(this, QStringLiteral("无法删除"),
                             QStringLiteral("科室「%1」下还有医生，不能删除").arg(name));
        return;
    }

    const auto ret = QMessageBox::question(this, QStringLiteral("确认删除"),
        QStringLiteral("确定要删除科室「%1」吗？").arg(name),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (ret != QMessageBox::Yes) return;

    m_model->removeRow(index.row());
    if (m_model->submitAll()) {
        DatabaseManager::instance().logEvent(Session::instance().userId,
            QStringLiteral("删除科室 [%1]").arg(name));
    } else {
        QMessageBox::critical(this, QStringLiteral("删除失败"), m_model->lastError().text());
        m_model->revertAll();
    }
}
