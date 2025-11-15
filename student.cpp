#include "student.h"
#include "ui_student.h"
#include "addstudialog.h"
#include "ButtonDelegate.h"
#include "CourseInfoDialog.h"
#include "ScoreDialog.h"

#include <QMessageBox>
#include <QTabWidget>
#include <QHeaderView>
#include <QSqlQuery>

Student::Student(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Student)
    , m_studentModel(nullptr)
    , m_studentTableView(nullptr)
    , m_courseModel(nullptr)
    , m_courseTableView(nullptr)
{
    ui->setupUi(this);
    setWindowTitle("学生信息管理");
    resize(850, 700);

    // 初始化数据库
    if (!m_StuDb.openDb())
    {
        QMessageBox::critical(this, "错误", "数据库连接失败，程序将退出");
        close();
        return;
    }
    m_StuDb.createTable();

    // 初始化双选项卡
    initTabWidget();

    // 确保按钮在顶层显示
    ui->defaultBtn->raise();
    ui->idSearchBtn->raise();
    ui->nameSearchBtn->raise();
    ui->addStuBtn->raise();
    ui->deleteBtn->raise();
}

Student::~Student()
{
    delete m_studentModel;
    delete m_studentTableView;
    delete m_courseModel;
    delete m_courseTableView;
    delete ui;
    m_StuDb.closeDb();
}

void Student::initTabWidget()
{
    QTabWidget *tabWidget = new QTabWidget(this);
    tabWidget->setGeometry(50, 120, 750, 500);

    // 初始化两个选项卡
    initStudentTab();
    initCourseTab();

    // 添加选项卡
    tabWidget->addTab(m_studentTableView, "学生信息管理");
    tabWidget->addTab(m_courseTableView, "选课信息查看");
}

void Student::initStudentTab()
{
    m_studentTableView = new QTableView();
    m_studentTableView->setFixedSize(730, 480);
    m_studentTableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_studentTableView->horizontalHeader()->setStretchLastSection(true);

    // 初始化学生模型
    m_studentModel = new QSqlTableModel(this, m_StuDb.getDatabase());
    m_studentModel->setTable("student");
    m_studentModel->setEditStrategy(QSqlTableModel::OnFieldChange);
    m_studentModel->select();

    // 设置表头
    m_studentModel->setHeaderData(0, Qt::Horizontal, "学号");
    m_studentModel->setHeaderData(1, Qt::Horizontal, "姓名");
    m_studentModel->setHeaderData(2, Qt::Horizontal, "生日");
    m_studentModel->setHeaderData(3, Qt::Horizontal, "班级");
    m_studentModel->setHeaderData(4, Qt::Horizontal, "电话");
    m_studentModel->setHeaderData(5, Qt::Horizontal, "地址");

    // 添加选课按钮列
    m_studentModel->insertColumn(m_studentModel->columnCount());
    m_studentModel->setHeaderData(m_studentModel->columnCount() - 1, Qt::Horizontal, "选课");

    // 设置委托和表格属性
    m_studentTableView->setModel(m_studentModel);
    ButtonDelegate *btnDelegate = new ButtonDelegate(m_studentTableView,tr("查看选课"));
    m_studentTableView->setItemDelegate(btnDelegate);
    m_studentTableView->setColumnWidth(m_studentModel->columnCount() - 1, 50);
    m_studentTableView->resizeColumnsToContents();

    // 选课按钮点击事件
    connect(btnDelegate, &ButtonDelegate::btnClicked, this, [this](int studentId)
    {
        CourseInfoDialog dlg(studentId, m_StuDb, this);
        dlg.exec();
        refreshCourseModel(); // 刷新选课信息
    });
}

void Student::initCourseTab()
{
    m_courseTableView = new QTableView();
    m_courseTableView->setFixedSize(730, 480);
    m_courseTableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_courseTableView->horizontalHeader()->setStretchLastSection(true);
    m_courseTableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);

    // 初始化选课模型
    m_courseModel = new QSqlQueryModel(this);
    refreshCourseModel(); // 加载课程基础数据

    // 绑定模型并适配列宽
    m_courseTableView->setModel(m_courseModel);
    m_courseTableView->resizeColumnsToContents();
}

