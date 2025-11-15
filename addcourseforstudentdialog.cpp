#include "AddCourseForStudentDialog.h"
#include <QMessageBox>
#include <QSqlQuery>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>

AddCourseForStudentDialog::AddCourseForStudentDialog(int studentId, SqliteOperator &db, QWidget *parent)
    : QDialog(parent), m_studentId(studentId), m_db(db)
{
    setWindowTitle("新增选课");
    resize(400, 250); // 调整窗口大小

    // 初始化验证器
    m_courseIdValidator = new QIntValidator(1, 99999, this); // 课程ID: 1-99999
    m_scoreValidator = new QDoubleValidator(0.0, 100.0, 1, this); // 成绩: 0.0-100.0，保留1位小数

    // 课程ID（整数，必填）
    QLabel *courseIdLabel = new QLabel("课程编号：");
    m_courseIdEdit = new QLineEdit;
    m_courseIdEdit->setPlaceholderText("请输入课程编号（整数）");
    m_courseIdEdit->setValidator(m_courseIdValidator);
    // 连接光标离开信号
    connect(m_courseIdEdit, &QLineEdit::editingFinished, this, &AddCourseForStudentDialog::onCourseIdEditingFinished);

    // 课程名称（自动填充，只读）
    QLabel *courseNameLabel = new QLabel("课程名称：");
    m_courseNameEdit = new QLineEdit;
    m_courseNameEdit->setReadOnly(true);
    m_courseNameEdit->setStyleSheet("background-color: #ccd1d7;");

    // 学分（自动填充，只读）
    QLabel *creditLabel = new QLabel("学分：");
    m_creditEdit = new QLineEdit;
    m_creditEdit->setReadOnly(true);
    m_creditEdit->setStyleSheet("background-color: #ccd1d7;");

    // 成绩（手动输入）
    QLabel *scoreLabel = new QLabel("成绩：");
    m_scoreEdit = new QLineEdit;
    m_scoreEdit->setPlaceholderText("请输入成绩（0.0-100.0）");
    m_scoreEdit->setValidator(m_scoreValidator);

    // 按钮（确认/取消）
    QPushButton *confirmBtn = new QPushButton("确认添加");
    QPushButton *cancelBtn = new QPushButton("取消");
    connect(confirmBtn, &QPushButton::clicked, this, &AddCourseForStudentDialog::onConfirmClicked);
    connect(cancelBtn, &QPushButton::clicked, this, &AddCourseForStudentDialog::onCancelClicked);

    //布局管理
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    QHBoxLayout *row1 = new QHBoxLayout;
    QHBoxLayout *row2 = new QHBoxLayout;
    QHBoxLayout *row3 = new QHBoxLayout;
    QHBoxLayout *row4 = new QHBoxLayout;
    QHBoxLayout *btnLayout = new QHBoxLayout;

    //添加控件
    row1->addWidget(courseIdLabel);
    row1->addWidget(m_courseIdEdit);
    row2->addWidget(courseNameLabel);
    row2->addWidget(m_courseNameEdit);
    row3->addWidget(creditLabel);
    row3->addWidget(m_creditEdit);
    row4->addWidget(scoreLabel);
    row4->addWidget(m_scoreEdit);
    btnLayout->addStretch();
    btnLayout->addWidget(confirmBtn);
    btnLayout->addWidget(cancelBtn);

    mainLayout->addLayout(row1);
    mainLayout->addLayout(row2);
    mainLayout->addLayout(row3);
    mainLayout->addLayout(row4);
    mainLayout->addStretch();
    mainLayout->addLayout(btnLayout);

    setLayout(mainLayout);
}

AddCourseForStudentDialog::~AddCourseForStudentDialog()
{
    delete m_courseIdValidator;
    delete m_scoreValidator;
}

