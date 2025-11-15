#ifndef ADDCOURSEDIALOG_H
#define ADDCOURSEDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QSpinBox>
#include <QPushButton>
#include <QGridLayout>
#include "sqliteoperator.h" // 包含Course结构体

class AddCourseDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AddCourseDialog(QWidget *parent = nullptr);
    ~AddCourseDialog() = default;

    // 获取输入的课程信息
    Course getCourseInfo() const { return m_course; }

private slots:
    // 确认按钮点击事件
    void onConfirmClicked();
    // 取消按钮点击事件
    void onCancelClicked();

private:
    // 输入控件
    QLineEdit *m_courseIdEdit;    // 课程ID
    QLineEdit *m_courseNameEdit;  // 课程名称
    QSpinBox *m_creditSpin;       // 学分（1-10）
    QLineEdit *m_semesterEdit;    // 学期（如“2024-2025学年第一学期”）
    QLineEdit *m_classroomEdit;   // 教室（如“教1-101”）
    QPushButton *m_confirmBtn;    // 确认按钮
    QPushButton *m_cancelBtn;     // 取消按钮

    // 存储输入的课程信息
    Course m_course;
};

#endif // ADDCOURSEDIALOG_H