void Student::addCourseButton()
{
    // 检查按钮列是否存在（目标：第6列，索引为5），不存在则插入
    const int buttonColumnIndex = 5; // 按钮列固定在第6列（0开始计数：0-4是课程信息，5是按钮）
    if (m_courseModel->columnCount() <= buttonColumnIndex)
    {
        m_courseModel->insertColumn(buttonColumnIndex); // 插入按钮列

        // 重新设置按钮列表头文本（防止查询后表头丢失）
        m_courseModel->setHeaderData(buttonColumnIndex, Qt::Horizontal, "学生成绩");

        // 重新绑定按钮委托（确保按钮可点击，先移除旧委托避免重复绑定）
        m_courseTableView->setItemDelegateForColumn(buttonColumnIndex, nullptr); // 清除旧委托
        ButtonDelegate *scoreBtnDelegate = new ButtonDelegate(m_courseTableView,tr("查看成绩"));
        m_courseTableView->setItemDelegateForColumn(buttonColumnIndex, scoreBtnDelegate);

        // 固定按钮列宽度（避免适配时变窄）
        m_courseTableView->setColumnWidth(buttonColumnIndex, 120);

        // 重新绑定按钮点击事件（确保点击有效）
        connect(scoreBtnDelegate, &ButtonDelegate::btnClicked, this, [this](int courseId)
        {
            // 显示成绩对话框
            ScoreDialog dlg(courseId, m_StuDb);
            dlg.exec();
        });
    }
}

void Student::refreshCourseModel()
{
    if (!m_courseModel) return;

    // 执行课程查询逻辑
    QString sql = QString(R"(
        SELECT
            c.courseId AS 课程ID,
            c.courseName AS 课程名称,
            c.credit AS 学分,
            c.semester AS 学期,
            c.classroom AS 教室
        FROM course c
        GROUP BY c.courseId, c.courseName, c.credit, c.semester, c.classroom
        ORDER BY c.courseId
    )");
    m_courseModel->setQuery(sql, m_StuDb.getDatabase());

    // 错误处理
    if (m_courseModel->lastError().isValid())
    {
        QMessageBox::critical(this, "查询错误",
                              QString("选课信息加载失败：%1").arg(m_courseModel->lastError().text()));
        return;
    }

    addCourseButton();

    // 适配其他列宽
    m_courseTableView->resizeColumnsToContents();
}

void Student::closeEvent(QCloseEvent *t_pEvent)
{
    emit windowClosed();
    QWidget::closeEvent(t_pEvent);
}

void Student::addStudent()
{
    addStuDialog t_StuDlg;
    if(t_StuDlg.exec() == QDialog::Accepted)
    {
        int newId = t_StuDlg.idIs();

        // 检查学号是否存在
        QSqlQuery query(m_StuDb.getDatabase());
        query.prepare("SELECT id FROM student WHERE id = ?");
        query.addBindValue(newId);
        if (query.exec() && query.next())
        {
            QMessageBox::warning(this, "添加失败",
                                 QString("学号 %1 已存在").arg(newId));
            return;
        }

        // 确认添加
        int t_iRet = QMessageBox::question(this, "确认", "是否确认添加？",
                                           QMessageBox::Yes, QMessageBox::No);
        if(t_iRet == QMessageBox::Yes)
        {
            stuDbS AddStu;
            AddStu.id = newId;
            AddStu.name = t_StuDlg.nameIs();
            AddStu.birth = t_StuDlg.birthdayIs();
            AddStu.cls = t_StuDlg.classIs();
            AddStu.phone = t_StuDlg.phoneIs();
            AddStu.add = t_StuDlg.addressIs();

            m_StuDb.singleInsertData(AddStu);
            m_studentModel->select();
            refreshCourseModel(); // 刷新选课表
            addButtonColumn(); // 重新添加按钮列
            QMessageBox::information(this, "成功", "学生信息添加成功");
        }
    }
}

