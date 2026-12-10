#ifndef READER_H
#define READER_H

#include "Common.h"

#include <iosfwd>
#include <string>
#include <vector>

// 前向声明：头文件里只用到这两个类的“引用”，不需要完整定义。
// 这样 Reader.h 不用包含 Resource.h / BorrowRecord.h，编译更快。
class Resource;
class BorrowRecord;

// ============================================================
// 【第二个继承体系】Reader = 借阅人抽象基类
//
// 和 Resource 是同一个套路：
//   基类管公共数据（编号、姓名、密码、上限、欠款、借了哪些书）
//   子类只管两件“因类型而异”的事：
//     typeName()              —— 我叫“学生”还是“教师”
//     loanDaysFor(资源)       —— 我借这种资源能借几天
//
// 注意：borrow() 里调用 loanDaysFor() 的那一行，就是多态真正发生的地方。
// ============================================================

class Reader {
public:
    Reader(ReaderType type, const std::string& id, const std::string& name,
           const std::string& password, int maxBorrow,
           const std::string& department = "未分配院系");//默认参数，传入类型码、学号、姓名、密码、最大借阅数、院系

    virtual ~Reader() = default;//只要一个类有虚函数，并且可能通过基类指针删除，析构就必须是 virtual
    Reader(const Reader&) = delete;//禁止拷贝构造函数，避免误用
    Reader& operator=(const Reader&) = delete;//禁止拷贝赋值函数，避免误用

    ReaderType type() const { return type_; }
    const std::string& id() const { return id_; }
    const std::string& name() const { return name_; }
    const std::string& department() const { return department_; }
    int maxBorrow() const { return maxBorrow_; }
    double unpaidFine() const { return unpaidFine_; }//6个取值函数，返回私有成员的值
    int borrowedCount() const { return static_cast<int>(borrowed_.size()); }

    bool hasBorrowed(const std::string& barcode) const;//判断是否借过某本书
    bool setName(const std::string& name);            // 带校验的修改
    bool setDepartment(const std::string& department); // 改院系（带校验）
    bool verifyPassword(const std::string& password) const;
    bool payFine(double amount);                      // 缴罚款
    void addFine(double amount);                      // 记一笔罚款

    // 借书 / 还书。成功后把记录写进 record（输出参数），失败原因写进 message。
    bool borrow(Resource& resource, int today, BorrowRecord& record,
                std::string& message);
    bool giveBack(Resource& resource, int today, BorrowRecord& record,
                  std::string& message);

    void print(std::ostream& os) const;//打印读者信息，格式化输出
    std::string toDataLine() const;//把读者信息转成一行文本，存文件用，给计算机看

    // 从文件恢复借阅列表（只有 Library 读档时会用）
    void restoreBorrowed(const std::string& barcode);

    // ---- 两个纯虚函数：这就是“抽象基类”的标志 ----
    virtual std::string typeName() const = 0;
    virtual int loanDaysFor(const Resource& resource) const = 0;//表示“这个函数没有实现，我这一族必须由子类来回答”。一个类只要有一个纯虚函数，它就是抽象类，不能创建对象。

protected:
    ReaderType type_;
    std::string id_;
    std::string name_;
    std::string department_; // 院系 —— 答辩要求“学号、姓名、院系、最大借阅数”
    std::string password_;
    int maxBorrow_;
    double unpaidFine_;
    std::vector<std::string> borrowed_; // 只存条码，不存整个对象
};

std::ostream& operator<<(std::ostream& os, const Reader& reader);

#endif // READER_H