// 光标离开课程ID输入框时触发
void AddCourseForStudentDialog::onCourseIdEditingFinished()
{
    // 清空之前的信息
    m_courseNameEdit->clear();
    m_creditEdit->clear();

    QString text = m_courseIdEdit->text();
    // 如果输入为空，直接返回
    if (text.isEmpty())
    {
        return;
    }

    // 转换为整数
    bool ok;
    int courseId = text.toInt(&ok);
    if (!ok)
    {
        QMessageBox::warning(this, "输入错误", "请输入有效的课程ID（整数）");
        return;
    }

    // 尝试加载课程信息
    if (!loadCourseInfo(courseId))
    {
        QMessageBox::information(this, "提示", QString("未找到ID为 %1 的课程").arg(courseId));
    }
}

// 从数据库加载课程信息（只加载名称和学分）
bool AddCourseForStudentDialog::loadCourseInfo(int courseId)
{
    QSqlQuery query(m_db.getDatabase());

    // 查询课程信息（只获取名称和学分）
    query.prepare("SELECT DISTINCT courseName, credit"
                  "FROM course WHERE courseId = :courseId");

    // 绑定参数
    query.bindValue(":courseId", courseId);

    // 执行查询并检查错误
    if (!query.exec()) {
        qDebug() << "查询课程失败：" << query.lastError().text();
        return false;
    }

    // 处理查询结果
    if (query.next()) {
        m_inputCourse.courseId = courseId;
        m_inputCourse.courseName = query.value(0).toString(); // 第0列：courseName
        m_inputCourse.credit = query.value(1).toInt();        // 第1列：credit

        m_inputCourse.studentId = 0; // 初始化
        m_inputCourse.score = 0.0;   // 初始化，成绩由用户手动输入

        // 更新界面显示
        m_courseNameEdit->setText(m_inputCourse.courseName);
        m_creditEdit->setText(QString::number(m_inputCourse.credit));

        return true;
    }

    return false;
}

// 检查课程是否已存在于数据库
bool AddCourseForStudentDialog::checkCourseExists(int courseId)
{
    QSqlQuery query(m_db.getDatabase());
    query.prepare("SELECT courseId FROM course WHERE courseId = :courseId");
    query.bindValue(":courseId", courseId);

    if (query.exec() && query.next())
    {
        return true; // 课程存在
    }
    return false; // 课程不存在
}

// 确认添加选课
void AddCourseForStudentDialog::onConfirmClicked()
{
    // 证课程ID
    if (m_courseIdEdit->text().isEmpty()) {
        QMessageBox::warning(this, "输入错误", "请输入课程ID！");
        m_courseIdEdit->setFocus();
        return;
    }

    int courseId = m_courseIdEdit->text().toInt();

    // 验证课程是否存在
    if (!checkCourseExists(courseId)) {
        QMessageBox::warning(this, "错误", QString("ID为 %1 的课程不存在！").arg(courseId));
        m_courseIdEdit->setFocus();
        return;
    }

    // 证课程信息是否已加载
    if (m_courseNameEdit->text().isEmpty()) {
        QMessageBox::warning(this, "错误", "请先输入有效的课程ID并离开输入框加载信息！");
        m_courseIdEdit->setFocus();
        return;
    }

    // 验证成绩
    if (m_scoreEdit->text().isEmpty()) {
        QMessageBox::warning(this, "输入错误", "请输入成绩！");
        m_scoreEdit->setFocus();
        return;
    }

    // 检查是否已选该课程
    QSqlQuery query(m_db.getDatabase());
    query.prepare("SELECT * FROM course WHERE courseId = :cid AND studentId = :sid");
    query.bindValue(":cid", courseId);
    query.bindValue(":sid", m_studentId);

    if (query.exec() && query.next()) {
        QMessageBox::warning(this, "添加失败", "该学生已选过此课程，不可重复添加！");
        return;
    }

    // 封装课程信息
    m_inputCourse.studentId = m_studentId;
    m_inputCourse.score = m_scoreEdit->text().toDouble();

    // 确认添加
    if (QMessageBox::question(this, "确认添加",
                              QString("是否为学生 %1 添加课程：%2（ID：%3）？")
                                  .arg(m_studentId).arg(m_inputCourse.courseName).arg(m_inputCourse.courseId),
                              QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
        accept();
    }
}

// 取消添加
void AddCourseForStudentDialog::onCancelClicked()
{
    reject();
}
