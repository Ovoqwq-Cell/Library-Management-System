#include "Library.h"

#include "Book.h"
#include "EResource.h"
#include "Magazine.h"
#include "Reader.h"
#include "Student.h"
#include "Teacher.h"

#include <fstream>
#include <sstream>

namespace {

// 把 "A|B|C" 切成 {"A","B","C"}
std::vector<std::string> split(const std::string& line) {
    std::vector<std::string> parts;
    std::istringstream input(line);// 把字符串当成输入流
    std::string field;
    while (std::getline(input, field, '|')) {
        parts.push_back(field);
    }
    return parts;
}

// 关键词命中判断：text 里含有 keyword 就算命中
bool contains(const std::string& text, const std::string& keyword) {
    return text.find(keyword) != std::string::npos;
}

} // namespace

Library::Library() : today_(1) {}// 三个 vector 自动默认构造为空

Library::~Library() {
    // 存的是指针，所以必须自己释放，否则内存泄漏。
    // 因为基类有虚析构函数，delete Resource* 也会正确调用子类析构。
    for (Resource* resource : resources_) {
        delete resource;
    }
    for (Reader* reader : readers_) {
        delete reader;
    }
}//虚析构

void Library::addResource(Resource* resource) {
    if (resource != nullptr) {
        resources_.push_back(resource);
    }
}//判空操作，不判空就会把一个空指针塞进vector，之后anywhere遍历解引用就崩。

void Library::addReader(Reader* reader) {
    if (reader != nullptr) {
        readers_.push_back(reader);
    }
}//添加到reader_容器的末尾

// 删除资源：先检查有没有人正借着，借着就不许删（否则记录会指向不存在的书）
bool Library::removeResource(const std::string& barcode, std::string& message) {
    Resource* target = findResource(barcode);//是否存在
    if (target == nullptr) {
        message = "找不到条码为 " + barcode + " 的资源。";
        return false;
    }
    for (const BorrowRecord& record : records_) {
        if (!record.returned() && record.barcode() == barcode) {
            message = "该资源还有 " + std::to_string(target->borrowedOut()) +
                      " 册没归还，不能删除。";
            return false;
        }
    }

    // 从容器里摘掉这个指针，再 delete 它。
    // 顺序不能反：先 delete 再从 vector 移除，中间会留下野指针。
    for (auto it = resources_.begin(); it != resources_.end(); ++it) {
        if (*it == target) {
            resources_.erase(it);
            break;
        }
    }
    delete target;
    message = "已删除资源 " + barcode + "。";
    return true;
}

// 删除读者：两道关卡，都过了才真删。
// 1) 还有书没还 —— 删了这个人，那条借阅记录就成了孤儿，书永远收不回来
// 2) 还有罚款没缴 —— 删了这个人，欠的钱就凭空消失了
bool Library::removeReader(const std::string& id, std::string& message) {
    Reader* target = findReader(id);
    if (target == nullptr) {
        message = "找不到编号为 " + id + " 的读者。";
        return false;
    }

    for (const BorrowRecord& record : records_) {
        if (!record.returned() && record.readerId() == id) {
            message = "该读者还有 " + std::to_string(target->borrowedCount()) +
                      " 本没归还，不能删除。";
            return false;
        }
    }
    if (target->unpaidFine() > 0.0) {
        message = "该读者还有 " + money(target->unpaidFine()) +
                  " 元罚款未缴，请先缴清再删除。";
        return false;
    }

    // 顺序和删资源一样：先摘指针，再 delete，不能留野指针
    for (auto it = readers_.begin(); it != readers_.end(); ++it) {
        if (*it == target) {
            readers_.erase(it);
            break;
        }
    }
    delete target;
    message = "已删除读者 " + id + "。";
    return true;
}
// 增减馆藏册数：先找资源，再交给 Resource 自己去改
bool Library::addCopies(const std::string& barcode, int count,
                        std::string& message) {
    Resource* resource = findResource(barcode);
    if (resource == nullptr) {
        message = "找不到条码为 " + barcode + " 的资源。";
        return false;
    }
    if (!resource->addCopies(count)) {
        message = "增加册数失败（数量必须为正，且总数不能超过 9999）。";
        return false;
    }
    message = "《" + resource->title() + "》现有 " +
              std::to_string(resource->totalCopies()) + " 册，可借 " +
              std::to_string(resource->availableCopies()) + " 册。";
    return true;
}
// 减少馆藏册数：先找资源，再交给 Resource 自己去改
bool Library::removeCopies(const std::string& barcode, int count,
                           std::string& message) {
    Resource* resource = findResource(barcode);
    if (resource == nullptr) {
        message = "找不到条码为 " + barcode + " 的资源。";
        return false;
    }
    if (!resource->removeCopies(count)) {
        message = "减少册数失败（只能减还没借出去的那 " +
                  std::to_string(resource->availableCopies()) + " 册）。";
        return false;
    }
    message = "《" + resource->title() + "》现有 " +
              std::to_string(resource->totalCopies()) + " 册，可借 " +
              std::to_string(resource->availableCopies()) + " 册。";
    return true;
}
// 查找资源：返回指针，找不到返回 nullptr
Resource* Library::findResource(const std::string& barcode) const {
    for (Resource* resource : resources_) {
        if (resource->barcode() == barcode) {
            return resource;
        }
    }
    return nullptr;
}
// 查找读者：返回指针，找不到返回 nullptr
Reader* Library::findReader(const std::string& id) const {
    for (Reader* reader : readers_) {
        if (reader->id() == id) {
            return reader;
        }
    }
    return nullptr;
}

