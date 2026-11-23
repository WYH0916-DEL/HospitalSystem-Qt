#include "historywidget.h"

#include <QHeaderView>
#include <QSqlQueryModel>
#include <QTableView>
#include <QVBoxLayout>

HistoryWidget::HistoryWidget(QWidget* parent)
    : BasePage(QStringLiteral("操作记录"), parent)
{
    m_model = new QSqlQueryModel(this);

    m_view = new QTableView;
    m_view->setModel(m_model);
    m_view->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_view->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_view->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_view->setAlternatingRowColors(true);

    QVBoxLayout* layout = new QVBoxLayout(body());
    layout->setContentsMargins(10, 8, 10, 8);
    layout->addWidget(m_view);

    reload();
}

void HistoryWidget::reload()
{
    m_model->setQuery(QStringLiteral(
        "SELECT h.ID AS 序号, u.USERNAME AS 操作人, h.EVENT AS 操作内容,"
        " h.TIMESTAMP AS 时间 FROM History h"
        " LEFT JOIN User u ON h.USER_ID = u.ID ORDER BY h.ID DESC"));
}
