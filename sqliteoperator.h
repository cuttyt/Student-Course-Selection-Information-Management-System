#ifndef SQLITEOPERATOR_H
#define SQLITEOPERATOR_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

// 学生信息结构体
typedef struct
{
    int id;             // 学生ID
    QString name;       // 姓名
    QString birth;      // 生日
    QString phone;      // 电话
    QString add;        // 地址
    QString cls;        // 班级
} stuDbS;

// 定义一个结构体，存储学生ID、姓名和成绩
typedef struct
{
    int studentId;   // 学生ID
    QString studentName; // 学生姓名
    double score;    // 该学生在对应课程的成绩
}StudentCourseInfo;

// 课程信息结构体
typedef struct
{
    int courseId;       // 课程编号
    QString courseName; // 课程名称
    int credit;         // 课程学分
    QString semester;   // 课程学期
    QString classroom;  // 课程教室
    int studentId;      // 关联的学生ID
    double score;       // 学生成绩
} Course;

class SqliteOperator
{
public:
    SqliteOperator();

    // 打开数据库
    bool openDb(void);
    // 创建数据表
    void createTable(void);
    // 学生数据操作
    void singleInsertData(stuDbS &singleData); // 插入单条学生数据
    void deleteData(int id); // 删除学生数据
    // 课程数据操作
    void addCourse(Course &course); // 添加课程
    void deleteCourse(int courseId);  // 删除课程
    QList<Course> getStudentCourses(int studentId); // 获取学生所有课程
    // 关闭数据库
    void closeDb(void);
    // 获取数据库连接
    QSqlDatabase getDatabase() const { return m_database; }
    // 通过课程ID获取选该课程的学生ID、姓名和成绩
    QList<StudentCourseInfo> getStudentInfoByCourseId(int courseId);

private:
    QSqlDatabase m_database;// 用于建立和数据库的连接
};

#endif // SQLITEOPERATOR_H
