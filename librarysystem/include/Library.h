#ifndef LIBRARY_H
#define LIBRARY_H

#include "BorrowRecord.h"

#include <string>
#include <vector>

class Resource;
class Reader;

// ============================================================
// Library = 容器 + 业务调度
//
// 它是两个继承体系唯一的交汇点：
//   std::vector<Resource*>  装着 Book / Magazine / EResource
//   std::vector<Reader*>    装着 Student / Teacher
//
// 为什么用指针而不是对象？
//   1. 抽象类不能创建对象，只能存子类对象的地址
//   2. 存指针才能发生多态（*resource 才会调到子类的 print）
//   3. 代价：必须自己 delete（析构函数里负责）
// ============================================================

class Library {
public:
    Library();
    ~Library();

    Library(const Library&) = delete;//拷贝构造函数
    Library& operator=(const Library&) = delete;//拷贝赋值运算符

    // 收下一个 new 出来的对象，所有权归 Library
    void addResource(Resource* resource);
    void addReader(Reader* reader);

    // 删除资源：还有人没还就不许删
    bool removeResource(const std::string& barcode, std::string& message);

    // 删除读者：还有书没还、或者还有罚款没缴，都不许删
    bool removeReader(const std::string& id, std::string& message);

    // 增减馆藏册数
    bool addCopies(const std::string& barcode, int count, std::string& message);
    bool removeCopies(const std::string& barcode, int count, std::string& message);

    Resource* findResource(const std::string& barcode) const;
    Reader* findReader(const std::string& id) const;

    // 按关键词查资源：条码、书名、作者、ISBN、出版社、地址，命中任意一个就算
    std::vector<Resource*> searchResources(const std::string& keyword) const;//返回指针，找不到返回 nullptr

    // 清空所有数据（恢复演示数据前用）。注意要先把 new 出来的对象 delete 掉。
    void clearAll();

    const std::vector<Resource*>& resources() const { return resources_; }// 存 Book / Magazine / EResource  三个只读访问器
    const std::vector<Reader*>& readers() const { return readers_; }//存 Student / Teacher
    const std::vector<BorrowRecord>& records() const { return records_; }// 因为前两个装的是抽象类的子类，只能存地址才能多态；BorrowRecord不继承任何类，没有多态需求，直接存对象更省事、不用手动 delete。
    
    int today() const { return today_; }
    void nextDay() { ++today_; }

    bool borrow(const std::string& readerId, const std::string& barcode,
                std::string& message);
    bool giveBack(const std::string& readerId, const std::string& barcode,
                  std::string& message);
    bool payFine(const std::string& readerId, double amount, std::string& message);//bool 说成败，message& 说原因。

    bool save(const std::string& dir, std::string& message) const;
    bool load(const std::string& dir, std::string& message);//持久化

private:
    std::vector<Resource*> resources_;
    std::vector<Reader*> readers_;
    std::vector<BorrowRecord> records_;
    int today_; // 用一个整数当“今天”，省掉整个 Date 类
};

#endif // LIBRARY_H
