#ifndef STUDENT_H
#define STUDENT_H

#include "sqliteoperator.h"
#include "addcoursedialog.h"

#include <QMainWindow>
#include <QCloseEvent>
#include <QSqlDatabase>
#include <QTableView>
#include <QSqlTableModel>
#include <QSqlQueryModel>
#include <QPushButton>

namespace Ui {
class Student;
}

class Student : public QMainWindow
{
    Q_OBJECT

public:
    explicit Student(QWidget *parent = nullptr);
    ~Student();
    void addStudent();  // 添加学生
    void searchByName(QString name);  // 姓名查询功能
    void searchById(int id);  // 学号查询功能
    void deleteStudent();  // 删除学生
    void addButtonColumn(); //添加按钮
    void courseNameSearch(QString name);
    void courseIdSearch(int id);
    void addCourseButton();

protected:
    void closeEvent(QCloseEvent *event) override;  // 重载closeEvent()函数,发射信号windowClosed()

signals:
    void windowClosed();

private slots:
    void on_defaultBtn_clicked();
    void on_nameSearchBtn_clicked();
    void on_idSearchBtn_clicked();
    void on_deleteBtn_clicked();
    void on_addCourseBtn_clicked();

    void on_addStuBtn_clicked();

    void on_deleteCourseBtn_clicked();

    void on_courseNameSearch_clicked();

    void on_courseIdSearch_clicked();

    void on_courseDefauBtn_clicked();

private:
    Ui::Student *ui;
    SqliteOperator m_StuDb;

    // 学生信息相关
    QSqlTableModel *m_studentModel; // 原m_model，重命名更清晰
    QTableView *m_studentTableView; // 原m_tableView，重命名更清晰

    QSqlQueryModel *m_courseModel;  // 选课信息模型
    QTableView *m_courseTableView;  // 选课信息表格视图

    void initTabWidget();           // 初始化双选项卡布局
    void initStudentTab();          // 初始化学生信息选项卡
    void initCourseTab();           // 初始化选课信息选项卡
    void refreshCourseModel();      // 刷新选课信息数据（核心联动函数）
};

#endif // STUDENT_H
