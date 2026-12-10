# 图书借阅管理系统（C++ OOP 课程设计）

面向对象程序设计课程设计作业。系统用两个继承体系演示封装、继承、多态与组合/依赖关系：
`Resource → Book / Magazine / EResource`，`Reader → Student / Teacher`，
`Library` 以组合方式持有三张表，`BorrowRecord` 作为两者之间的关联记录。

## 环境

- Windows 10/11 + Visual Studio 2022（MSVC 19.51，C++17）
- 控制台程序，源码 UTF-8，启动时 `SetConsoleOutputCP(CP_UTF8)` 解决中文乱码

## 构建与运行

```
用 Visual Studio 打开 library_min.sln，Ctrl+Shift+B 生成，F5 运行
或双击 运行.bat（调用 bin\Debug\library_min.exe）
```

数据文件 `resources.txt` / `readers.txt` / `records.txt` 生成在**当前工作目录**，
首次运行若无存档会自动写入 13 个资源、5 个读者的演示数据。

## 目录

```
include/   10 个头文件（接口与类定义）
src/       10 个实现文件
library_min.sln / .vcxproj   工程文件
```

## 设计要点

- **模板方法**：`Resource::print()` / `toDataLine()` 调纯虚 `typeName()` / `printExtra()` / `extraLine()`；
  `Reader::borrow()` 调纯虚 `loanDaysFor()`，学生 30/15/7 天、教师 60/30/14 天
- **单一数据源**：`availableCopies_` 与 `borrowed_` 不落盘，读档时按未归还记录重算
- **快照**：`BorrowRecord` 存书名副本，历史记录不被后续修改污染
- **虚拟时钟**：`today_` 为整数天数，所有逾期计算退化为减法，菜单 7 可推进时间
- **所有权**：`Library` 持有裸指针并负责 `delete`，禁用拷贝避免二次释放
