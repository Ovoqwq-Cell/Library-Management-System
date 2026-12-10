#ifndef BOOK_H
#define BOOK_H

#include "Resource.h"

// ============================================================
// 【子类 1】Book = 图书
//
// 关键三件事，看这三行就够：
//   1. class Book : public Resource    → 公有继承
//   2. Book(...) : Resource(...)       → 把基类那部分交给基类构造函数
//   3. std::string typeName() const override;  → 实现基类的纯虚函数
//
// 数据成员对照实验一的要求：图书名称（基类 title_）、isbn、出版社、
// 价格、页数、在馆状态（基类的 availableCopies_/totalCopies_）。
// ============================================================

class Book : public Resource {
public:
    // 【实验一：默认构造函数】
    // 不传任何参数也能建出一个对象，每个字段先给一个安全的初始值，
    // 之后再用 setter 改。这就是“先有对象，再填数据”。
    Book();

    Book(const std::string& barcode, const std::string& title, int totalCopies,
         const std::string& author, const std::string& isbn, double price,
         int pages = 100, const std::string& publisher = "未知出版社");

    const std::string& author() const { return author_; }
    const std::string& isbn() const { return isbn_; }
    const std::string& publisher() const { return publisher_; }
    double price() const { return price_; }
    int pages() const { return pages_; }

    // 【实验一：其他操作】验证图书 ISBN 号的合法性。
    // 规则：去掉 '-' 之后必须是 10 位或 13 位纯数字（ISBN-10 / ISBN-13）。
    // 写成 static，因为它不依赖任何成员变量，可以直接 Book::isValidIsbn(...) 调用。
    static bool isValidIsbn(const std::string& isbn);//这个函数属于 Book 这个“类”，不属于某一个具体的书对象。

    // 带校验的修改：值不合理就返回 false，原值一个字节都不动
    bool setIsbn(const std::string& isbn);
    bool setPublisher(const std::string& publisher);
    bool setPrice(double price);
    bool setPages(int pages);

    // override = 我在实现基类的纯虚函数。
    // 加上它，万一写错参数（比如漏了 const），编译器会立刻报错。
    std::string typeName() const override;

    // 基类 print() 的最后会调用它，用来打印图书自己的字段
    void printExtra(std::ostream& os) const override;

protected:
    std::string extraLine() const override;

private:
    std::string author_;
    std::string isbn_;
    std::string publisher_; // 出版社 —— 实验一要求的字段
    double price_;          // 定价（元）
    int pages_;             // 页数 —— 实验一要求的字段
};

#endif // BOOK_H
