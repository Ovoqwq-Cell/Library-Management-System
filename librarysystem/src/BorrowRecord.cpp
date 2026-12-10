#include "BorrowRecord.h"

#include "Common.h"

#include <ostream>
#include <sstream>

BorrowRecord::BorrowRecord()
    : borrowDay_(0), dueDay_(0), finePerDay_(0.0), returned_(false) {}//内置类型必须写，类类型（如 string）可以省。

BorrowRecord::BorrowRecord(const std::string& readerId, const std::string& barcode,
                           const std::string& title, int borrowDay, int dueDay,
                           double finePerDay)
    : readerId_(readerId),
      barcode_(barcode),
      title_(title),
      borrowDay_(borrowDay),
      dueDay_(dueDay),
      finePerDay_(finePerDay),
      returned_(false) {}//借出时创建记录，returned_ 一定是 false，带参构造函数：借书那一刻造出记录

int BorrowRecord::overdueDays(int today) const {
    return today > dueDay_ ? today - dueDay_ : 0;
}//算逾期天数，没逾期就返回 0

void BorrowRecord::print(std::ostream& os, int today) const {
    os << readerId_ << " 借《" << title_ << "》  借于第 " << borrowDay_
       << " 天，应还第 " << dueDay_ << " 天  ";
    if (returned_) {
        os << "已归还";
    } else {
        const int overdue = overdueDays(today);
        if (overdue > 0) {
            os << "已逾期 " << overdue << " 天";
        } else {
            os << "在借";
        }
    }
}//打印借阅记录，今天是第几天，逾期多少天

std::string BorrowRecord::toDataLine() const {
    std::ostringstream out;
    out << readerId_ << '|' << barcode_ << '|' << title_ << '|' << borrowDay_
        << '|' << dueDay_ << '|' << finePerDay_ << '|' << (returned_ ? 1 : 0);
    return out.str();
}//把借阅记录转成一行文本，存文件用。toDataLine 给机器看：S002|B003|深入理解计算机系统|1|31|0.5|0
