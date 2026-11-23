#include "patientwidget.h"

#include "database.h"
#include "patienteditdialog.h"
#include "session.h"

#include <QComboBox>
#include <QDateTime>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlRecord>
#include <QTableView>
#include <QVBoxLayout>

// ---------- SexDelegate ----------

SexDelegate::SexDelegate(QObject* parent)
    : QStyledItemDelegate(parent)
{
}

QString SexDelegate::displayText(const QVariant& value, const QLocale&) const
{
    return value.toInt() == 1 ? QStringLiteral("女") : QStringLiteral("男");
}

QWidget* SexDelegate::createEditor(QWidget* parent, const QStyleOptionViewItem&,
                                   const QModelIndex&) const
{
    QComboBox* combo = new QComboBox(parent);
    combo->addItem(QStringLiteral("男"), 0);
    combo->addItem(QStringLiteral("女"), 1);
    return combo;
}

void SexDelegate::setEditorData(QWidget* editor, const QModelIndex& index) const
{
    QComboBox* combo = qobject_cast<QComboBox*>(editor);
    if (combo)
        combo->setCurrentIndex(index.data(Qt::EditRole).toInt() == 1 ? 1 : 0);
}

void SexDelegate::setModelData(QWidget* editor, QAbstractItemModel* model,
                                 const QModelIndex& index) const
{
    QComboBox* combo = qobject_cast<QComboBox*>(editor);
    if (combo)
        model->setData(index, combo->currentData(), Qt::EditRole);
}

// ---------- PatientWidget ----------

PatientWidget::PatientWidget(QWidget* parent)
    : BasePage(QStringLiteral("患者管理"), parent)
{
    m_model = new QSqlTableModel(this);
    m_model->setTable(QStringLiteral("Patient"));
    m_model->setEditStrategy(QSqlTableModel::OnManualSubmit);
    m_model->setHeaderData(0, Qt::Horizontal, QStringLiteral("患者ID"));
    m_model->setHeaderData(1, Qt::Horizontal, QStringLiteral("身份证号"));
    m_model->setHeaderData(2, Qt::Horizontal, QStringLiteral("姓名"));
    m_model->setHeaderData(3, Qt::Horizontal, QStringLiteral("性别"));
    m_model->setHeaderData(4, Qt::Horizontal, QStringLiteral("出生日期"));
    m_model->setHeaderData(5, Qt::Horizontal, QStringLiteral("身高(米)"));
    m_model->setHeaderData(6, Qt::Horizontal, QStringLiteral("体重(公斤)"));
    m_model->setHeaderData(7, Qt::Horizontal, QStringLiteral("手机号"));
    m_model->setHeaderData(8, Qt::Horizontal, QStringLiteral("年龄"));
    m_model->setHeaderData(9, Qt::Horizontal, QStringLiteral("创建时间"));
    m_model->select();

    // 工具栏全部用代码添加控件
    QHBoxLayout* toolbar = new QHBoxLayout;
    m_searchEdit = new QLineEdit;
    m_searchEdit->setPlaceholderText(QStringLiteral("输入姓名 / ID / 手机号 关键字"));
    m_searchEdit->setClearButtonEnabled(true);
    m_searchEdit->setMinimumWidth(220);
    QPushButton* searchButton = new QPushButton(QStringLiteral("查找"));
    QPushButton* addButton = new QPushButton(QStringLiteral("添加"));
    QPushButton* deleteButton = new QPushButton(QStringLiteral("删除"));
    QPushButton* editButton = new QPushButton(QStringLiteral("修改"));
    QPushButton* allButton = new QPushButton(QStringLiteral("显示全部"));

    toolbar->addWidget(m_searchEdit);
    toolbar->addWidget(searchButton);
    toolbar->addWidget(addButton);
    toolbar->addWidget(deleteButton);
    toolbar->addWidget(editButton);
    toolbar->addWidget(allButton);
    toolbar->addStretch(1);

    m_view = new QTableView;
    m_view->setModel(m_model);
    m_view->setItemDelegateForColumn(3, new SexDelegate(m_view));   // SEX 列用自定义代理
    m_view->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_view->setSelectionMode(QAbstractItemView::SingleSelection);
    m_view->setEditTriggers(QAbstractItemView::NoEditTriggers);     // 编辑走“修改”按钮弹对话框
    m_view->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_view->setAlternatingRowColors(true);

    m_statusLabel = new QLabel;
    m_statusLabel->setStyleSheet(QStringLiteral("color: #666; padding: 4px;"));

    QVBoxLayout* layout = new QVBoxLayout(body());
    layout->setContentsMargins(10, 8, 10, 4);
    layout->addLayout(toolbar);
    layout->addWidget(m_view);
    layout->addWidget(m_statusLabel);

    connect(searchButton, &QPushButton::clicked, this, &PatientWidget::search);
    connect(allButton, &QPushButton::clicked, this, &PatientWidget::showAll);
    connect(addButton, &QPushButton::clicked, this, &PatientWidget::addPatient);
    connect(editButton, &QPushButton::clicked, this, &PatientWidget::editPatient);
    connect(deleteButton, &QPushButton::clicked, this, &PatientWidget::deletePatient);
    connect(m_view, &QTableView::doubleClicked, this, [this](const QModelIndex&) {
        editPatient();
    });
    connect(m_searchEdit, &QLineEdit::returnPressed, this, &PatientWidget::search);

    refresh();
}

