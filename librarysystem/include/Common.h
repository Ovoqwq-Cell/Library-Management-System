#ifndef COMMON_H
#define COMMON_H

#include <iomanip>
#include <sstream>
#include <string>

// ============================================================
// 全项目共用的枚举、常量和两个小工具函数。
// 资源 3 种：图书 / 期刊 / 电子资源（实验三要求“有一般图书，杂志，电子资源等”）
// 读者 2 种：学生 / 教师
// ============================================================

enum class ResourceType { Book = 1, Magazine = 2, EResource = 3 };
enum class ReaderType { Student = 1, Teacher = 2 };//强类型枚举

// 类型码只用于存盘（文件里存英文，避免编码问题）
inline std::string resourceTypeCode(ResourceType type) {
    if (type == ResourceType::Book) {
        return "BOOK";
    }
    if (type == ResourceType::Magazine) {
        return "MAGAZINE";
    }
    return "ERESOURCE";
}//这是存盘专用的。存文件时写 BOOK、MAGAZINE，不写 1、2、3。原因：如果你以后把枚举顺序改成 { Magazine = 1, Book = 2 }，旧存档里的 1 就全错位了；而 BOOK 这个字符串永远指图书。

inline std::string readerTypeCode(ReaderType type) {
    return type == ReaderType::Student ? "STUDENT" : "TEACHER";
}//存文件时写 STUDENT、TEACHER，不写 1、2，三元运算符

// 把 3.5 变成 "3.50"，避免界面上出现一堆小数尾巴
inline std::string money(double value) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << value;
    return out.str();
}

// ------------------------------------------------------------
// 【实验五：模板】函数模板 toText
//
// 作用：把“任意类型”转成字符串。
// 为什么用模板？因为 int（页数）、double（价格）、string（作者）
// 都要做同一件事，写三个重载函数太啰嗦。
// 模板只写一次，编译器按你传进来的类型各生成一份。
//
//   toText(350)     → "350"
//   toText(128.5)   → "128.5"
//   toText("张三")  → "张三"
// ------------------------------------------------------------
template <typename T>
std::string toText(const T& value) {
    std::ostringstream out;
    out << value;
    return out.str();
}
//constexpr 表示“编译期就能算出来的常量”
namespace Config {
constexpr int kStudentMaxBorrow = 3;
constexpr int kTeacherMaxBorrow = 5;

constexpr int kStudentBookDays = 30;
constexpr int kStudentMagazineDays = 15;
constexpr int kStudentEResourceDays = 7;
constexpr int kTeacherBookDays = 60;
constexpr int kTeacherMagazineDays = 30;
constexpr int kTeacherEResourceDays = 14;

constexpr double kBookFinePerDay = 0.50;// 逾期一天罚 0.5 元
constexpr double kMagazineFinePerDay = 1.00;// 逾期一天罚 1 元
constexpr double kEResourceFinePerDay = 0.20;// 逾期一天罚 0.2 元

// 未缴罚款达到这个金额，就不许再借书了
constexpr double kFineBlockThreshold = 10.0;
} // namespace Config

#endif // COMMON_H