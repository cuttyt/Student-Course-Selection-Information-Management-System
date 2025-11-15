#include "sqliteoperator.h"

SqliteOperator::SqliteOperator()
{
    // 检查是否已有数据库连接
    if (QSqlDatabase::contains("qt_sql_default_connection"))
    {
        m_database = QSqlDatabase::database("qt_sql_default_connection");
    }
    else
    {
        // 建立和SQLite数据库的连接
        m_database = QSqlDatabase::addDatabase("QSQLITE");
        // 设置数据库文件的路径和名称
        m_database.setDatabaseName("./stuDatabase.db");
    }
}

// 打开数据库连接
bool SqliteOperator::openDb()
{
    // 尝试打开数据库
    if (!m_database.open())
    {
        // 打开失败，输出错误信息
        qDebug() << "Error: Failed to connect database." << m_database.lastError();
        return false;
    }

    // 打开成功
    return true;
}

// 创建数据表：包括学生表(student)和课程表(course)
void SqliteOperator::createTable()
{
    // SQL查询对象，用于执行SQL语句
    QSqlQuery sqlQuery;

    // 创建学生表
    // 检查student表是否已存在
    sqlQuery.exec("SELECT name FROM sqlite_master WHERE type='table' AND name='student'");
    if (sqlQuery.next()) {
        qDebug() << "Student table already exists!";
    }
    else
    {
        // 构建创建学生表的SQL语句
        QString createStudentSql = QString("CREATE TABLE student ("
                                           "id INT PRIMARY KEY NOT NULL, "       // 学生ID，主键
                                           "name TEXT NOT NULL, "                // 姓名
                                           "birth TEXT NOT NULL,"                // 出生日期
                                           "cls TEXT NOT NULL,"                  // 班级
                                           "phone TEXT NOT NULL,"                // 电话
                                           "address TEXT NOT NULL)");            // 地址
        sqlQuery.prepare(createStudentSql);

        // 执行SQL语句
        if(!sqlQuery.exec())
        {
            qDebug() << "Error: Fail to create student table. " << sqlQuery.lastError();
        }
        else
        {
            qDebug() << "Student table created!";
        }
    }

    // 创建课程表
    // 检查course表是否已存在
    sqlQuery.exec("SELECT name FROM sqlite_master WHERE type='table' AND name='course'");
    if (sqlQuery.next())
    {
        qDebug() << "Course table already exists!";
    }
    else
    {
        // 构建创建课程表的SQL语句
        // 使用courseId和studentId作为联合主键，确保一名学生不会重复选同一门课
        // 外键关联student表的id字段，并设置级联删除（当学生记录被删除时，其课程记录也会被删除）
        QString createCourseSql = QString("CREATE TABLE course ("
                                          "courseId INT NOT NULL, "        // 课程编号
                                          "courseName TEXT NOT NULL, "     // 课程名称
                                          "credit INT NOT NULL, "          // 学分
                                          "semester TEXT NOT NULL, "       // 学期
                                          "classroom TEXT NOT NULL, "      // 教室
                                          "studentId INT NOT NULL, "       // 关联的学生ID
                                          "score REAL, "                   // 成绩，可为空
                                          "PRIMARY KEY (courseId, studentId), "  // 联合主键
                                          "FOREIGN KEY (studentId) REFERENCES student(id) ON DELETE CASCADE)");  // 外键约束
        sqlQuery.prepare(createCourseSql);

        // 执行SQL语句
        if(!sqlQuery.exec())
        {
            qDebug() << "Error: Fail to create course table. " << sqlQuery.lastError();
        }
        else
        {
            qDebug() << "Course table created!";
        }
    }
}

// 插入单条学生数据到student表
void SqliteOperator::singleInsertData(stuDbS &singledb)
{
    QSqlQuery sqlQuery;
    // 准备插入SQL语句，使用参数绑定方式防止SQL注入
    sqlQuery.prepare("INSERT INTO student VALUES(:id,:name,:birth,:cls,:phone,:address)");
    // 绑定参数
    sqlQuery.bindValue(":id", singledb.id);
    sqlQuery.bindValue(":name", singledb.name);
    sqlQuery.bindValue(":birth", singledb.birth);
    sqlQuery.bindValue(":cls", singledb.cls);
    sqlQuery.bindValue(":phone", singledb.phone);
    sqlQuery.bindValue(":address", singledb.add);

    // 执行插入
    if(!sqlQuery.exec())
    {
        qDebug() << "Error: Fail to insert data. " << sqlQuery.lastError();
    }
}

