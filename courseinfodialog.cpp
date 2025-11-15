#include "CourseInfoDialog.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QHeaderView>

CourseInfoDialog::CourseInfoDialog(int studentId, SqliteOperator &db, QWidget *parent)
    : QDialog(parent), m_studentId(studentId), m_db(db)
{
    setWindowTitle(QString("学生 %1 选课信息").arg(studentId));
    resize(700, 500);

    // 创建按钮
    m_addBtn = new QPushButton("新增选课");
    m_deleteBtn = new QPushButton("删除选课");
    m_deleteBtn->setEnabled(false);

    // 连接信号槽
    connect(m_addBtn, &QPushButton::clicked, this, &CourseInfoDialog::onAddCourseClicked);
    connect(m_deleteBtn, &QPushButton::clicked, this, &CourseInfoDialog::onDeleteCourseClicked);

    // 按钮布局
    QHBoxLayout *btnLayout = new QHBoxLayout;
    btnLayout->addStretch();
    btnLayout->addWidget(m_addBtn);
    btnLayout->addWidget(m_deleteBtn);
    btnLayout->setSpacing(15);

    // 创建表格
    m_courseTable = new QTableWidget(this);
    m_courseTable->setColumnCount(6);
    m_courseTable->setHorizontalHeaderLabels({
        "课程编号", "课程名称", "学分", "学期", "教室", "成绩"
    });
    m_courseTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_courseTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_courseTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_courseTable->setSelectionMode(QAbstractItemView::SingleSelection);

    // 表格选中状态变化时更新删除按钮状态
    connect(m_courseTable, &QTableWidget::itemSelectionChanged, this, [this]() {
        m_deleteBtn->setEnabled(!m_courseTable->selectedItems().isEmpty());
    });

    // 主布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(new QLabel(QString("学号 %1 学生的选课信息：").arg(studentId)));
    mainLayout->addLayout(btnLayout);
    mainLayout->addWidget(m_courseTable);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(15);

    setLayout(mainLayout);

    // 加载数据
    loadCourseData();
}

void CourseInfoDialog::loadCourseData()
{
    // 清空表格
    m_courseTable->setRowCount(0);

    // 获取课程数据
    QList<Course> courseList = m_db.getStudentCourses(m_studentId);

    // 处理无数据情况
    if (courseList.isEmpty()) {
        m_courseTable->setRowCount(1);
        QTableWidgetItem *emptyItem = new QTableWidgetItem("当前学生暂无选课记录");
        emptyItem->setTextAlignment(Qt::AlignCenter);
        m_courseTable->setItem(0, 0, emptyItem);
        m_courseTable->setSpan(0, 0, 1, m_courseTable->columnCount());
        emptyItem->setFlags(emptyItem->flags() & ~Qt::ItemIsEditable);
        return;
    }

    // 填充数据
    for (int row = 0; row < courseList.size(); ++row)
    {
        Course currentCourse = courseList.at(row);
        m_courseTable->insertRow(row);

        // 创建表格项
        QTableWidgetItem *courseIdItem = new QTableWidgetItem(QString::number(currentCourse.courseId));
        QTableWidgetItem *courseNameItem = new QTableWidgetItem(currentCourse.courseName);
        QTableWidgetItem *creditItem = new QTableWidgetItem(QString::number(currentCourse.credit));
        QTableWidgetItem *semesterItem = new QTableWidgetItem(currentCourse.semester);
        QTableWidgetItem *classroomItem = new QTableWidgetItem(currentCourse.classroom);
        QTableWidgetItem *scoreItem;

        // 处理成绩显示
        if (currentCourse.score <= 0 || currentCourse.score > 100)
        {
            scoreItem = new QTableWidgetItem("--");
        }
        else
        {
            scoreItem = new QTableWidgetItem(QString::number(currentCourse.score, 'f', 1));
        }

        // 设置单元格属性
        QList<QTableWidgetItem*> rowItems =
        {
            courseIdItem, courseNameItem, creditItem,
            semesterItem, classroomItem, scoreItem
        };

        for (QTableWidgetItem *item : rowItems)
        {
            item->setFlags(item->flags() & ~Qt::ItemIsEditable);
            item->setTextAlignment(Qt::AlignCenter);
        }

        // 添加到表格
        for (int col = 0; col < rowItems.size(); ++col)
        {
            m_courseTable->setItem(row, col, rowItems.at(col));
        }
    }
}

void CourseInfoDialog::onAddCourseClicked()
{
    AddCourseForStudentDialog dlg(m_studentId, m_db, this);
    if (dlg.exec() == QDialog::Accepted)
    {
        Course newCourse = dlg.getInputCourse();
        m_db.addCourse(newCourse);
        loadCourseData();
        QMessageBox::information(this, "添加成功",
                                 QString("已为学生 %1 添加课程：%2").arg(m_studentId).arg(newCourse.courseName));
    }
}

void CourseInfoDialog::onDeleteCourseClicked()
{
    QList<QTableWidgetItem *> selectedItems = m_courseTable->selectedItems();
    if (selectedItems.isEmpty()) {
        QMessageBox::warning(this, "操作错误", "请先选中要删除的选课记录！");
        return;
    }

    // 获取选中的课程ID和名称
    int courseId = selectedItems.at(0)->text().toInt();
    QString courseName = selectedItems.at(1)->text();

    // 确认删除
    if (QMessageBox::question(this, "确认删除",
                              QString("确定要删除学生 %1 的选课记录：%2（ID：%3）吗？")
                                  .arg(m_studentId).arg(courseName).arg(courseId),
                              QMessageBox::Yes | QMessageBox::No) != QMessageBox::Yes) {
        return;
    }

    // 执行删除
    QSqlQuery query(m_db.getDatabase());
    query.prepare("DELETE FROM course WHERE courseId = :cid AND studentId = :sid");
    query.bindValue(":cid", courseId);
    query.bindValue(":sid", m_studentId);

    if (query.exec()) {
        QMessageBox::information(this, "删除成功", "选课记录已删除");
        loadCourseData(); // 刷新表格
    } else {
        QMessageBox::critical(this, "删除失败",
                              QString("删除失败：%1").arg(query.lastError().text()));
    }
}
