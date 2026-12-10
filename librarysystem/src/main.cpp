#include "Book.h"
#include "EResource.h"
#include "Library.h"
#include "Magazine.h"
#include "Reader.h"
#include "Student.h"
#include "Teacher.h"

#include <iostream>
#include <string>

// Windows 控制台默认用 GBK(936) 显示，而源码字符串是 UTF-8，
// 不切换代码页的话中文全是乱码。非 Windows 平台不需要这段。
#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

namespace {

// ------------------------------------------------------------
// 几个输入小工具。所有输入都用 getline，避免 cin >> 留下的换行符
// 把下一次输入直接吞掉（这是控制台程序最常见的坑）。
// ------------------------------------------------------------
//提示并读取一整行
std::string ask(const std::string& prompt) {
    std::cout << prompt;
    std::string text;
    std::getline(std::cin, text);
    return text;
}
//判断字符串能否转成整数
bool readInt(const std::string& text, int& value) {
    try {
        std::size_t used = 0;
        const int parsed = std::stoi(text, &used);
        if (used != text.size()) {
            return false;
        }
        value = parsed;
        return true;
    } catch (...) {
        return false;
    }
}
//判断字符串能否转成小数
bool readDouble(const std::string& text, double& value) {
    try {
        std::size_t used = 0;
        const double parsed = std::stod(text, &used);
        if (used != text.size()) {
            return false;
        }
        value = parsed;
        return true;
    } catch (...) {
        return false;
    }
}

// ------------------------------------------------------------
// 显示类函数
// ------------------------------------------------------------

void showResources(const Library& library) {
    std::cout << "---- 资源列表 ----\n";
    for (const Resource* resource : library.resources()) {
        // *resource 能直接输出，是因为 Resource.h 里重载了 operator<<
        std::cout << "  " << *resource << '\n';
    }
}

void showReaders(const Library& library) {
    std::cout << "---- 读者列表 ----\n";
    for (const Reader* reader : library.readers()) {
        std::cout << "  " << *reader << '\n';
    }
}

void showRecords(const Library& library) {
    std::cout << "---- 借阅记录 ----\n";
    for (const BorrowRecord& record : library.records()) {
        std::cout << "  ";
        record.print(std::cout, library.today());
        std::cout << '\n';
    }
}

// 查询：把命中的资源一条条打出来
void searchUI(const Library& library) {
    const std::string keyword = ask("查询关键词（条码/书名/作者/ISBN/出版社/地址）：");//输入关键词
    const std::vector<Resource*> hits = library.searchResources(keyword);//调用 Library::searchResources 来查找资源
    if (hits.empty()) {
        std::cout << "没有匹配的资源。\n";
        return;
    }
    std::cout << "---- 找到 " << hits.size() << " 条 ----\n";
    for (const Resource* resource : hits) {
        std::cout << "  " << *resource << '\n';
    }
}

// ------------------------------------------------------------
// 添加资源：分三种类型输入。每类问的字段不同，这是继承带来的自然结果。
// ------------------------------------------------------------
void addResourceUI(Library& library) {
    std::cout << "资源类型：1 图书   2 期刊   3 电子资源\n";
    const std::string typeText = ask("请选择：");

    const std::string barcode = ask("条码：");
    if (library.findResource(barcode) != nullptr) {
        std::cout << "[失败] 条码 " << barcode << " 已存在。\n";
        return;
    }
    const std::string title = ask("名称：");

    int copies = 1;
    if (!readInt(ask("总册数："), copies) || copies < 1 || copies > 999) {
        std::cout << "[失败] 册数必须是 1~999 的整数。\n";
        return;
    }

    if (typeText == "1") {
        const std::string author = ask("作者：");
        const std::string isbn = ask("ISBN：");
        if (!Book::isValidIsbn(isbn)) {
            std::cout << "[失败] ISBN 不合法（去掉 '-' 后必须是 10 或 13 位数字）。\n";
            return;
        }
        double price = 0.0;
        if (!readDouble(ask("定价（元）："), price) || price < 0.0) {
            std::cout << "[失败] 定价格式不对。\n";
            return;
        }
        int pages = 100;
        if (!readInt(ask("页数："), pages) || pages < 1) {
            std::cout << "[失败] 页数格式不对。\n";
            return;
        }
        const std::string publisher = ask("出版社：");
        library.addResource(new Book(barcode, title, copies, author, isbn, price,
                                     pages, publisher));
        std::cout << "[成功] 已添加图书《" << title << "》。\n";
    } else if (typeText == "2") {
        int issue = 1;
        if (!readInt(ask("期号："), issue) || issue < 1) {
            std::cout << "[失败] 期号格式不对。\n";
            return;
        }
        const std::string publisher = ask("出版单位：");
        library.addResource(
            new Magazine(barcode, title, copies, issue, publisher));
        std::cout << "[成功] 已添加期刊《" << title << "》。\n";
    } else if (typeText == "3") {
        const std::string url = ask("访问地址：");
        const std::string format = ask("文件格式（PDF/EPUB/MP4...）：");
        double sizeMb = 0.0;
        if (!readDouble(ask("大小（MB）："), sizeMb) || sizeMb <= 0.0) {
            std::cout << "[失败] 大小格式不对。\n";
            return;
        }
        library.addResource(
            new EResource(barcode, title, copies, url, format, sizeMb));
        std::cout << "[成功] 已添加电子资源《" << title << "》。\n";
    } else {
        std::cout << "[失败] 没有这种资源类型。\n";
    }
}

// ------------------------------------------------------------
// 修改资源：先打印现状，再逐项问。直接回车 = 这一项不改。
// ------------------------------------------------------------
void modifyResourceUI(Library& library) {
    Resource* resource = library.findResource(ask("要修改的资源条码："));
    if (resource == nullptr) {
        std::cout << "[失败] 找不到这个条码。\n";
        return;
    }
    std::cout << "当前：" << *resource << '\n';

    const std::string title = ask("新名称（回车不改）：");
    if (!title.empty() && !resource->setTitle(title)) {
        std::cout << "  名称不合法，保持原值。\n";
    }

    if (resource->type() == ResourceType::Book) {
        // 这里必须转成 Book* 才能调 setPrice —— 基类没有价格这个概念
        Book* book = dynamic_cast<Book*>(resource);
        if (book == nullptr) {
            return;
        }
        const std::string priceText = ask("新定价（回车不改）：");
        double price = 0.0;
        if (!priceText.empty()) {
            if (readDouble(priceText, price) && book->setPrice(price)) {
                std::cout << "  定价已改为 " << money(price) << " 元。\n";
            } else {
                std::cout << "  定价不合法（0~9999），保持原值。\n";
            }
        }
        const std::string pagesText = ask("新页数（回车不改）：");
        int pages = 0;
        if (!pagesText.empty()) {
            if (readInt(pagesText, pages) && book->setPages(pages)) {
                std::cout << "  页数已改为 " << pages << "。\n";
            } else {
                std::cout << "  页数不合法（1~9999），保持原值。\n";
            }
        }
        const std::string publisher = ask("新出版社（回车不改）：");
        if (!publisher.empty() && !book->setPublisher(publisher)) {
            std::cout << "  出版社不合法，保持原值。\n";
        }
        const std::string isbn = ask("新 ISBN（回车不改）：");
        if (!isbn.empty()) {
            if (book->setIsbn(isbn)) {
                std::cout << "  ISBN 已修改。\n";
            } else {
                std::cout << "  ISBN 不合法（10 或 13 位数字），保持原值。\n";
            }
        }
    } else if (resource->type() == ResourceType::Magazine) {
        Magazine* magazine = dynamic_cast<Magazine*>(resource);
        if (magazine == nullptr) {
            return;
        }
        const std::string issueText = ask("新期号（回车不改）：");
        int issue = 0;
        if (!issueText.empty()) {
            if (readInt(issueText, issue) && magazine->setIssue(issue)) {
                std::cout << "  期号已改为 " << issue << "。\n";
            } else {
                std::cout << "  期号不合法（1~9999），保持原值。\n";
            }
        }
        const std::string publisher = ask("新出版单位（回车不改）：");
        if (!publisher.empty() && !magazine->setPublisher(publisher)) {
            std::cout << "  出版单位不合法，保持原值。\n";
        }
    } else {
        EResource* e = dynamic_cast<EResource*>(resource);
        if (e == nullptr) {
            return;
        }
        const std::string url = ask("新地址（回车不改）：");
        if (!url.empty() && !e->setUrl(url)) {
            std::cout << "  地址不合法，保持原值。\n";
        }
        const std::string format = ask("新格式（回车不改）：");
        if (!format.empty() && !e->setFormat(format)) {
            std::cout << "  格式不合法，保持原值。\n";
        }
        const std::string sizeText = ask("新大小 MB（回车不改）：");
        double sizeMb = 0.0;
        if (!sizeText.empty()) {
            if (readDouble(sizeText, sizeMb) && e->setSizeMb(sizeMb)) {
                std::cout << "  大小已修改。\n";
            } else {
                std::cout << "  大小不合法，保持原值。\n";
            }
        }
    }
    std::cout << "修改后：" << *resource << '\n';
}

// ------------------------------------------------------------
// 增减册数：输入正数是加，负数是减
// ------------------------------------------------------------
void changeCopiesUI(Library& library) {
    const std::string barcode = ask("资源条码：");
    const std::string text = ask("增减册数（正数增加，负数减少，例如 2 或 -1）：");
    int count = 0;
    if (!readInt(text, count) || count == 0) {
        std::cout << "[失败] 数量必须是正整数或负整数。\n";
        return;
    }
    std::string message;
    const bool ok = (count > 0)
                        ? library.addCopies(barcode, count, message)
                        : library.removeCopies(barcode, -count, message);
    std::cout << (ok ? "[成功] " : "[失败] ") << message << '\n';
}

// ------------------------------------------------------------
// 添加读者：学生 / 教师
// ------------------------------------------------------------
void addReaderUI(Library& library) {
    std::cout << "读者类型：1 学生   2 教师\n";
    const std::string typeText = ask("请选择：");
    if (typeText != "1" && typeText != "2") {
        std::cout << "[失败] 没有这种读者类型。\n";
        return;
    }

    const std::string id = ask("编号（学号/工号）：");
    if (library.findReader(id) != nullptr) {
        std::cout << "[失败] 编号 " << id << " 已存在。\n";
        return;
    }
    const std::string name = ask("姓名：");
    const std::string department = ask("院系：");
    // 现在不做登录了，密码统一给个默认值，字段留着是为了兼容存档格式
    const std::string password = "123456";

    const int defaultMax = (typeText == "1") ? Config::kStudentMaxBorrow
                                             : Config::kTeacherMaxBorrow;
    const std::string maxText = ask("最大借阅数（回车用默认 " +
                                    std::to_string(defaultMax) + "）：");
    int maxBorrow = defaultMax;
    if (!maxText.empty() && !readInt(maxText, maxBorrow)) {
        std::cout << "[失败] 最大借阅数格式不对。\n";
        return;
    }

    if (typeText == "1") {
        library.addReader(
            new Student(id, name, password, maxBorrow, department));
    } else {
        library.addReader(
            new Teacher(id, name, password, maxBorrow, department));
    }
    std::cout << "[成功] 已添加" << (typeText == "1" ? "学生 " : "教师 ") << name
              << "。\n";
}

// ------------------------------------------------------------
// 修改读者：只能改姓名和院系（编号是主键，改了借阅记录就对不上了）
// ------------------------------------------------------------
void modifyReaderUI(Library& library) {
    Reader* reader = library.findReader(ask("读者编号："));
    if (reader == nullptr) {
        std::cout << "[失败] 找不到这个读者。\n";
        return;
    }
    std::cout << "当前：" << *reader << '\n';

    const std::string name = ask("新姓名（回车不改）：");
    if (!name.empty()) {
        if (reader->setName(name)) {
            std::cout << "  姓名已改为 " << name << "。\n";
        } else {
            std::cout << "  姓名不合法，保持原值。\n";
        }
    }
    const std::string department = ask("新院系（回车不改）：");
    if (!department.empty()) {
        if (reader->setDepartment(department)) {
            std::cout << "  院系已改为 " << department << "。\n";
        } else {
            std::cout << "  院系不合法，保持原值。\n";
        }
    }
    std::cout << "修改后：" << *reader << '\n';
}

// ------------------------------------------------------------
// 删除读者：先把这个人的现状打出来（借了几本、欠多少钱），
// 让操作的人看清代价，再二次确认。真正的校验在 Library::removeReader 里。
// ------------------------------------------------------------
void deleteReaderUI(Library& library) {
    const std::string id = ask("要删除的读者编号：");
    const Reader* reader = library.findReader(id);
    if (reader == nullptr) {
        std::cout << "[失败] 找不到编号为 " << id << " 的读者。\n";
        return;
    }
    std::cout << "当前：" << *reader << '\n';

    const std::string sure = ask("确认删除？(y/N)：");
    if (sure != "y" && sure != "Y") {
        std::cout << "已取消。\n";
        return;
    }

    // 注意：removeReader 成功后会 delete 掉这个对象，
    // 所以上面先把该打印的都打印完，下面不再碰 reader 指针。
    std::string message;
    if (library.removeReader(id, message)) {
        std::cout << "[成功] " << message << '\n';
    } else {
        std::cout << "[失败] " << message << '\n';
    }
}

// ------------------------------------------------------------
// 演示数据：第一次运行、或按 g 恢复时调用
// 参数顺序：Book(条码, 书名, 册数, 作者, ISBN, 定价, 页数, 出版社)
// ------------------------------------------------------------
void seed(Library& library) {
    // ---- 图书 8 本 ----
    library.addResource(new Book("B001", "C++ Primer", 2, "Lippman",
                                 "978-7-121-15535-2", 128.0, 1000,
                                 "人民邮电出版社"));
    library.addResource(new Book("B002", "算法导论", 1, "Cormen",
                                 "978-7-111-40701-0", 99.0, 780,
                                 "机械工业出版社"));
    library.addResource(new Book("B003", "深入理解计算机系统", 2, "Bryant",
                                 "978-7-111-54493-7", 139.0, 737,
                                 "机械工业出版社"));
    library.addResource(new Book("B004", "数据结构（C++版）", 3, "邓俊辉",
                                 "978-7-302-42328-8", 59.0, 456,
                                 "清华大学出版社"));
    library.addResource(new Book("B005", "设计模式", 1, "Gamma",
                                 "978-7-111-07575-2", 79.0, 395,
                                 "机械工业出版社"));
    library.addResource(new Book("B006", "操作系统概念", 2, "Silberschatz",
                                 "978-7-111-52369-7", 89.0, 620,
                                 "机械工业出版社"));
    library.addResource(new Book("B007", "计算机网络：自顶向下方法", 1,
                                 "Kurose", "978-7-111-59971-5", 89.0, 580,
                                 "机械工业出版社"));
    library.addResource(new Book("B008", "代码整洁之道", 2, "Martin",
                                 "978-7-115-21687-8", 59.0, 388,
                                 "人民邮电出版社"));

    // ---- 期刊 3 本：Magazine(条码, 刊名, 册数, 期号, 出版单位) ----
    library.addResource(new Magazine("M001", "程序员", 3, 2024, "CSDN"));
    library.addResource(
        new Magazine("M002", "中国国家地理", 2, 2023, "中国国家地理杂志社"));
    library.addResource(
        new Magazine("M003", "三联生活周刊", 1, 2024, "生活·读书·新知三联书店"));

    // ---- 电子资源 2 个：EResource(条码, 名称, 册数, 地址, 格式, 大小MB) ----
    library.addResource(new EResource("E001", "C++ 标准库参考手册", 3,
                                      "https://zh.cppreference.com", "HTML",
                                      45.0));
    library.addResource(new EResource("E002", "MIT 算法公开课", 2,
                                      "https://ocw.mit.edu/6-006", "MP4",
                                      1200.0));

    // ---- 读者 5 人：3 个学生 + 2 个教师 ----
    library.addReader(new Student("S001", "张三", "123456",
                                  Config::kStudentMaxBorrow, "计算机学院"));
    library.addReader(new Student("S002", "李四", "123456",
                                  Config::kStudentMaxBorrow, "计算机学院"));
    library.addReader(new Student("S003", "王五", "123456",
                                  Config::kStudentMaxBorrow, "软件学院"));
    library.addReader(new Teacher("T001", "李老师", "123456",
                                  Config::kTeacherMaxBorrow, "计算机学院"));
    library.addReader(new Teacher("T002", "赵老师", "123456",
                                  Config::kTeacherMaxBorrow, "软件学院"));

    // ---- 预置 2 条借阅记录，让“6 借阅记录”和“4 还书”一进去就有东西看 ----
    // 借书日期自动取当前天数（today_），这里忽略返回值和提示，纯造数据。
    std::string ignored;
    library.borrow("S002", "B003", ignored); // 李四借走《深入理解计算机系统》
    library.borrow("T002", "B005", ignored); // 赵老师借走《设计模式》

    std::cout << "已生成演示数据：8 本书、3 本期刊、2 个电子资源、3 个学生、"
                 "2 个教师，其中 2 条借阅记录。\n";
}

} // namespace
//菜单页面
int main() {
#ifdef _WIN32
    // 把控制台的输出/输入代码页都切成 UTF-8，否则中文显示成乱码
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    SetConsoleTitleW(L"图书借阅系统（精简版）");
#endif

    Library library;
    std::string message;
    library.load(".", message);
    if (library.resources().empty()) {
        seed(library);
    }

    bool running = true;
    while (running) {
        std::cout << "\n===== 图书借阅系统  今天是第 " << library.today()
                  << " 天 =====\n"
                  << "  1 查看资源      2 查看读者      3 借书          4 还书\n"
                  << "  5 缴罚款        6 借阅记录      7 推进一天      8 保存\n"
                  << "  9 查询资源     10 添加资源     11 修改资源     12 删除资源\n"
                  << " 13 增减册数     14 添加读者     15 修改读者     16 删除读者\n"
                  << " 17 恢复演示\n"
                  << "  0 退出\n"
                  << "请选择：";

        const std::string choice = ask("");
        //菜单选项的处理逻辑，调用不同的函数来处理不同的操作
        if (choice == "1") {
            showResources(library);
        } else if (choice == "2") {
            showReaders(library);
        } else if (choice == "3" || choice == "4") {
            const std::string readerId = ask("读者编号：");
            const std::string barcode = ask("资源条码：");

            const bool ok = (choice == "3")
                                ? library.borrow(readerId, barcode, message)
                                : library.giveBack(readerId, barcode, message);
            std::cout << (ok ? "[成功] " : "[失败] ") << message << '\n';
        } else if (choice == "5") {
            const std::string readerId = ask("读者编号：");

            // 第一步：先查人、先把应缴金额显示出来，再问交多少。
            // （先显示再收钱，用户才知道该交多少，不会盲输）
            const Reader* reader = library.findReader(readerId);
            if (reader == nullptr) {
                std::cout << "[失败] 找不到编号为 " << readerId << " 的读者。\n";
            } else if (reader->unpaidFine() <= 0.0) {
                std::cout << reader->name() << "（" << reader->id()
                          << "）没有未缴罚款，无需缴款。\n";
            } else {
                const double owed = reader->unpaidFine();
                std::cout << reader->name() << "（" << reader->id() << "）\n"
                          << "  当前未缴罚款：" << money(owed) << " 元\n"
                          << "  本次缴款金额（0 取消，直接回车＝全额 "
                          << money(owed) << " 元）：";
                const std::string text = ask("");

                double amount = owed; // 直接回车就默认全额缴清
                const bool parsed = text.empty() || readDouble(text, amount);
                if (!parsed) {
                    std::cout << "[失败] 金额格式不对。\n";
                } else if (amount <= 0.0) {
                    std::cout << "已取消缴款。\n";
                } else {
                    const bool ok = library.payFine(readerId, amount, message);
                    std::cout << (ok ? "[成功] " : "[失败] ") << message << '\n';
                }
            }
        } else if (choice == "6") {
            showRecords(library);
        } else if (choice == "7") {
            library.nextDay();
            std::cout << "时间推进到第 " << library.today() << " 天。\n";
        } else if (choice == "8") {
            library.save(".", message);
            std::cout << message << '\n';
        } else if (choice == "9") {
            searchUI(library);
        } else if (choice == "10") {
            addResourceUI(library);
        } else if (choice == "11") {
            modifyResourceUI(library);
        } else if (choice == "12") {
            const std::string barcode = ask("要删除的资源条码：");
            if (library.removeResource(barcode, message)) {
                std::cout << "[成功] " << message << '\n';
            } else {
                std::cout << "[失败] " << message << '\n';
            }
        } else if (choice == "13") {
            changeCopiesUI(library);
        } else if (choice == "14") {
            addReaderUI(library);
        } else if (choice == "15") {
            modifyReaderUI(library);
        } else if (choice == "16") {
            deleteReaderUI(library);
        } else if (choice == "17") {
            // 恢复演示数据：会清空现有全部数据，先确认
            const std::string sure = ask("这会清空现有全部数据，确定？(y/N)：");
            if (sure == "y" || sure == "Y") {
                library.clearAll();
                seed(library);
            } else {
                std::cout << "已取消。\n";
            }
        } else if (choice == "0") {
            running = false;
        } else {
            std::cout << "输入无效，请重新选择。\n";
        }
    }
    return 0;
}