void PatientWidget::refresh()
{
    m_model->select();
    m_statusLabel->setText(QStringLiteral("共 %1 条患者记录").arg(m_model->rowCount()));
}

void PatientWidget::applyFilter(const QString& keyword)
{
    if (keyword.isEmpty()) {
        m_model->setFilter(QString());
    } else {
        const QString like = QStringLiteral("'%") + keyword + QStringLiteral("%'");
        m_model->setFilter(QStringLiteral(
            "NAME LIKE %1 OR ID LIKE %1 OR MOBILEPHONE LIKE %1").arg(like));
    }
    m_model->select();

    if (keyword.isEmpty()) {
        m_statusLabel->setText(QStringLiteral("共 %1 条患者记录").arg(m_model->rowCount()));
        return;
    }
    if (m_model->rowCount() == 0) {
        m_statusLabel->setText(QStringLiteral("未找到匹配「%1」的记录，可点击「显示全部」返回")
                               .arg(keyword));
    } else {
        m_statusLabel->setText(QStringLiteral("共找到 %1 条匹配「%2」的记录")
                               .arg(m_model->rowCount()).arg(keyword));
    }
}

void PatientWidget::search()
{
    const QString keyword = m_searchEdit->text().trimmed();
    applyFilter(keyword);
}

void PatientWidget::showAll()
{
    m_searchEdit->clear();
    applyFilter(QString());
}

bool PatientWidget::patientExists(const QString& id) const
{
    QSqlQuery query;
    query.prepare(QStringLiteral("SELECT COUNT(*) FROM Patient WHERE ID = ?"));
    query.addBindValue(id);
    query.exec();
    return query.next() && query.value(0).toInt() > 0;
}

QVariantMap PatientWidget::currentRowData() const
{
    QVariantMap map;
    const QModelIndex index = m_view->currentIndex();
    if (!index.isValid()) return map;
    const QSqlRecord record = m_model->record(index.row());
    for (int i = 0; i < record.count(); ++i)
        map.insert(record.fieldName(i), record.value(i));
    return map;
}

void PatientWidget::addPatient()
{
    PatientEditDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("添加患者"));
    if (dialog.exec() != QDialog::Accepted) return;

    const QVariantMap data = dialog.patientData();
    const QString id = data.value(QStringLiteral("ID")).toString();

    // 新增前检查主键是否重复
    if (patientExists(id)) {
        QMessageBox::warning(this, QStringLiteral("添加失败"),
                             QStringLiteral("已存在ID为 %1 的患者，请更换ID").arg(id));
        return;
    }

    QSqlQuery query;
    query.prepare(QStringLiteral(
        "INSERT INTO Patient (ID, ID_CARD, NAME, SEX, DOB, HEIGHT, WEIGHT,"
        " MOBILEPHONE, AGE, CREATEDTIMESTAMP) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?)"));
    query.addBindValue(id);
    query.addBindValue(data.value(QStringLiteral("ID_CARD")));
    query.addBindValue(data.value(QStringLiteral("NAME")));
    query.addBindValue(data.value(QStringLiteral("SEX")));
    query.addBindValue(data.value(QStringLiteral("DOB")));
    query.addBindValue(data.value(QStringLiteral("HEIGHT")));
    query.addBindValue(data.value(QStringLiteral("WEIGHT")));
    query.addBindValue(data.value(QStringLiteral("MOBILEPHONE")));
    query.addBindValue(data.value(QStringLiteral("AGE")));
    query.addBindValue(QDateTime::currentDateTime().toString(
                           QStringLiteral("yyyy-MM-dd HH:mm:ss")));
    if (!query.exec()) {
        QMessageBox::critical(this, QStringLiteral("添加失败"),
                              QStringLiteral("数据库写入失败：%1").arg(query.lastError().text()));
        return;
    }

    DatabaseManager::instance().logEvent(Session::instance().userId,
        QStringLiteral("新增患者 [%1] %2").arg(id, data.value(QStringLiteral("NAME")).toString()));
    refresh();
    QMessageBox::information(this, QStringLiteral("添加成功"),
                             QStringLiteral("患者 %1 已添加").arg(
                                 data.value(QStringLiteral("NAME")).toString()));
}

