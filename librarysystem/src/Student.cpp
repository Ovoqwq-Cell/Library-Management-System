#include "Student.h"

#include "Resource.h"

// 【默认构造函数】所有字段都用默认值，先造出一个“空壳学生”，
// 之后可以用 setName 等方法再修改。这就是“先有对象，再填数据”。
Student::Student()
    : Reader(ReaderType::Student, "S000", "未命名学生", "123456",
             Config::kStudentMaxBorrow, "未分配院系") {}

// 构造函数本体是空的 {} —— 因为它没有自己的字段要初始化，
// 唯一的事就是调用基类构造函数，并告诉基类“我是学生”。
Student::Student(const std::string& id, const std::string& name,
                 const std::string& password, int maxBorrow,
                 const std::string& department)
    : Reader(ReaderType::Student, id, name, password, maxBorrow, department) {}//带参构造函数：整个函数体是空的，它什么都没做，只是把参数转手交给基类

std::string Student::typeName() const {
    return "学生";
}//所以同一个 print，指向学生打“学生”，指向教师打“教师”。​这也解释了为什么 typeName() 必须是纯虚函数——基类根本不知道有几种读者，它只能要求“你自己报上名来”。

// ★★★ 多态就靠这个函数体现 ★★★
// 三种资源给三种借期。基类 Reader 只声明 virtual，具体天数由子类决定。
int Student::loanDaysFor(const Resource& resource) const {
    switch (resource.type()) {
    case ResourceType::Book:
        return Config::kStudentBookDays;
    case ResourceType::Magazine:
        return Config::kStudentMagazineDays;
    default:
        return Config::kStudentEResourceDays;
    }
}//看资源类型，给一个天数
