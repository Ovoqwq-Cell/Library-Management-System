#include "Magazine.h"

#include <ostream>

// 默认构造函数：和 Book::Book() 一个套路，先调基类，再给自己的字段兜底
Magazine::Magazine()
    : Resource(ResourceType::Magazine, "M000", "未命名期刊", 1,
               Config::kMagazineFinePerDay),
      issue_(1),
      publisher_("未知出版单位") {}

Magazine::Magazine(const std::string& barcode, const std::string& title,
                   int totalCopies, int issue, const std::string& publisher)
    : Resource(ResourceType::Magazine, barcode, title, totalCopies,
               Config::kMagazineFinePerDay),
      issue_(issue),
      publisher_(publisher) {}

// 期号必须是正数
bool Magazine::setIssue(int issue) {
    if (issue < 1 || issue > 9999) {
        return false;
    }
    issue_ = issue;
    return true;
}

bool Magazine::setPublisher(const std::string& publisher) {
    if (publisher.empty() || publisher.size() > 60) {
        return false;
    }
    publisher_ = publisher;
    return true;
}

std::string Magazine::typeName() const {
    return "期刊";
}

// 基类 print() 末尾调这里，补上期刊自己的字段
void Magazine::printExtra(std::ostream& os) const {
    os << " 期号 " << issue_ << " 出版单位 " << publisher_;
}

std::string Magazine::extraLine() const {
    return toText(issue_) + "|" + toText(publisher_);
}
