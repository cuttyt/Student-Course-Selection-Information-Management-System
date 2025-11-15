#ifndef ADDSTUDIALOG_H
#define ADDSTUDIALOG_H

#include <QDialog>

namespace Ui {
class addStuDialog;
}

class addStuDialog : public QDialog
{
    Q_OBJECT

public:
    explicit addStuDialog(QWidget *parent = nullptr);
    ~addStuDialog();
    bool check();  // 输入内容检查
    int idIs();  // 返回id值
    QString classIs();  // 返回class值
    QString phoneIs();  // 返回电话值
    QString birthdayIs();  // 返回生日
    QString nameIs();  // 返回姓名
    QString addressIs();  // 返回住址

private slots:
    void on_pushButton_2_clicked();

    void on_pushButton_clicked();

private:
    Ui::addStuDialog *ui;
    int m_nId;  // 学号
    QString m_sName;  // 姓名
    QString m_sClass;  // 班级
    QString m_sPhone;  // 电话
    QString m_sBirth;  // 生日
    QString m_sAdd;  // 住址

};

#endif // ADDSTUDIALOG_H
