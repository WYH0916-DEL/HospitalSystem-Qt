#include "doctorwidget.h"

#include "database.h"
#include "session.h"

#include <QDateTime>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QPushButton>
#include <QSqlError>
#include <QSqlRelationalDelegate>
#include <QSqlRelationalTableModel>
#include <QTableView>
#include <QVBoxLayout>

DoctorWidget::DoctorWidget(QWidget* parent)
    : BasePage(QStringLiteral("医生管理"), parent)
{
    m_model = new QSqlRelationalTableModel(this);
    m_model->setTable(QStringLiteral("Doctor"));
    m_model->setRelation(3, QSqlRelation(QStringLiteral("Department"),
                                         QStringLiteral("ID"),
                                         QStringLiteral("NAME")));
    m_model->setEditStrategy(QSqlTableModel::OnManualSubmit);
    m_model->setHeaderData(0, Qt::Horizontal, QStringLiteral("编号"));
    m_model->setHeaderData(1, Qt::Horizontal, QStringLiteral("工号"));
    m_model->setHeaderData(2, Qt::Horizontal, QStringLiteral("姓名"));
    m_model->setHeaderData(3, Qt::Horizontal, QStringLiteral("所属科室"));
    m_model->select();

    QHBoxLayout* toolbar = new QHBoxLayout;
    QPushButton* addButton = new QPushButton(QStringLiteral("添加"));
    QPushButton* deleteButton = new QPushButton(QStringLiteral("删除"));
    QPushButton* saveButton = new QPushButton(QStringLiteral("保存修改"));
    toolbar->addWidget(addButton);
    toolbar->addWidget(deleteButton);
    toolbar->addWidget(saveButton);
    toolbar->addStretch(1);

    m_view = new QTableView;
    m_view->setModel(m_model);
    // 关系代理：编辑 DEPARTMENT_ID 列时弹出科室下拉框
    m_view->setItemDelegate(new QSqlRelationalDelegate(m_view));
    m_view->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_view->setSelectionMode(QAbstractItemView::SingleSelection);
    m_view->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_view->setAlternatingRowColors(true);

    QVBoxLayout* layout = new QVBoxLayout(body());
    layout->setContentsMargins(10, 8, 10, 8);
    layout->addLayout(toolbar);
    layout->addWidget(m_view);

    connect(addButton, &QPushButton::clicked, this, &DoctorWidget::addDoctor);
    connect(deleteButton, &QPushButton::clicked, this, &DoctorWidget::deleteDoctor);
    connect(saveButton, &QPushButton::clicked, this, [this]() {
        if (m_model->submitAll()) {
            DatabaseManager::instance().logEvent(Session::instance().userId,
                                               QStringLiteral("修改医生信息"));
            QMessageBox::information(this, QStringLiteral("保存"), QStringLiteral("修改已保存"));
        } else {
            QMessageBox::critical(this, QStringLiteral("保存失败"), m_model->lastError().text());
        }
    });
}

void DoctorWidget::addDoctor()
{
    const int row = m_model->rowCount();
    if (!m_model->insertRow(row)) {
        QMessageBox::warning(this, QStringLiteral("添加失败"), m_model->lastError().text());
        return;
    }
    // 默认给一个新工号，用户直接在表格里改
    m_model->setData(m_model->index(row, 1),
                     QStringLiteral("D%1").arg(QDateTime::currentDateTime().toString(
                                                   QStringLiteral("yyMMddhhmm"))));
    m_view->setCurrentIndex(m_model->index(row, 1));
    m_view->edit(m_model->index(row, 1));
}

void DoctorWidget::deleteDoctor()
{
    const QModelIndex index = m_view->currentIndex();
    if (!index.isValid()) {
        QMessageBox::information(this, QStringLiteral("删除"),
                                 QStringLiteral("请先选择要删除的医生"));
        return;
    }
    const QString name = m_model->data(m_model->index(index.row(), 2)).toString();
    const auto ret = QMessageBox::question(this, QStringLiteral("确认删除"),
        QStringLiteral("确定要删除医生 %1 吗？").arg(name),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (ret != QMessageBox::Yes) return;

    m_model->removeRow(index.row());
    if (!m_model->submitAll()) {
        QMessageBox::critical(this, QStringLiteral("删除失败"), m_model->lastError().text());
        m_model->revertAll();
    } else {
        DatabaseManager::instance().logEvent(Session::instance().userId,
            QStringLiteral("删除医生 [%1]").arg(name));
    }
}
