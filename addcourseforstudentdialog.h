#ifndef ADDCOURSEFORSTUDENTDIALOG_H
#define ADDCOURSEFORSTUDENTDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QIntValidator>
#include <QDoubleValidator>
#include "sqliteoperator.h"

class AddCourseForStudentDialog : public QDialog
{
    Q_OBJECT
public:
    explicit AddCourseForStudentDialog(int studentId, SqliteOperator &db, QWidget *parent = nullptr);
    ~AddCourseForStudentDialog() override;

    Course getInputCourse() const { return m_inputCourse; }

private slots:
    void onConfirmClicked();
    void onCancelClicked();
    void onCourseIdEditingFinished(); // 光标离开课程ID输入框时触发

private:
    int m_studentId;
    SqliteOperator &m_db;
    Course m_inputCourse;

    // 界面控件
    QLineEdit *m_courseIdEdit;
    QLineEdit *m_courseNameEdit;
    QLineEdit *m_creditEdit;
    QLineEdit *m_scoreEdit;

    // 验证器
    QIntValidator *m_courseIdValidator;
    QDoubleValidator *m_scoreValidator;

    // 从数据库加载课程信息
    bool loadCourseInfo(int courseId);
    // 检查课程是否已存在
    bool checkCourseExists(int courseId);
};

#endif // ADDCOURSEFORSTUDENTDIALOG_H
