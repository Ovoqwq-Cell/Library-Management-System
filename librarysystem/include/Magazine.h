#ifndef MAGAZINE_H
#define MAGAZINE_H

#include "Resource.h"

// ============================================================
// 【子类 2】Magazine = 期刊
// 结构和 Book 完全一样，只有“额外字段”和“类型名”不同。
// 对比着看 Book.h / Magazine.h，你就能看出继承在省什么。
// ============================================================

class Magazine : public Resource {
public:
    // 默认构造函数：和 Book 一样，不传参数也能建对象
    Magazine();

    Magazine(const std::string& barcode, const std::string& title, int totalCopies,
             int issue, const std::string& publisher);

    int issue() const { return issue_; }
    const std::string& publisher() const { return publisher_; }

    // 带校验的修改
    bool setIssue(int issue);
    bool setPublisher(const std::string& publisher);

    std::string typeName() const override;
    void printExtra(std::ostream& os) const override;

protected:
    std::string extraLine() const override;

private:
    int issue_; // 期号
    std::string publisher_;
};

#endif // MAGAZINE_H
