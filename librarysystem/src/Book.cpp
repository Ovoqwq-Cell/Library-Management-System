#include "Book.h"

#include <cctype>
#include <ostream>

// 【默认构造函数】不传参数时，每个字段都用一个安全的初始值。
// 注意第一行 Resource(...)：必须先装配基类那部分，再装配自己的。
Book::Book()
    : Resource(ResourceType::Book, "B000", "未命名图书", 1,
               Config::kBookFinePerDay),
      author_("佚名"),
      isbn_("0000000000"),
      publisher_("未知出版社"),
      price_(0.0),
      pages_(1) {}

// 初始化列表分两段：
//   前半段 Resource(...)  → 调用基类构造函数，装配“基类那部分”
//   后半段 author_(...)   → 装配 Book 自己新增的字段
Book::Book(const std::string& barcode, const std::string& title, int totalCopies,
           const std::string& author, const std::string& isbn, double price,
           int pages, const std::string& publisher)
    : Resource(ResourceType::Book, barcode, title, totalCopies,
               Config::kBookFinePerDay),
      author_(author),
      isbn_(isbn),
      publisher_(publisher),
      price_(price),
      pages_(pages) {}

// ============================================================
// 【实验一：其他操作】ISBN 合法性校验
//
// ISBN 有两种长度：
//   旧版 ISBN-10：10 位（最后一位可以是 X）
//   新版 ISBN-13：13 位，全部数字
// 中间允许有 '-' 分隔，所以先把它去掉再数长度。
// ============================================================
bool Book::isValidIsbn(const std::string& isbn) {
    std::string digits;
    for (const char c : isbn) {
        if (c == '-' || c == ' ') {
            continue; // 分隔符跳过
        }
        if (c == 'X' || c == 'x') {
            digits.push_back('X'); // ISBN-10 的校验位允许是 X
        } else if (std::isdigit(static_cast<unsigned char>(c)) != 0) {
            digits.push_back(c);
        } else {
            return false; // 出现别的字符，直接不合法
        }
    }
    if (digits.size() == 13) {
        return digits.find('X') == std::string::npos; // 13 位不允许有 X
    }
    return digits.size() == 10;
}

// 改 ISBN：先验合法性，不合法就不动原值
bool Book::setIsbn(const std::string& isbn) {
    if (!isValidIsbn(isbn)) {
        return false;
    }
    isbn_ = isbn;
    return true;
}

// 改出版社：不能是空字符串
bool Book::setPublisher(const std::string& publisher) {
    if (publisher.empty() || publisher.size() > 60) {
        return false;
    }
    publisher_ = publisher;
    return true;
}

// 带校验的修改：价格不合理就返回 false，price_ 保持原值
bool Book::setPrice(double price) {
    if (price < 0.0 || price > 9999.0) {
        return false;
    }
    price_ = price;
    return true;
}

// 页数必须在 1 ~ 9999 之间，否则拒绝修改
bool Book::setPages(int pages) {
    if (pages < 1 || pages > 9999) {
        return false;
    }
    pages_ = pages;
    return true;
}

std::string Book::typeName() const {
    return "图书";
}

// 基类 print() 的最后会调用这里，把图书特有的字段补在后面
void Book::printExtra(std::ostream& os) const {
    os << " 定价 " << money(price_) << " 元 " << pages_ << " 页 出版社 "
       << publisher_ << " ISBN " << isbn_;
}

std::string Book::extraLine() const {
    // 【实验五：模板】toText 能把 string / double / int 都转成字符串，
    // 所以这里三种类型写法完全一致，不用各写一个转换函数。
    return toText(author_) + "|" + toText(isbn_) + "|" + toText(price_) + "|" +
           toText(pages_) + "|" + toText(publisher_);
}//模板函数 toText() 把任意类型转成字符串，避免写三个重载函数
