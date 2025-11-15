#include "AddCourseDialog.h"

#include <QLabel>
#include <QMessageBox>

AddCourseDialog::AddCourseDialog(QWidget *parent)
    : QDialog(parent)
{
    // 设置对话框标题和大小
    setWindowTitle("添加课程");
    setFixedSize(400, 300);

    // 初始化控件
    QLabel *courseIdLabel = new QLabel("课程ID：", this);
    m_courseIdEdit = new QLineEdit(this);
    m_courseIdEdit->setPlaceholderText("请输入整数ID（如1001）");

    QLabel *courseNameLabel = new QLabel("课程名称：", this);
    m_courseNameEdit = new QLineEdit(this);
    m_courseNameEdit->setPlaceholderText("请输入课程名称");

    QLabel *creditLabel = new QLabel("学分：", this);
    m_creditSpin = new QSpinBox(this);
    m_creditSpin->setRange(1, 10); // 学分范围限制1-10
    m_creditSpin->setValue(2);     // 默认值2

    QLabel *semesterLabel = new QLabel("学期：", this);
    m_semesterEdit = new QLineEdit(this);
    m_semesterEdit->setPlaceholderText("如“2024-2025学年春季学期”");

    QLabel *classroomLabel = new QLabel("教室：", this);
    m_classroomEdit = new QLineEdit(this);
    m_classroomEdit->setPlaceholderText("如“教1-101”");

    m_confirmBtn = new QPushButton("确认添加", this);
    m_cancelBtn = new QPushButton("取消", this);

    // 布局管理（网格布局）
    QGridLayout *layout = new QGridLayout(this);
    layout->addWidget(courseIdLabel, 0, 0, 1, 1);
    layout->addWidget(m_courseIdEdit, 0, 1, 1, 2);
    layout->addWidget(courseNameLabel, 1, 0, 1, 1);
    layout->addWidget(m_courseNameEdit, 1, 1, 1, 2);
    layout->addWidget(creditLabel, 2, 0, 1, 1);
    layout->addWidget(m_creditSpin, 2, 1, 1, 2);
    layout->addWidget(semesterLabel, 3, 0, 1, 1);
    layout->addWidget(m_semesterEdit, 3, 1, 1, 2);
    layout->addWidget(classroomLabel, 4, 0, 1, 1);
    layout->addWidget(m_classroomEdit, 4, 1, 1, 2);
    layout->addWidget(m_confirmBtn, 5, 1, 1, 1);
    layout->addWidget(m_cancelBtn, 5, 2, 1, 1);
    layout->setSpacing(20);
    layout->setContentsMargins(30, 30, 30, 30);

    // 绑定按钮点击事件
    connect(m_confirmBtn, &QPushButton::clicked, this, &AddCourseDialog::onConfirmClicked);
    connect(m_cancelBtn, &QPushButton::clicked, this, &AddCourseDialog::onCancelClicked);
}

void AddCourseDialog::onConfirmClicked()
{
    // 获取输入内容并去除空格
    QString courseIdStr = m_courseIdEdit->text().trimmed();
    QString courseName = m_courseNameEdit->text().trimmed();
    int credit = m_creditSpin->value();
    QString semester = m_semesterEdit->text().trimmed();
    QString classroom = m_classroomEdit->text().trimmed();

    // 输入校验
    // 校验课程ID（非空+整数）
    bool isIdInt;
    int courseId = courseIdStr.toInt(&isIdInt);
    if (courseIdStr.isEmpty() || !isIdInt) {
        QMessageBox::warning(this, "输入错误", "课程ID必须是整数！");
        m_courseIdEdit->setFocus();
        return;
    }
    // 校验课程名称（非空）
    if (courseName.isEmpty()) {
        QMessageBox::warning(this, "输入错误", "课程名称不能为空！");
        m_courseNameEdit->setFocus();
        return;
    }
    // 校验学期（非空）
    if (semester.isEmpty()) {
        QMessageBox::warning(this, "输入错误", "学期不能为空！");
        m_semesterEdit->setFocus();
        return;
    }
    // 校验教室（非空）
    if (classroom.isEmpty()) {
        QMessageBox::warning(this, "输入错误", "教室不能为空！");
        m_classroomEdit->setFocus();
        return;
    }

    // 存储课程信息到结构体
    m_course.courseId = courseId;
    m_course.courseName = courseName;
    m_course.credit = credit;
    m_course.semester = semester;
    m_course.classroom = classroom;
    m_course.studentId = 0; // 新增课程时暂无学生关联，studentId设为0（后续学生选课时更新）
    m_course.score = 0.0;   // 初始成绩设为0

    // 关闭对话框并返回成功状态
    accept();
}

void AddCourseDialog::onCancelClicked()
{
    // 关闭对话框并返回取消状态
    reject();
}