void Student::searchById(int id)
{
    m_studentModel->setFilter(QString("id = %1").arg(id));
    if (!m_studentModel->select())
    {
        QMessageBox::critical(this, "查询失败",
                              QString("学号查询出错: %1").arg(m_studentModel->lastError().text()));
    }
    else if (m_studentModel->rowCount() == 0)
    {
        QMessageBox::information(this, "查询结果",
                                 QString("未找到学号为 %1 的学生").arg(id));
    }
    addButtonColumn(); // 重新添加按钮列
}

void Student::searchByName(QString name)
{
    if (name.isEmpty())
    {
        QMessageBox::warning(this, "输入警告", "请输入姓名关键词");
        return;
    }
    QString filter = QString("name LIKE '%%1%'").arg(name.replace("'", "''"));
    m_studentModel->setFilter(filter);
    if (!m_studentModel->select())
    {
        QMessageBox::critical(this, "查询失败",
                              QString("姓名查询出错: %1").arg(m_studentModel->lastError().text()));
    }
    else if (m_studentModel->rowCount() == 0)
    {
        QMessageBox::information(this, "查询结果",
                                 QString("未找到姓名包含 '%1' 的学生").arg(name));
    }
    addButtonColumn(); // 重新添加按钮列
}

void Student::on_defaultBtn_clicked()
{
    m_studentModel->setFilter("");
    if (!m_studentModel->select())
    {
        QMessageBox::critical(this, "重置失败",
                              QString("无法加载全部数据: %1").arg(m_studentModel->lastError().text()));
    }
    refreshCourseModel(); // 刷新选课表
    addButtonColumn(); // 重新添加按钮列
    ui->searchlineEdit->clear();
}

void Student::on_nameSearchBtn_clicked()
{
    QString name = ui->searchlineEdit->text().trimmed();
    if (name.isEmpty())
    {
        QMessageBox::warning(this, "输入警告", "请输入姓名");
        ui->searchlineEdit->setFocus();
        return;
    }
    if (name.length() > 100)
    {
        QMessageBox::warning(this, "长度限制", "姓名长度不能超过100个字符");
        ui->searchlineEdit->setFocus();
    }
    else
    {
        searchByName(name);
    }
}

void Student::on_idSearchBtn_clicked()
{
    QString t_sId = ui->searchlineEdit->text().trimmed();
    if (t_sId.isEmpty())
    {
        QMessageBox::warning(this, "输入警告", "请输入学号");
        ui->searchlineEdit->setFocus();
        return;
    }

    bool conversionOk;
    int t_nId = t_sId.toInt(&conversionOk);
    if (!conversionOk)
    {
        QMessageBox::warning(this, "格式错误", "学号必须是整数");
        ui->searchlineEdit->setFocus();
    }
    else
    {
        searchById(t_nId);
    }
}

void Student::deleteStudent()
{
    QString t_sId = ui->deleteLineEdit->text().trimmed();
    if (t_sId.isEmpty())
    {
        QMessageBox::warning(this, "输入警告", "请输入学号");
        ui->deleteLineEdit->setFocus();
        return;
    }

    bool conversionOk;
    int t_nId = t_sId.toInt(&conversionOk);
    if (!conversionOk)
    {
        QMessageBox::warning(this, "格式错误", "学号必须是整数");
        ui->deleteLineEdit->setFocus();
        return;
    }

    // 检查学号是否存在
    bool exists = false;
    QSqlQuery query(m_StuDb.getDatabase());
    query.prepare("SELECT id FROM student WHERE id = ?");
    query.addBindValue(t_nId);
    if (query.exec() && query.next())
    {
        exists = true;
    }
    else
    {
        QMessageBox::information(this, "提示",
                                 QString("学号 %1 不存在，请检查输入").arg(t_nId));
        ui->deleteLineEdit->setFocus();
        return;
    }

    // 确认删除
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "确认删除",
                                  QString("确定要删除学号为 %1 的学生信息吗？\n"
                                          "此操作将同时删除该学生的选课记录。").arg(t_nId),
                                  QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes)
    {
        m_StuDb.deleteData(t_nId);
        m_studentModel->select();
        refreshCourseModel(); // 刷新选课表
        addButtonColumn(); // 重新添加按钮列
        ui->deleteLineEdit->clear();
    }
}