// 删除学生数据
void SqliteOperator::deleteData(int id)
{
    QSqlQuery sqlQuery;
    // 准备删除SQL语句
    sqlQuery.prepare("DELETE FROM student WHERE id = :id");
    // 绑定参数
    sqlQuery.bindValue(":id", id);

    // 执行删除
    if(!sqlQuery.exec())
    {
        qDebug()<<sqlQuery.lastError();
    }
    else
    {
        qDebug()<<"Deleted data successfully!";
    }
}

//向course表添加课程信息
void SqliteOperator::addCourse(Course &course)
{
    QSqlQuery sqlQuery;
    // 准备插入课程SQL语句
    sqlQuery.prepare("INSERT INTO course VALUES(:courseId, :courseName, :credit, :semester, :classroom, :studentId, :score)");
    // 绑定参数
    sqlQuery.bindValue(":courseId", course.courseId);
    sqlQuery.bindValue(":courseName", course.courseName);
    sqlQuery.bindValue(":credit", course.credit);
    sqlQuery.bindValue(":semester", course.semester);
    sqlQuery.bindValue(":classroom", course.classroom);
    sqlQuery.bindValue(":studentId", course.studentId);
    sqlQuery.bindValue(":score", course.score);

    // 执行插入
    if(!sqlQuery.exec())
    {
        qDebug() << "Error: Fail to add course. " << sqlQuery.lastError();
    }
    else
    {
        qDebug() << "Course added successfully!";
    }
}

//获取指定学生的所有课程信息
QList<Course> SqliteOperator::getStudentCourses(int studentId)
{
    QList<Course> courses;  // 存储课程信息的列表
    QSqlQuery sqlQuery;

    // 准备查询SQL语句
    sqlQuery.prepare("SELECT * FROM course WHERE studentId = :studentId");
    sqlQuery.bindValue(":studentId", studentId);

    // 执行查询
    if(!sqlQuery.exec())
    {
        qDebug() << "Error: Fail to get courses. " << sqlQuery.lastError();
        return courses;  // 返回空列表
    }

    // 遍历查询结果，将数据存入列表
    while(sqlQuery.next())
    {
        Course course;
        course.courseId = sqlQuery.value(0).toInt();
        course.courseName = sqlQuery.value(1).toString();
        course.credit = sqlQuery.value(2).toInt();
        course.semester = sqlQuery.value(3).toString();
        course.classroom = sqlQuery.value(4).toString();
        course.studentId = sqlQuery.value(5).toInt();
        course.score = sqlQuery.value(6).toDouble();

        courses.append(course);  // 添加到列表
    }

    return courses;  // 返回课程列表
}

void SqliteOperator::deleteCourse(int courseId)
{
    QSqlQuery sqlQuery(m_database);

    sqlQuery.prepare("DELETE FROM course WHERE courseId = :courseId");
    sqlQuery.bindValue(":courseId", courseId);

    if (!sqlQuery.exec())
    {
        qDebug() << "Error: Fail to delete course. " << sqlQuery.lastError();
    }
    else {
        qDebug() << QString("Course %1 deleted successfully!").arg(courseId);
    }
}

QList<StudentCourseInfo> SqliteOperator::getStudentInfoByCourseId(int courseId)
{
    QList<StudentCourseInfo> resultList; // 存储查询结果的列表
    QSqlQuery sqlQuery(m_database);

    // 准备 SQL 查询语句：联查 course 和 student 表
    // 通过 courseId 筛选课程，同时获取学生姓名, 并按成绩降序排序
    sqlQuery.prepare(R"(
        SELECT
            course.studentId,   -- 学生ID
            student.name,       -- 学生姓名
            course.score        -- 课程成绩
        FROM
            course
        JOIN
            student ON course.studentId = student.id
        WHERE
            course.courseId = :courseId
        ORDER BY
            course.score DESC  -- 按成绩降序排列（从高到低）
    )");
    sqlQuery.bindValue(":courseId", courseId); // 绑定课程ID参数

    // 执行查询
    if (!sqlQuery.exec())
    {
        qDebug() << "Error: 查询学生信息失败 - " << sqlQuery.lastError();
        return resultList; // 查询失败，返回空列表
    }

    // 遍历查询结果，封装到 StudentCourseInfo 结构体中
    while (sqlQuery.next())
    {
        StudentCourseInfo info;
        info.studentId = sqlQuery.value(0).toInt();     // 获取学生ID
        info.studentName = sqlQuery.value(1).toString(); // 获取学生姓名
        info.score = sqlQuery.value(2).toDouble();      // 获取成绩（可能为0或空）
        resultList.append(info);
    }

    return resultList;
}

//关闭数据库连接
void SqliteOperator::closeDb(void)
{
    m_database.close();
}
