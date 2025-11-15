#include "addstudialog.h"
#include "ui_addstudialog.h"

#include <QRegularExpression>
#include <QDate>
#include <QMessageBox>

addStuDialog::addStuDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::addStuDialog)
{
    ui->setupUi(this);
    setWindowTitle(tr("添加学生"));
}

addStuDialog::~addStuDialog()
{
    delete ui;
}

bool addStuDialog::check()
{
    // 从界面获取输入并去除首尾空格
    QString t_sName = ui->nameLineEdit->text().trimmed();
    QString t_idInput = ui->idLineEdit->text().trimmed();
    QString t_sBirth = ui->birthLineEdit->text().trimmed();
    QString t_sAdd = ui->addLineEdit->text().trimmed();
    QString t_sClass = ui->classLineEdit->text().trimmed();
    QString t_sPhone = ui->phoneLineEdit->text().trimmed();

    // 检查所有字段是否为空
    if (t_sName.isEmpty() || t_idInput.isEmpty() || t_sBirth.isEmpty() ||
        t_sAdd.isEmpty() || t_sClass.isEmpty() || t_sPhone.isEmpty()) {
        QMessageBox::warning(this, tr("警告"), tr("所有字段不能为空"), tr("确认"));
        return false;
    }

    // 姓名验证：仅限制最大长度
    if (t_sName.length() > 100) {
        QMessageBox::warning(this, tr("警告"), tr("姓名长度不能超过100个字符"), tr("确认"));
        ui->nameLineEdit->setFocus();
        return false;
    }

    // 学号验证（int类型专用验证）
    bool conversionOk;
    int t_nId = t_idInput.toInt(&conversionOk);  // 转换为整数并检查是否成功

    // 验证1：是否能成功转换为整数
    if (!conversionOk) {
        QMessageBox::warning(this, tr("警告"), tr("学号必须是整数，不能包含非数字字符"), tr("确认"));
        ui->idLineEdit->setFocus();
        return false;
    }

    // 验证2：是否为9位数字（范围检查）
    // 9位数字的范围是 100000000 到 999999999
    if (t_nId < 100000000 || t_nId > 999999999) {
        QMessageBox::warning(this, tr("警告"), tr("学号必须是9位数字"), tr("确认"));
        ui->idLineEdit->setFocus();
        return false;
    }

    // 班级验证：6位数字
    QRegularExpression classRegex("^\\d{6}$");
    if (!classRegex.match(t_sClass).hasMatch()) {
        QMessageBox::warning(this, tr("警告"), tr("班级必须是6位数字"), tr("确认"));
        ui->classLineEdit->setFocus();
        return false;
    }

    // 生日验证：8位有效日期
    QRegularExpression birthRegex("^\\d{8}$");
    if (!birthRegex.match(t_sBirth).hasMatch()) {
        QMessageBox::warning(this, tr("警告"), tr("生日必须是8位数字（格式：YYYYMMDD）"), tr("确认"));
        ui->birthLineEdit->setFocus();
        return false;
    }

    // 解析生日为年、月、日
    bool yearOk, monthOk, dayOk;
    int year = t_sBirth.mid(0, 4).toInt(&yearOk);
    int month = t_sBirth.mid(4, 2).toInt(&monthOk);
    int day = t_sBirth.mid(6, 2).toInt(&dayOk);

    if (!yearOk || !monthOk || !dayOk) {
        QMessageBox::warning(this, tr("警告"), tr("生日格式不正确"), tr("确认"));
        ui->birthLineEdit->setFocus();
        return false;
    }

    QDate birthDate(year, month, day);
    if (!birthDate.isValid() || year < 1900 || birthDate > QDate::currentDate()) {
        QMessageBox::warning(this, tr("警告"), tr("生日无效或不符合逻辑"), tr("确认"));
        ui->birthLineEdit->setFocus();
        return false;
    }

    // 住址验证：仅限制最大长度
    if (t_sAdd.length() > 500) {
        QMessageBox::warning(this, tr("警告"), tr("住址长度不能超过500个字符"), tr("确认"));
        ui->addLineEdit->setFocus();
        return false;
    }

    // 电话号码验证：11位中国号码
    QRegularExpression phoneRegex("^1[3-9]\\d{9}$");
    if (!phoneRegex.match(t_sPhone).hasMatch()) {
        QMessageBox::warning(this, tr("警告"), tr("请输入有效的11位手机号码"), tr("确认"));
        ui->phoneLineEdit->setFocus();
        return false;
    }

    // 所有验证通过后，赋值给成员变量
    m_sName = t_sName;
    m_nId = t_nId;
    m_sBirth = t_sBirth;
    m_sAdd = t_sAdd;
    m_sClass = t_sClass;
    m_sPhone = t_sPhone;

    return true;
}

void addStuDialog::on_pushButton_2_clicked()
{
    reject();
}

int addStuDialog::idIs()
{
    return m_nId;
}

QString addStuDialog::classIs()
{
    return m_sClass;
}

QString addStuDialog::birthdayIs()
{
    return m_sBirth;
}

QString addStuDialog::phoneIs()
{
    return m_sPhone;
}

QString addStuDialog::nameIs()
{
    return m_sName;
}

QString addStuDialog::addressIs()
{
    return m_sAdd;
}

void addStuDialog::on_pushButton_clicked()
{
    if(check())
    {
        accept();
    }
}

