#ifndef STUDENT_H
#define STUDENT_H

#include "Reader.h"

// ============================================================
// 【子类 3】Student = 学生
//
// 注意：这个类一个数据成员都没有！
// 所有字段都在 Reader 里，它只改变“行为”：
//   借期短（图书 30 天 / 期刊 15 天 / 电子资源 7 天）
// 这就是“继承”的价值：数据只写一次，子类只写差异。
// ============================================================

class Student : public Reader {
public:
    // 默认构造函数：不传参数也能建对象（实验一要求）
    Student();

    Student(const std::string& id, const std::string& name,
            const std::string& password,
            int maxBorrow = Config::kStudentMaxBorrow,//默认值
            const std::string& department = "未分配院系");//默认值

    std::string typeName() const override;
    int loanDaysFor(const Resource& resource) const override;//override 不生成任何机器码，它是声称自己在覆盖基类的虚函数，子类虚函数重写
};

#endif // STUDENT_H
