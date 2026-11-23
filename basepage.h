#ifndef BASEPAGE_H
#define BASEPAGE_H

#include <QWidget>

class QVBoxLayout;
class QToolButton;
class QLabel;

// 所有页面的基类：顶部带返回按钮、居中标题、全屏切换按钮
// 子类把具体控件添加到 body() 返回的容器里即可
class BasePage : public QWidget
{
    Q_OBJECT
public:
    explicit BasePage(const QString& title, QWidget* parent = nullptr);

    QWidget* body() const { return m_body; }

signals:
    void backRequested();
    void fullscreenToggled();

private:
    QWidget* m_body;
};

#endif // BASEPAGE_H
