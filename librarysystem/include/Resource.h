#ifndef RESOURCE_H
#define RESOURCE_H

#include "Common.h"

#include <iosfwd>
#include <string>

// ============================================================
// 【第一个继承体系】Resource = 资源抽象基类
//
// 为什么叫“抽象”：类里有纯虚函数（= 0），它自己不能创建对象。
//   Resource r(...);   // ✗ 编译错误
//   Book b(...);       // ✓ 只能创建子类
//
// 它只负责“所有资源都有的东西”：条码、书名、总册数、可借数、罚款单价。
// 各类型不同的东西交给子类的两个纯虚函数回答：
//   typeName()  —— 你叫什么类型
//   extraLine() —— 你有哪些额外字段（存盘用）
// ============================================================

class Resource {
public:
    Resource(ResourceType type, const std::string& barcode,
             const std::string& title, int totalCopies, double finePerDay);

    // 虚析构：用 Resource* 指针 delete 时，会正确调到子类的析构函数。
    // 有虚函数的类几乎都必须写这一行，否则是内存泄漏的经典坑。
    virtual ~Resource() = default;

    // 禁止拷贝：资源是“唯一实体”，不该被复制一份
    Resource(const Resource&) = delete;
    Resource& operator=(const Resource&) = delete;

    // ---- 取值函数（getter）：只读窗口，外部拿得到值但改不了 ----
    ResourceType type() const { return type_; }
    const std::string& barcode() const { return barcode_; }
    const std::string& title() const { return title_; }
    int totalCopies() const { return totalCopies_; }
    int availableCopies() const { return availableCopies_; }
    double finePerDay() const { return finePerDay_; }
    bool isAvailable() const { return availableCopies_ > 0; }
    // 已借出去的册数 = 总数 - 可借数。删减册数时不能少于这个数。
    int borrowedOut() const { return totalCopies_ - availableCopies_; }

    bool checkoutOne(); // 借出一本：可借数 -1
    bool checkinOne();  // 归还一本：可借数 +1

    // 改书名、增减馆藏册数。都是“先校验、后修改”，失败时原值不动。
    bool setTitle(const std::string& title);
    bool addCopies(int count);    // 增加馆藏：总数和可借数一起加
    bool removeCopies(int count); // 减少馆藏：不能少于已借出的册数

    // 打印 / 存盘。这两个是“模板方法”：
    // 公共部分写在基类，变化部分调用虚函数，由子类决定。
    void print(std::ostream& os) const;
    std::string toDataLine() const;

    // 子类补充打印自己的字段（比如图书的价格、页数）。
    // 基类给一个空实现，所以子类不覆盖也不会报错。
    virtual void printExtra(std::ostream&) const {}

    // ---- 纯虚函数：子类必须实现，否则子类也是抽象类 ----
    virtual std::string typeName() const = 0;

protected:
    // protected 的纯虚函数：子类能实现，外部看不见（存盘细节不该暴露）
    virtual std::string extraLine() const = 0;

    ResourceType type_;
    std::string barcode_;
    std::string title_;
    int totalCopies_;
    int availableCopies_;
    double finePerDay_;
};

// 运算符重载必须是自由函数：因为左操作数是 ostream，不是 Resource
std::ostream& operator<<(std::ostream& os, const Resource& resource);

#endif // RESOURCE_H