void Student::on_deleteBtn_clicked()
{
    deleteStudent();
}

void Student::on_addCourseBtn_clicked()
{
    AddCourseDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        Course newCourse = dlg.getCourseInfo();

        // 校验课程ID唯一性（避免重复添加同一课程）
        QSqlQuery query(m_StuDb.getDatabase());
        query.prepare("SELECT courseId FROM course WHERE courseId = :courseId");
        query.bindValue(":courseId", newCourse.courseId);
        if (query.exec() && query.next())
        {
            QMessageBox::warning(this, "添加失败",
                                 QString("课程ID %1 已存在！").arg(newCourse.courseId));
            return;
        }

        // 确认添加
        if (QMessageBox::question(this, "确认添加",
                                  QString("是否添加课程：%1（ID：%2）？").arg(newCourse.courseName).arg(newCourse.courseId),
                                  QMessageBox::Yes | QMessageBox::No) != QMessageBox::Yes)
        {
            return;
        }

        m_StuDb.addCourse(newCourse);

        // 刷新选课信息表
        refreshCourseModel();
        QMessageBox::information(this, "添加成功",
                                 QString("课程 %1 添加成功！").arg(newCourse.courseName));
    }

}

// 添加学生
void Student::on_addStuBtn_clicked()
{
    addStudent();
}


void Student::on_deleteCourseBtn_clicked()
{
    // 获取输入的课程ID
    QString courseIdStr = ui->deleteCourseEdit->text().trimmed();
    if (courseIdStr.isEmpty())
    {
        QMessageBox::warning(this, "输入错误", "请输入要删除的课程ID！");
        ui->deleteCourseEdit->setFocus();
        return;
    }

    // 验课程ID是否为整数
    bool isIdInt;
    int courseId = courseIdStr.toInt(&isIdInt);
    if (!isIdInt)
    {
        QMessageBox::warning(this, "输入错误", "课程ID必须是整数！");
        ui->deleteCourseEdit->setFocus();
        return;
    }

    // 校验课程是否存在
    QSqlQuery query(m_StuDb.getDatabase());
    query.prepare("SELECT courseName FROM course WHERE courseId = :courseId");
    query.bindValue(":courseId", courseId);

    if (!query.exec())
    {
        QMessageBox::critical(this, "查询错误",
                              QString("查询课程失败：%1").arg(query.lastError().text()));
        return;
    }

    if (!query.next())
    {
        QMessageBox::information(this, "删除失败",
                                 QString("课程ID %1 不存在！").arg(courseId));
        ui->deleteCourseEdit->clear();
        ui->deleteCourseEdit->setFocus();
        return;
    }

    // 获取课程名称用于确认信息
    QString courseName = query.value(0).toString();

    // 确认删除（提示风险）
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "确认删除",
                                  QString("确定要删除课程【%1】（ID：%2）吗？\n"
                                          "此操作将同时删除所有学生的该课程选课记录！")
                                      .arg(courseName).arg(courseId),
                                  QMessageBox::Yes | QMessageBox::No, QMessageBox::No);

    if (reply != QMessageBox::Yes)
    {
        return; // 用户取消删除
    }

    // 执行删除操作
    m_StuDb.deleteCourse(courseId);

    // 刷新课程信息表
    refreshCourseModel();

    // 清理界面并提示成功
    ui->deleteCourseEdit->clear();
    QMessageBox::information(this, "删除成功",
                             QString("课程【%1】（ID：%2）已成功删除！").arg(courseName).arg(courseId));
}

