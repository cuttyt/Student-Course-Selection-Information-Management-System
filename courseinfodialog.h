#ifndef COURSEINFODIALOG_H
#define COURSEINFODIALOG_H

#include <QDialog>
#include <QTableWidget>
#include "sqliteoperator.h"

#include "AddCourseForStudentDialog.h"

class CourseInfoDialog : public QDialog
{
    Q_OBJECT
public:
    explicit CourseInfoDialog(int studentId, SqliteOperator &db, QWidget *parent = nullptr);
    ~CourseInfoDialog() = default;

private slots:
    void onAddCourseClicked();
    void onDeleteCourseClicked();

private:
    int m_studentId;
    SqliteOperator &m_db;
    QTableWidget *m_courseTable;
    QPushButton *m_addBtn;
    QPushButton *m_deleteBtn;

    void loadCourseData();
};

#endif // COURSEINFODIALOG_H
