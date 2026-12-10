#include "Resource.h"

#include <ostream>
#include <sstream>

Resource::Resource(ResourceType type, const std::string& barcode,
                   const std::string& title, int totalCopies, double finePerDay)
    : type_(type),
      barcode_(barcode),
      title_(title),
      totalCopies_(totalCopies),
      availableCopies_(totalCopies), // 新建时所有副本都可借
      finePerDay_(finePerDay) {}

bool Resource::checkoutOne() {
    if (availableCopies_ <= 0) {
        return false;
    }
    --availableCopies_;
    return true;
}

bool Resource::checkinOne() {
    if (availableCopies_ >= totalCopies_) {
        return false;
    }
    ++availableCopies_;
    return true;
}

// 改书名：空名字、超长名字一律拒绝
bool Resource::setTitle(const std::string& title) {
    if (title.empty() || title.size() > 80) {
        return false;
    }
    title_ = title;
    return true;
}

// 增加馆藏：新加的册数立刻变成“可借”
bool Resource::addCopies(int count) {
    if (count <= 0 || totalCopies_ + count > 9999) {
        return false;
    }
    totalCopies_ += count;
    availableCopies_ += count;
    return true;
}

// 减少馆藏：只能减“没借出去”的那部分，否则会出现负数库存
bool Resource::removeCopies(int count) {
    if (count <= 0 || count > availableCopies_) {
        return false;
    }
    totalCopies_ -= count;
    availableCopies_ -= count;
    return true;
}

void Resource::print(std::ostream& os) const {
    // 注意这里调用了纯虚函数 typeName()：
    // 基类的 print 只写一次，子类决定打印出来是“图书”还是“期刊”。
    // 这就是多态最朴素的用法。
    os << '[' << typeName() << "] " << barcode_ << " 《" << title_ << "》 可借 "
       << availableCopies_ << '/' << totalCopies_ << " 罚款 "
       << money(finePerDay_) << " 元/天";
    // 基类只管公共部分，自己的额外信息交给子类补上
    printExtra(os);
}

std::string Resource::toDataLine() const {
    // 存盘格式：类型码|条码|书名|总册数|子类自己的字段
    // 故意不存“可借数”——启动时根据借阅记录重新算，避免两处数据不一致。
    std::ostringstream out;
    out << resourceTypeCode(type_) << '|' << barcode_ << '|' << title_ << '|'
        << totalCopies_ << '|' << extraLine();
    return out.str();
}

std::ostream& operator<<(std::ostream& os, const Resource& resource) {
    resource.print(os);
    return os;
}
