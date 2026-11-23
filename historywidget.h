#ifndef HISTORYWIDGET_H
#define HISTORYWIDGET_H

#include "basepage.h"

class QSqlQueryModel;
class QTableView;

// 操作记录页：用 QSqlQueryModel 展示 History 表（关联用户名）
class HistoryWidget : public BasePage
{
    Q_OBJECT
public:
    explicit HistoryWidget(QWidget* parent = nullptr);

public slots:
    void reload();

private:
    QSqlQueryModel* m_model;
    QTableView* m_view;
};

#endif // HISTORYWIDGET_H