// 查询：条码和书名在基类里，作者 / ISBN / 出版社 / 地址在子类里。
// 所以先用 type() 判断是哪种，再 dynamic_cast 成对应子类取字段。    先判断类型，再向下转型
// dynamic_cast 是运行时的安全转换：类型不对会返回 nullptr，不会崩。
std::vector<Resource*> Library::searchResources(
    const std::string& keyword) const {
    std::vector<Resource*> hits;
    if (keyword.empty()) {
        return hits;
    }

    for (Resource* resource : resources_) {
        // 第一步：公共字段（谁都有）
        bool match = contains(resource->barcode(), keyword) ||
                     contains(resource->title(), keyword);
        // 第二步：已经命中了就跳过，没命中才去子类里翻
        if (!match && resource->type() == ResourceType::Book) {
            const Book* book = dynamic_cast<const Book*>(resource);
            if (book != nullptr) {
                match = contains(book->author(), keyword) ||
                        contains(book->isbn(), keyword) ||
                        contains(book->publisher(), keyword);
            }
        } else if (!match && resource->type() == ResourceType::Magazine) {
            const Magazine* magazine = dynamic_cast<const Magazine*>(resource);
            if (magazine != nullptr) {
                match = contains(magazine->publisher(), keyword);
            }
        } else if (!match && resource->type() == ResourceType::EResource) {
            const EResource* e = dynamic_cast<const EResource*>(resource);
            if (e != nullptr) {
                match = contains(e->url(), keyword) ||
                        contains(e->format(), keyword);
            }
        }

        if (match) {
            hits.push_back(resource);
        }
    }
    return hits;
}

// 清空：先把 new 出来的对象 delete 掉，再清容器，否则内存泄漏
void Library::clearAll() {
    for (Resource* resource : resources_) {
        delete resource;
    }
    for (Reader* reader : readers_) {
        delete reader;
    }
    resources_.clear();
    readers_.clear();
    records_.clear();
    today_ = 1;
}//先 delete 对象，再 clear 容器

// 借书：找到人、找到书，剩下的判断全部交给 Reader::borrow
bool Library::borrow(const std::string& readerId, const std::string& barcode,
                     std::string& message) {
    Reader* reader = findReader(readerId);//找读者
    if (reader == nullptr) {
        message = "找不到编号为 " + readerId + " 的读者。";
        return false;
    }
    Resource* resource = findResource(barcode);//找资源
    if (resource == nullptr) {
        message = "找不到条码为 " + barcode + " 的资源。";
        return false;
    }

    BorrowRecord record;// 还没借书之前，先创建一条空记录，等 Reader::borrow 成功后再填上日期、罚款等信息
    if (!reader->borrow(*resource, today_, record, message)) {
        return false; // 失败原因已经写在 message 里了
    }
    records_.push_back(record);
    return true;//保存借阅记录成功返回
}

// 还书：先找到那条“未归还”的记录，再交给 Reader::giveBack
bool Library::giveBack(const std::string& readerId, const std::string& barcode,
                       std::string& message) {
    Reader* reader = findReader(readerId);//找读者
    if (reader == nullptr) {
        message = "找不到编号为 " + readerId + " 的读者。";
        return false;
    }
    Resource* resource = findResource(barcode);//找资源
    if (resource == nullptr) {
        message = "找不到条码为 " + barcode + " 的资源。";
        return false;
    }

    BorrowRecord* target = nullptr;//先让target指向nullptr，准备保存找到的那条借阅记录
    for (BorrowRecord& record : records_) {
        if (!record.returned() && record.readerId() == readerId &&
            record.barcode() == barcode) {
            target = &record;
            break;
        }
    }
    if (target == nullptr) {
        message = "找不到对应的在借记录。";
        return false;
    }
    return reader->giveBack(*resource, today_, *target, message);//执行归还操作，Reader::giveBack 会修改资源的可借数、读者的借书列表、借阅记录的归还日期和罚款金额
}

bool Library::payFine(const std::string& readerId, double amount,
                      std::string& message) {
    Reader* reader = findReader(readerId);//找读者
    if (reader == nullptr) {
        message = "找不到该读者。";
        return false;
    }
    if (!reader->payFine(amount)) {
        message = "缴款金额不正确（不能超过欠款额）。";
        return false;
    }
    message = "缴款成功，剩余未缴 " + money(reader->unpaidFine()) + " 元。";
    return true;
}//调用 Reader::payFine 来修改未缴罚款金额，返回是否成功，并在 message 中说明原因

