#include "ButtonDelegate.h"
#include <QApplication>
#include <QStyle>

// 构造函数，初始化按钮文本
ButtonDelegate::ButtonDelegate(QObject *parent, const QString &btnText)
    : QItemDelegate(parent), m_btnText(btnText)
{
}

// 绘制按钮
void ButtonDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option,
                           const QModelIndex &index) const
{
    // 只在最后一列绘制按钮
    if (index.column() != index.model()->columnCount() - 1) {
        // 其他列使用默认绘制方式
        QItemDelegate::paint(painter, option, index);
        return;
    }

    // 构造按钮样式选项
    QStyleOptionButton btnOption;
    // 调整按钮位置，与单元格有一定边距
    btnOption.rect = option.rect.adjusted(2, 2, -2, -2);
    btnOption.text = m_btnText; // 设置按钮显示文本
    btnOption.state = QStyle::State_Enabled; // 按钮启用状态

    // 鼠标悬停时，按钮显示按下效果
    if (option.state & QStyle::State_MouseOver) {
        btnOption.state |= QStyle::State_Sunken;
    }

    // 使用系统样式绘制按钮
    QApplication::style()->drawControl(QStyle::CE_PushButton, &btnOption, painter);
}

// 处理按钮点击事件
bool ButtonDelegate::editorEvent(QEvent *event, QAbstractItemModel *model,
                                 const QStyleOptionViewItem &option, const QModelIndex &index)
{
    // 只处理最后一列的事件
    if (index.column() != model->columnCount() - 1) {
        return QItemDelegate::editorEvent(event, model, option, index);
    }

    // 处理鼠标左键释放事件
    if (event->type() == QEvent::MouseButtonRelease &&
        static_cast<QMouseEvent*>(event)->button() == Qt::LeftButton) {
        // 确定点击位置是否在按钮范围内
        QRect btnRect = option.rect.adjusted(2, 2, -2, -2);
        if (btnRect.contains(static_cast<QMouseEvent*>(event)->pos())) {
            // 获取当前行的学生学号（第一列为学号）
            int studentId = model->data(model->index(index.row(), 0)).toInt();
            // 发射按钮点击信号，传递学号
            emit btnClicked(studentId);
            return true; // 事件已处理
        }
    }

    return QItemDelegate::editorEvent(event, model, option, index);
}
