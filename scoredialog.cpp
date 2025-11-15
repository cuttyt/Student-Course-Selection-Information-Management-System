#include "scoredialog.h"
#include "ui_scoredialog.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QHeaderView>

ScoreDialog::ScoreDialog(int courseId, SqliteOperator &db, QWidget *parent)
    : QDialog(parent), m_nCourseId(courseId), m_db(db)
{
    setWindowTitle(QString("学生 %1 选课信息").arg(courseId));
    resize(700, 500);

    // 创建表格
    m_scoreTable = new QTableWidget(this);
    m_scoreTable->setColumnCount(3);
    m_scoreTable->setHorizontalHeaderLabels({"学号", "姓名", "成绩"});
    m_scoreTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_scoreTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_scoreTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_scoreTable->setSelectionMode(QAbstractItemView::SingleSelection);

    // 主布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(new QLabel(QString("课程编号 %1 的学生成绩：").arg(courseId)));
    mainLayout->addWidget(m_scoreTable);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(15);

    setLayout(mainLayout);

    // 加载数据
    loadScoreData();
}

void ScoreDialog::loadScoreData()
{
    // 清空表格
    m_scoreTable->setRowCount(0);

    // 获取课程数据
    QList<StudentCourseInfo> scoreList = m_db.getStudentInfoByCourseId(m_nCourseId);

    // // 处理无数据情况
    // if (scoreList.isEmpty()) {
    //     m_scoreTable->setRowCount(1);
    //     QTableWidgetItem *emptyItem = new QTableWidgetItem("暂无成绩");
    //     emptyItem->setTextAlignment(Qt::AlignCenter);
    //     m_scoreTable->setItem(0, 0, emptyItem);
    //     m_scoreTable->setSpan(0, 0, 1, m_scoreTable->columnCount());
    //     emptyItem->setFlags(emptyItem->flags() & ~Qt::ItemIsEditable);
    //     return;
    // }

    // 填充数据
    for (int row = 0; row < scoreList.size(); ++row) {
        StudentCourseInfo currentScore = scoreList.at(row);
        m_scoreTable->insertRow(row);

        // 创建表格项
        QTableWidgetItem *studentIdItem = new QTableWidgetItem(QString::number(currentScore.studentId));
        QTableWidgetItem *studentNameItem = new QTableWidgetItem(currentScore.studentName);
        QTableWidgetItem *scoreItem = new QTableWidgetItem(QString::number(currentScore.score, 'f', 1));

        // 设置单元格属性
        QList<QTableWidgetItem*> rowItems = {
            studentIdItem, studentNameItem, scoreItem
        };

        for (QTableWidgetItem *item : rowItems) {
            item->setFlags(item->flags() & ~Qt::ItemIsEditable);
            item->setTextAlignment(Qt::AlignCenter);
        }

        // 添加到表格
        for (int col = 0; col < rowItems.size(); ++col) {
            m_scoreTable->setItem(row, col, rowItems.at(col));
        }
    }
}
