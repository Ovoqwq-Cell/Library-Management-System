#include "Reader.h"

#include "BorrowRecord.h"
#include "Resource.h"

#include <algorithm>
#include <ostream>
#include <sstream>

Reader::Reader(ReaderType type, const std::string& id, const std::string& name,
               const std::string& password, int maxBorrow,
               const std::string& department)
    : type_(type),
      id_(id),
      name_(name),
      department_(department),
      password_(password),
      maxBorrow_(maxBorrow),
      unpaidFine_(0.0) {}//构造函数初始化

bool Reader::hasBorrowed(const std::string& barcode) const {
    return std::find(borrowed_.begin(), borrowed_.end(), barcode) !=
           borrowed_.end();
}//查我借没借过书

bool Reader::setName(const std::string& name) {
    if (name.empty() || name.size() > 80) {
        return false; // 不合格就原样不动，一个字节都没改
    }
    name_ = name;
    return true;
}//改名

// 改院系：同样先校验再赋值
bool Reader::setDepartment(const std::string& department) {
    if (department.empty() || department.size() > 60) {
        return false;
    }
    department_ = department;
    return true;
}

bool Reader::verifyPassword(const std::string& password) const {
    return password_ == password;
}

void Reader::addFine(double amount) {
    if (amount > 0.0) {
        unpaidFine_ += amount;
    }
}//只能加罚款，不能减

bool Reader::payFine(double amount) {
    if (amount <= 0.0 || amount > unpaidFine_ + 0.001) {
        return false; // 不允许交 0 元，也不允许交得比欠的多
    }
    unpaidFine_ -= amount;
    if (unpaidFine_ < 0.005) {
        unpaidFine_ = 0.0; // 抹掉浮点运算留下的 -0.0000001 尾巴
    }
    return true;
}//交罚款

// ============================================================
// 借书：先把所有条件判断完，再动手改数据。
// 顺序很重要——判断在前，改数据在后，就不需要“失败回滚”。
// ============================================================
bool Reader::borrow(Resource& resource, int today, BorrowRecord& record,
                    std::string& message) {
    if (unpaidFine_ >= Config::kFineBlockThreshold) {
        message = "未缴罚款已达 " + money(unpaidFine_) + " 元，请先缴清。";
        return false;
    }//欠款 ≥ 10元，请先缴清
    if (borrowedCount() >= maxBorrow_) {
        message = "已达到借阅上限（" + std::to_string(maxBorrow_) + " 本）。";
        return false;
    }//已借数≥上限（学生 3 / 教师 5）已达上限
    if (hasBorrowed(resource.barcode())) {
        message = "这本书你已经借了，不能重复借。";
        return false;
    }//同一本借过两次，不能重复借
    if (!resource.isAvailable()) {
        message = "该资源当前没有可借复本。";
        return false;
    }//馆藏全被借走，没有可借复本

    // ★★★ 多态就发生在这一行 ★★★
    // 编译时只知道 resource 是 Resource&、this 是 Reader*；
    // 运行时才根据真实类型决定调谁：
    //   学生借图书 → Student::loanDaysFor → 30 天
    //   教师借图书 → Teacher::loanDaysFor → 60 天
    const int days = loanDaysFor(resource);//loanDaysFor是纯虚函数

    if (!resource.checkoutOne()) {
        message = "借出失败，库存异常。";
        return false;
    }
    borrowed_.push_back(resource.barcode());

    record = BorrowRecord(id_, resource.barcode(), resource.title(), today,
                          today + days, resource.finePerDay());//改数据，三步而且顺序不能换
    message = "借阅成功，《" + resource.title() + "》请在第 " +
              std::to_string(today + days) + " 天前归还（借期 " +
              std::to_string(days) + " 天）。";
    return true;
}//填输出参数

// ============================================================
// 还书
// ============================================================
bool Reader::giveBack(Resource& resource, int today, BorrowRecord& record,
                      std::string& message) {
    if (!hasBorrowed(resource.barcode())) {
        message = "你没有借这本书。";
        return false;
    }

    resource.checkinOne();//// ① 书：可借 +1

    // 上面已经确认存在，所以 find 一定能找到，erase 不会出错
    borrowed_.erase(std::find(borrowed_.begin(), borrowed_.end(),
                              resource.barcode()));// ② 人：从我的列表删掉
    //算罚款
    const int overdue = record.overdueDays(today);
    if (overdue > 0) {
        const double fine = overdue * record.finePerDay();
        addFine(fine);
        message = "归还成功，逾期 " + std::to_string(overdue) + " 天，罚款 " +
                  money(fine) + " 元，已记入未缴罚款。";
    } else {
        message = "归还成功，没有逾期。";
    }
    record.markReturned();// ④ 记录：标记已还
    return true;
}

void Reader::print(std::ostream& os) const {
    os << id_ << "  " << name_ << "  [" << typeName() << "]  " << department_
       << "  已借 " << borrowedCount() << '/' << maxBorrow_ << "  未缴罚款 "
       << money(unpaidFine_);
}//负责“格式化”，把对象的信息按固定格式写进任意一个输出流

std::string Reader::toDataLine() const {
    std::ostringstream out;
    out << readerTypeCode(type_) << '|' << id_ << '|' << name_ << '|'
        << password_ << '|' << maxBorrow_ << '|' << unpaidFine_ << '|'
        << department_;
    return out.str();
}//对象 → 字符串 → 文件	按 8 保存时被调用

void Reader::restoreBorrowed(const std::string& barcode) {
    borrowed_.push_back(barcode);
}//文件 → 字符串 → 对象	启动读档时，把一条借阅记录塞回来

std::ostream& operator<<(std::ostream& os, const Reader& reader) {
    reader.print(os);
    return os;
}//让对象能接在 cout 后面
