#include "LibrarySystem.h"

#include <iostream>
#include <limits>
#include <string>

namespace {
void clearInput() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

std::string readLine(const char* prompt) {
    std::string value;
    std::cout << prompt;
    std::getline(std::cin, value);
    return value;
}
}

int main() {
    LibrarySystem library;
    if (!library.loadFromFile("library_data.txt")) {
        library.addBook("101", "C++ Primer", "Stanley B. Lippman",
                        "人民邮电出版社", 5);
        library.addBook("102", "数据结构", "严蔚敏", "清华大学出版社", 8);
        library.addUser("学生", "5120256638", "演示学生", "计算机学院");
        library.addUser("教师", "T001", "演示教师", "计算机学院");
    }

    bool running = true;
    while (running) {
        std::cout << "\n===== 图书馆借阅管理系统 =====\n"
                  << "1. 查看图书  2. 查看用户  3. 添加图书\n"
                  << "4. 添加用户  5. 借阅图书  6. 归还图书\n"
                  << "7. 查看个人借阅记录\n"
                  << "8. 修改图书  9. 修改用户\n"
                  << "10. 查询图书  11. 查询用户\n"
                  << "0. 保存并退出\n请选择：";
        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            clearInput();
            std::cout << "请输入有效数字。\n";
            continue;
        }
        clearInput();
        switch (choice) {
        case 1:
            library.listBooks();
            break;
        case 2:
            library.listUsers();
            break;
        case 3: {
            std::string id = readLine("图书编号：");
            std::string title = readLine("书名：");
            std::string author = readLine("作者：");
            std::string publisher = readLine("出版社：");
            std::cout << "库存：";
            int stock;
            if (!(std::cin >> stock) || stock < 0) {
                std::cin.clear();
                clearInput();
                std::cout << "库存必须是非负整数。\n";
                break;
            }
            clearInput();
            std::cout << (library.addBook(id, title, author, publisher, stock)
                              ? "添加成功。\n" : "添加失败，编号重复或输入无效。\n");
            break;
        }
        case 4: {
            std::string type = readLine("类型（学生/教师）：");
            std::string id = readLine("学号/工号：");
            std::string name = readLine("姓名：");
            std::string department = readLine("院系：");
            std::cout << (library.addUser(type, id, name, department)
                              ? "添加成功。\n" : "添加失败，类型错误或编号重复。\n");
            break;
        }
        case 5: {
            std::string userId = readLine("借阅人编号：");
            std::string bookId = readLine("图书编号：");
            library.borrowBook(userId, bookId);
            break;
        }
        case 6: {
            std::string userId = readLine("借阅人编号：");
            std::string bookId = readLine("图书编号：");
            library.returnBook(userId, bookId);
            break;
        }
        case 7: {
            std::string userId = readLine("用户编号：");
            library.listBorrowRecords(userId);
            break;
        }
        case 8: {
            std::string id = readLine("要修改的图书编号：");
            std::string title = readLine("新书名：");
            std::string author = readLine("新作者：");
            std::string publisher = readLine("新出版社：");
            std::cout << "新库存：";
            int stock;
            if (!(std::cin >> stock) || stock < 0) {
                std::cin.clear();
                clearInput();
                std::cout << "库存必须是非负整数。\n";
                break;
            }
            clearInput();
            std::cout << (library.updateBook(id, title, author, publisher, stock)
                              ? "图书信息修改成功。\n"
                              : "修改失败，图书不存在或输入无效。\n");
            break;
        }
        case 9: {
            std::string id = readLine("要修改的用户编号：");
            std::string name = readLine("新姓名：");
            std::string department = readLine("新院系：");
            std::cout << (library.updateUser(id, name, department)
                              ? "用户信息修改成功。\n"
                              : "修改失败，用户不存在或姓名为空。\n");
            break;
        }
        case 10: {
            std::string keyword = readLine("图书编号、书名、作者或出版社关键词：");
            library.searchBooks(keyword);
            break;
        }
        case 11: {
            std::string keyword = readLine("用户编号、姓名、院系或类型关键词：");
            library.searchUsers(keyword);
            break;
        }
        case 0:
            if (!library.saveToFile("library_data.txt"))
                std::cout << "保存失败，请检查程序目录的写入权限。\n";
            else
                std::cout << "数据已保存，程序退出。\n";
            running = false;
            break;
        default:
            std::cout << "无效选项。\n";
        }
    }
    return 0;
}
