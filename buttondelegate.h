#ifndef BUTTONDELEGATE_H
#define BUTTONDELEGATE_H

#include <QItemDelegate>
#include <QPushButton>
#include <QModelIndex>
#include <QEvent>
#include <QMouseEvent>

// 自定义委托类，用于在表格单元格中绘制按钮
class ButtonDelegate : public QItemDelegate
{
    Q_OBJECT
public:
    // 构造函数，可指定按钮显示文本，默认“查看”
    explicit ButtonDelegate(QObject *parent = nullptr, const QString &btnText = "查看");

    // 重写paint方法，绘制按钮
    void paint(QPainter *painter, const QStyleOptionViewItem &option,
               const QModelIndex &index) const override;

    // 重写editorEvent方法，处理按钮点击事件
    bool editorEvent(QEvent *event, QAbstractItemModel *model,
                     const QStyleOptionViewItem &option, const QModelIndex &index) override;

signals:
    // 按钮点击信号，传递学生学号
    void btnClicked(int studentId);

private:
    QString m_btnText; // 按钮显示文本
};

#endif // BUTTONDELEGATE_H
