#ifndef ERESOURCE_H
#define ERESOURCE_H

#include "Resource.h"

// ============================================================
// 【子类 3】EResource = 电子资源
//
// 实验三要求资源类型有“一般图书、杂志、电子资源等”，
// 前面只有 Book 和 Magazine 两种，这里补上第三种。
//
// 它和 Book / Magazine 的结构完全一样：
//   公有继承 Resource → 调基类构造函数 → 实现 typeName / extraLine
// 唯一的区别是“额外字段”不同：电子资源存的是地址、格式、大小。
// ============================================================

class EResource : public Resource {
public:
    // 默认构造函数：实验一要求“设计默认构造函数”
    EResource();

    EResource(const std::string& barcode, const std::string& title,
              int totalCopies, const std::string& url,
              const std::string& format, double sizeMb);

    const std::string& url() const { return url_; }
    const std::string& format() const { return format_; }
    double sizeMb() const { return sizeMb_; }

    // 带校验的修改，失败时原值不动
    bool setUrl(const std::string& url);
    bool setFormat(const std::string& format);
    bool setSizeMb(double sizeMb);

    std::string typeName() const override;
    void printExtra(std::ostream& os) const override;

protected:
    std::string extraLine() const override;

private:
    std::string url_;    // 访问地址
    std::string format_; // 文件格式：PDF / EPUB / MP4 ...
    double sizeMb_;      // 大小（MB）
};

#endif // ERESOURCE_H