void Student::addButtonColumn()
{
    // 先移除可能存在的旧按钮列
    if (m_studentModel->columnCount() > 6)
    { // 假设原始列数是6
        m_studentModel->removeColumn(6);
    }

    // 插入新的按钮列
    m_studentModel->insertColumn(6); // 明确指定在第6列（0开始计数）
    m_studentModel->setHeaderData(6, Qt::Horizontal, "选课");

    // 设置按钮委托
    ButtonDelegate *btnDelegate = new ButtonDelegate(m_studentTableView, tr("查看选课"));
    m_studentTableView->setItemDelegateForColumn(6, btnDelegate);
    m_studentTableView->setColumnWidth(6, 120);

    // 绑定按钮点击事件
    connect(btnDelegate, &ButtonDelegate::btnClicked, this, [this](int studentId)
    {
        CourseInfoDialog dlg(studentId, m_StuDb, this);
        dlg.exec();
        refreshCourseModel();
    });
}

void Student::courseIdSearch(int id)
{
    QString sql = QString(R"(
        SELECT
            c.courseId AS 课程ID,
            c.courseName AS 课程名称,
            c.credit AS 学分,
            c.semester AS 学期,
            c.classroom AS 教室
        FROM course c WHERE courseId = %1
        GROUP BY c.courseId, c.courseName, c.credit, c.semester, c.classroom
        ORDER BY c.courseId
    )").arg(id);
    m_courseModel->setQuery(sql, m_StuDb.getDatabase());
    addCourseButton();

    if(m_courseModel->lastError().isValid())
    {
        QMessageBox::critical(this, "查询失败",
                              QString("课程编号查询出错: %1").arg(m_courseModel->lastError().text()));
    }
    else if(m_courseModel->rowCount() == 0)
    {
        QMessageBox::information(this, "查询结果",
                                 QString("未找到编号为 %1 的课程").arg(id));
    }
}

void Student::courseNameSearch(QString name)
{
    if (name.isEmpty())
    {
        QMessageBox::warning(this, "输入警告", "请输入姓名关键词");
        return;
    }
    QString sql = QString(R"(
        SELECT
            c.courseId AS 课程ID,
            c.courseName AS 课程名称,
            c.credit AS 学分,
            c.semester AS 学期,
            c.classroom AS 教室
        FROM course c WHERE courseName LIKE '%1'
        GROUP BY c.courseId, c.courseName, c.credit, c.semester, c.classroom
        ORDER BY c.courseId
    )").arg("%"+name+"%");
    m_courseModel->setQuery(sql, m_StuDb.getDatabase());
    addCourseButton();

    if (m_courseModel->lastError().isValid())
    {
        QMessageBox::critical(this, "查询失败",
                              QString("姓名查询出错: %1").arg(m_courseModel->lastError().text()));
    }
    else if (m_courseModel->rowCount() == 0)
    {
        QMessageBox::information(this, "查询结果",
                                 QString("未找到名称包含 '%1' 的课程").arg(name));
    }
}

void Student::on_courseNameSearch_clicked()
{
    QString name = ui->courseSearchEdit->text().trimmed();
    if (name.isEmpty())
    {
        QMessageBox::warning(this, "输入警告", "请输入课程名称");
        ui->courseSearchEdit->setFocus();
        return;
    }
    if (name.length() > 100)
    {
        QMessageBox::warning(this, "长度限制", "课程名称长度不能超过100个字符");
        ui->courseSearchEdit->setFocus();
    }
    else
    {
        courseNameSearch(name);
    }
}


void Student::on_courseIdSearch_clicked()
{
    QString t_sId = ui->courseSearchEdit->text().trimmed();
    if (t_sId.isEmpty())
    {
        QMessageBox::warning(this, "输入警告", "请输入课程编号");
        ui->courseSearchEdit->setFocus();
        return;
    }

    bool conversionOk;
    int t_nId = t_sId.toInt(&conversionOk);
    if (!conversionOk)
    {
        QMessageBox::warning(this, "格式错误", "编号必须是整数");
        ui->courseSearchEdit->setFocus();
    }
    else
    {
        courseIdSearch(t_nId);
    }
}

void Student::on_courseDefauBtn_clicked()
{
    refreshCourseModel();
    ui->courseSearchEdit->clear();
}

