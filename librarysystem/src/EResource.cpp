#include "EResource.h"

#include <ostream>

// 【默认构造函数】同样先调基类，再初始化自己的三个字段。
EResource::EResource()
    : Resource(ResourceType::EResource, "E000", "未命名电子资源", 1,
               Config::kEResourceFinePerDay),
      url_("http://example.com"),
      format_("PDF"),
      sizeMb_(0.0) {}

EResource::EResource(const std::string& barcode, const std::string& title,
                     int totalCopies, const std::string& url,
                     const std::string& format, double sizeMb)
    : Resource(ResourceType::EResource, barcode, title, totalCopies,
               Config::kEResourceFinePerDay),
      url_(url),
      format_(format),
      sizeMb_(sizeMb) {}

// 地址不能为空，也不能太长
bool EResource::setUrl(const std::string& url) {
    if (url.empty() || url.size() > 200) {
        return false;
    }
    url_ = url;
    return true;
}

// 格式统一存大写，方便显示
bool EResource::setFormat(const std::string& format) {
    if (format.empty() || format.size() > 20) {
        return false;
    }
    format_ = format;
    return true;
}

// 大小必须是正数
bool EResource::setSizeMb(double sizeMb) {
    if (sizeMb <= 0.0 || sizeMb > 100000.0) {
        return false;
    }
    sizeMb_ = sizeMb;
    return true;
}

std::string EResource::typeName() const {
    return "电子资源";
}

// 基类 print() 末尾调这里，补上电子资源自己的字段
void EResource::printExtra(std::ostream& os) const {
    os << " 格式 " << format_ << " 大小 " << toText(sizeMb_) << " MB 地址 "
       << url_;
}

std::string EResource::extraLine() const {
    return toText(url_) + "|" + toText(format_) + "|" + toText(sizeMb_);
}
