#ifndef TEACHER_H
#define TEACHER_H

#include "Reader.h"

// ============================================================
// 【子类 4】Teacher = 教师
// 和 Student 只差 4 处：类名、ReaderType、借期、默认上限。
// 把两个文件并排看，就明白“为什么要用继承”了。
// ============================================================

class Teacher : public Reader {
public:
    // 默认构造函数：不传参数也能建对象（实验一要求）
    Teacher();

    Teacher(const std::string& id, const std::string& name,
            const std::string& password,
            int maxBorrow = Config::kTeacherMaxBorrow,
            const std::string& department = "未分配院系");

    std::string typeName() const override;//虚函数重写
    int loanDaysFor(const Resource& resource) const override;
};

#endif // TEACHER_H
