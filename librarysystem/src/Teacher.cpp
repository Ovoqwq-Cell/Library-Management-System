#include "Teacher.h"

#include "Resource.h"

// 【默认构造函数】和 Student 完全一样，只是类型码和默认上限不同。
// 把这两个文件并排看，就明白“继承省了多少重复代码”。
Teacher::Teacher()
    : Reader(ReaderType::Teacher, "T000", "未命名教师", "123456",
             Config::kTeacherMaxBorrow, "未分配院系") {}

Teacher::Teacher(const std::string& id, const std::string& name,
                 const std::string& password, int maxBorrow,
                 const std::string& department)
    : Reader(ReaderType::Teacher, id, name, password, maxBorrow, department) {}//带参构造函数：整个函数体是空的，它什么都没做，只是把参数转手交给基类

std::string Teacher::typeName() const {
    return "教师";
}

// 和 Student::loanDaysFor 一模一样的结构，只是天数更长。
// 这两个函数就是“同一个接口、不同实现”的活例子。
int Teacher::loanDaysFor(const Resource& resource) const {
    switch (resource.type()) {
    case ResourceType::Book:
        return Config::kTeacherBookDays;
    case ResourceType::Magazine:
        return Config::kTeacherMagazineDays;
    default:
        return Config::kTeacherEResourceDays;
    }
}//看资源类型，给一个天数