void PatientWidget::editPatient()
{
    const QVariantMap oldData = currentRowData();
    if (oldData.isEmpty()) {
        QMessageBox::information(this, QStringLiteral("修改"),
                                 QStringLiteral("请先在列表中选择一条患者记录"));
        return;
    }

    PatientEditDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("修改患者信息"));
    dialog.setPatientData(oldData);
    if (dialog.exec() != QDialog::Accepted) return;

    const QVariantMap data = dialog.patientData();
    const QString id = data.value(QStringLiteral("ID")).toString();

    QSqlQuery query;
    query.prepare(QStringLiteral(
        "UPDATE Patient SET ID_CARD=?, NAME=?, SEX=?, DOB=?, HEIGHT=?,"
        " WEIGHT=?, MOBILEPHONE=?, AGE=? WHERE ID=?"));
    query.addBindValue(data.value(QStringLiteral("ID_CARD")));
    query.addBindValue(data.value(QStringLiteral("NAME")));
    query.addBindValue(data.value(QStringLiteral("SEX")));
    query.addBindValue(data.value(QStringLiteral("DOB")));
    query.addBindValue(data.value(QStringLiteral("HEIGHT")));
    query.addBindValue(data.value(QStringLiteral("WEIGHT")));
    query.addBindValue(data.value(QStringLiteral("MOBILEPHONE")));
    query.addBindValue(data.value(QStringLiteral("AGE")));
    query.addBindValue(id);
    if (!query.exec()) {
        QMessageBox::critical(this, QStringLiteral("修改失败"),
                              QStringLiteral("数据库更新失败：%1").arg(query.lastError().text()));
        return;
    }

    DatabaseManager::instance().logEvent(Session::instance().userId,
        QStringLiteral("修改患者 [%1] 的信息").arg(id));
    refresh();   // 修改后刷新 TableView，保证界面和数据库一致
    QMessageBox::information(this, QStringLiteral("修改成功"),
                             QStringLiteral("患者 %1 的信息已更新").arg(
                                 data.value(QStringLiteral("NAME")).toString()));
}

void PatientWidget::deletePatient()
{
    const QVariantMap data = currentRowData();
    if (data.isEmpty()) {
        QMessageBox::information(this, QStringLiteral("删除"),
                                 QStringLiteral("请先在列表中选择一条患者记录"));
        return;
    }

    const QString id = data.value(QStringLiteral("ID")).toString();
    const QString name = data.value(QStringLiteral("NAME")).toString();

    // 删除前必须确认
    const auto ret = QMessageBox::question(this, QStringLiteral("确认删除"),
        QStringLiteral("确定要删除患者 %1（ID：%2）吗？\n删除后不可恢复。").arg(name, id),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (ret != QMessageBox::Yes) return;

    QSqlQuery query;
    query.prepare(QStringLiteral("DELETE FROM Patient WHERE ID = ?"));
    query.addBindValue(id);
    if (!query.exec()) {
        QMessageBox::critical(this, QStringLiteral("删除失败"),
                              QStringLiteral("数据库删除失败：%1").arg(query.lastError().text()));
        return;
    }

    DatabaseManager::instance().logEvent(Session::instance().userId,
        QStringLiteral("删除患者 [%1] %2").arg(id, name));
    refresh();
    QMessageBox::information(this, QStringLiteral("删除成功"),
                             QStringLiteral("患者 %1 已删除").arg(name));
}