// ============================================================
// 以下为文件读写。第一遍读代码时可以整段跳过，
// 它跟继承、多态没有关系，只是把数据写进文本文件再读回来。
//
// 这里用的是 fstream（既能读又能写的流），打开时用 ios::out / ios::in
// 指定方向，满足实验六“使用 fstream 类对象”的要求。
// ============================================================

bool Library::save(const std::string& dir, std::string& message) const {
    std::fstream resourceFile(dir + "/resources.txt", std::ios::out);//在dir文件夹里打开 resources.txt 文件，准备写入
    if (!resourceFile.is_open()) {
        message = "无法写入 resources.txt。";
        return false;
    }
    for (const Resource* resource : resources_) {
        resourceFile << resource->toDataLine() << '\n';
    }
    resourceFile.close();

    std::fstream readerFile(dir + "/readers.txt", std::ios::out);
    if (!readerFile.is_open()) {
        message = "无法写入 readers.txt。";
        return false;
    }
    for (const Reader* reader : readers_) {
        readerFile << reader->toDataLine() << '\n';
    }
    readerFile.close();

    std::fstream recordFile(dir + "/records.txt", std::ios::out);
    if (!recordFile.is_open()) {
        message = "无法写入 records.txt。";
        return false;
    }
    for (const BorrowRecord& record : records_) {
        recordFile << record.toDataLine() << '\n';
    }
    recordFile.close();

    message = "保存成功。";
    return true;
}
//save的反向操作
bool Library::load(const std::string& dir, std::string& message) {
    try {
        std::fstream resourceFile(dir + "/resources.txt", std::ios::in);//读取资源文件
        std::string line;
        while (std::getline(resourceFile, line)) {
            if (line.empty()) {
                continue;
            }
            const std::vector<std::string> parts = split(line);
            if (parts[0] == "BOOK" && parts.size() >= 7) {
                // 旧存档只有 7 个字段，后来加了页数（第 8）、出版社（第 9）。
                // 缺哪个就补默认值，这样以前存的文件仍然能读进来（向后兼容）。
                const int pages = (parts.size() >= 8) ? std::stoi(parts[7]) : 100;
                const std::string publisher =
                    (parts.size() >= 9) ? parts[8] : "未知出版社";
                addResource(new Book(parts[1], parts[2], std::stoi(parts[3]),
                                     parts[4], parts[5], std::stod(parts[6]),
                                     pages, publisher));
            } else if (parts[0] == "MAGAZINE" && parts.size() >= 6) {
                addResource(new Magazine(parts[1], parts[2], std::stoi(parts[3]),
                                         std::stoi(parts[4]), parts[5]));
            } else if (parts[0] == "ERESOURCE" && parts.size() >= 7) {
                addResource(new EResource(parts[1], parts[2], std::stoi(parts[3]),
                                          parts[4], parts[5], std::stod(parts[6])));
            }
        }
        resourceFile.close();

        std::fstream readerFile(dir + "/readers.txt", std::ios::in);//读取读者文件
        while (std::getline(readerFile, line)) {
            if (line.empty()) {
                continue;
            }
            const std::vector<std::string> parts = split(line);
            if (parts.size() < 6) {
                continue;
            }
            // 院系是后来加的字段，旧存档没有，补“未分配院系”
            const std::string department =
                (parts.size() >= 7) ? parts[6] : "未分配院系";
            Reader* reader = nullptr;
            if (parts[0] == "STUDENT") {
                reader = new Student(parts[1], parts[2], parts[3],
                                     std::stoi(parts[4]), department);
            } else if (parts[0] == "TEACHER") {
                reader = new Teacher(parts[1], parts[2], parts[3],
                                     std::stoi(parts[4]), department);
            }
            if (reader != nullptr) {
                reader->addFine(std::stod(parts[5])); // 恢复未缴罚款
                addReader(reader);
            }
        }
        readerFile.close();

        std::fstream recordFile(dir + "/records.txt", std::ios::in);//读取借阅记录文件
        while (std::getline(recordFile, line)) {
            if (line.empty()) {
                continue;
            }
            const std::vector<std::string> parts = split(line);
            if (parts.size() < 7) {
                continue;
            }
            // emplace_back：直接在 vector 里就地构造对象，比 push_back 少一次拷贝
            records_.emplace_back(parts[0], parts[1], parts[2],
                                  std::stoi(parts[3]), std::stoi(parts[4]),
                                  std::stod(parts[5]));
            if (parts[6] == "1") {
                records_.back().markReturned();
            }
        }
        recordFile.close();
    } catch (...) {
        message = "存档文件格式有误，部分数据可能未加载。";
        return false;
    }

    // 关键一步：可借数和借阅列表都不存盘，而是根据记录“重算”出来。
    // 这样永远不会出现“库存说剩 2 本，但记录里有 3 本没还”的矛盾。
    for (const BorrowRecord& record : records_) {//遍历所有借阅记录
        if (record.returned()) {
            continue;
        }
        Resource* resource = findResource(record.barcode());
        if (resource != nullptr) {
            resource->checkoutOne();
        }
        Reader* reader = findReader(record.readerId());
        if (reader != nullptr) {
            reader->restoreBorrowed(record.barcode());
        }
    }

    message = "读取存档完成。";
    return true;
}
