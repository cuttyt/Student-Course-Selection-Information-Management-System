#ifndef SCOREDIALOG_H
#define SCOREDIALOG_H

#include "sqliteoperator.h"

#include <QDialog>
#include <QTableWidget>

namespace Ui {
class ScoreDialog;
}

class ScoreDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ScoreDialog(int courseId, SqliteOperator &db, QWidget *parent = nullptr);
    ~ScoreDialog() = default;

    void loadScoreData();  // 加载成绩数据

private:
    Ui::ScoreDialog *ui;
    int m_nCourseId;
    SqliteOperator &m_db;
    QTableWidget *m_scoreTable;
};

#endif // SCOREDIALOG_H
