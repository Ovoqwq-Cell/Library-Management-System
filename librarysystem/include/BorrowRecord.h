#ifndef BORROWRECORD_H
#define BORROWRECORD_H

#include <iosfwd>
#include <string>


class BorrowRecord {
public:
    BorrowRecord();//构造函数
    BorrowRecord(const std::string& readerId, const std::string& barcode,
                 const std::string& title, int borrowDay, int dueDay,
                 double finePerDay);//借出那一时刻的记录

    const std::string& readerId() const { return readerId_; }
    const std::string& barcode() const { return barcode_; }
    const std::string& title() const { return title_; }
    int borrowDay() const { return borrowDay_; }
    int dueDay() const { return dueDay_; }
    double finePerDay() const { return finePerDay_; }
    bool returned() const { return returned_; }//取值函数对应私有成员

    int overdueDays(int today) const; // 没逾期就返回 0
    void markReturned() { returned_ = true; }//标记为已归还

    void print(std::ostream& os, int today) const;
    std::string toDataLine() const;

private:
    std::string readerId_;
    std::string barcode_;
    std::string title_;
    int borrowDay_;
    int dueDay_;
    double finePerDay_;
    bool returned_;
};

#endif // BORROWRECORD_H
