#include "LibrarySystem.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

Book* LibrarySystem::findBook(const std::string& id) const {
    for (const auto& book : books_)
        if (book->getId() == id) return book.get();
    return nullptr;
}

Person* LibrarySystem::findUser(const std::string& id) const {
    for (const auto& user : users_)
        if (user->getId() == id) return user.get();
    return nullptr;
}

bool LibrarySystem::addBook(const std::string& id, const std::string& title,
                            const std::string& author,
                            const std::string& publisher, int stock) {
    if (id.empty() || title.empty() || stock < 0 || findBook(id)) return false;
    books_.push_back(std::make_unique<Book>(id, title, author, publisher, stock));
    return true;
}

bool LibrarySystem::addUser(const std::string& type, const std::string& id,
                            const std::string& name,
                            const std::string& department) {
    if (id.empty() || name.empty() || findUser(id)) return false;
    if (type == "学生")
        users_.push_back(std::make_unique<Student>(id, name, department));
    else if (type == "教师")
        users_.push_back(std::make_unique<Teacher>(id, name, department));
    else
        return false;
    return true;
}

bool LibrarySystem::updateBook(const std::string& id,
                               const std::string& title,
                               const std::string& author,
                               const std::string& publisher, int stock) {
    Book* book = findBook(id);
    if (!book || title.empty() || stock < 0) return false;
    book->updateInfo(title, author, publisher, stock);
    return true;
}

bool LibrarySystem::updateUser(const std::string& id, const std::string& name,
                               const std::string& department) {
    Person* user = findUser(id);
    if (!user || name.empty()) return false;
    user->updateInfo(name, department);
    return true;
}

void LibrarySystem::listBooks() const {
    if (books_.empty()) std::cout << "暂无图书。\n";
    for (const auto& book : books_) book->display();
}

void LibrarySystem::listUsers() const {
    if (users_.empty()) std::cout << "暂无用户。\n";
    for (const auto& user : users_)
        std::cout << user->getId() << "\t" << user->getName() << "\t"
                  << user->getType() << "\t院系：" << user->getDepartment()
                  << "\t借阅上限：" << user->getMaxBorrow() << '\n';
}

void LibrarySystem::searchBooks(const std::string& keyword) const {
    if (keyword.empty()) {
        std::cout << "查询内容不能为空。\n";
        return;
    }

    bool found = false;
    for (const auto& book : books_) {
        if (book->getId().find(keyword) != std::string::npos ||
            book->getTitle().find(keyword) != std::string::npos ||
            book->getAuthor().find(keyword) != std::string::npos ||
            book->getPublisher().find(keyword) != std::string::npos) {
            book->display();
            found = true;
        }
    }
    if (!found) std::cout << "未找到匹配图书。\n";
}

void LibrarySystem::searchUsers(const std::string& keyword) const {
    if (keyword.empty()) {
        std::cout << "查询内容不能为空。\n";
        return;
    }

    bool found = false;
    for (const auto& user : users_) {
        if (user->getId().find(keyword) != std::string::npos ||
            user->getName().find(keyword) != std::string::npos ||
            user->getDepartment().find(keyword) != std::string::npos ||
            user->getType().find(keyword) != std::string::npos) {
            std::cout << user->getId() << "\t" << user->getName() << "\t"
                      << user->getType() << "\t院系："
                      << user->getDepartment() << "\t借阅上限："
                      << user->getMaxBorrow() << '\n';
            found = true;
        }
    }
    if (!found) std::cout << "未找到匹配用户。\n";
}

void LibrarySystem::listBorrowRecords(const std::string& userId) const {
    Person* user = findUser(userId);
    if (!user) { std::cout << "用户不存在。\n"; return; }

    std::cout << user->getName() << "（" << userId << "）的借阅记录：\n";
    auto record = records_.find(userId);
    if (record == records_.end() || record->second.empty()) {
        std::cout << "暂无借阅记录。\n";
        return;
    }

    for (const auto& [bookId, quantity] : record->second) {
        Book* book = findBook(bookId);
        if (book)
            std::cout << bookId << "\t" << book->getTitle()
                      << "\t借阅数量：" << quantity << '\n';
        else
            std::cout << bookId << "\t图书档案不存在。\n";
    }
}

void LibrarySystem::borrowBook(const std::string& userId,
                               const std::string& bookId) {
    Person* user = findUser(userId);
    Book* book = findBook(bookId);
    if (!user) { std::cout << "用户不存在。\n"; return; }
    if (!book) { std::cout << "图书不存在。\n"; return; }

    auto& borrowed = records_[userId];
    int borrowedCount = 0;
    for (const auto& [id, quantity] : borrowed) {
        borrowedCount += quantity;
    }
    if (borrowedCount >= user->getMaxBorrow()) {
        std::cout << user->getType() << "已达借阅上限（"
                  << user->getMaxBorrow() << "）。\n";
        return;
    }
    if (!book->borrow()) { std::cout << "库存不足。\n"; return; }
    ++borrowed[bookId];
    std::cout << "借阅成功。\n";
}

void LibrarySystem::returnBook(const std::string& userId,
                               const std::string& bookId) {
    auto record = records_.find(userId);
    if (record == records_.end()) { std::cout << "无借阅记录。\n"; return; }
    auto copy = record->second.find(bookId);
    if (copy == record->second.end()) { std::cout << "该用户未借此书。\n"; return; }
    Book* book = findBook(bookId);
    if (!book) { std::cout << "图书档案不存在，无法完成归还。\n"; return; }
    book->returnBook();
    if (--copy->second == 0) record->second.erase(copy);
    if (record->second.empty()) records_.erase(record);
    std::cout << "归还成功。\n";
}

bool LibrarySystem::saveToFile(const std::string& filename) const {
    std::ofstream out(filename, std::ios::trunc);
    if (!out) return false;
    for (const auto& book : books_)
        out << "B " << std::quoted(book->getId()) << ' '
            << std::quoted(book->getTitle()) << ' '
            << std::quoted(book->getAuthor()) << ' '
            << std::quoted(book->getPublisher()) << ' '
            << book->getStock() << '\n';
    for (const auto& user : users_)
        out << "U " << std::quoted(user->getType()) << ' '
            << std::quoted(user->getId()) << ' '
            << std::quoted(user->getName()) << ' '
            << std::quoted(user->getDepartment()) << '\n';
    for (const auto& [userId, books] : records_)
        for (const auto& [bookId, quantity] : books)
            out << "R " << std::quoted(userId) << ' '
                << std::quoted(bookId) << ' ' << quantity << '\n';
    return static_cast<bool>(out);
}

bool LibrarySystem::loadFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) return false;
    std::string line;
    while (std::getline(in, line)) {
        std::istringstream row(line);
        char kind;
        row >> kind;
        if (!row) continue;
        if (kind == 'B') {
            std::string id, title, author, publisher;
            int stock;
            if (row >> std::quoted(id) >> std::quoted(title) >>
                std::quoted(author) >> std::quoted(publisher) >> stock)
                addBook(id, title, author, publisher, stock);
        } else if (kind == 'U') {
            std::string type, id, name, department;
            if (row >> std::quoted(type) >> std::quoted(id) >>
                std::quoted(name) >> std::quoted(department))
                addUser(type, id, name, department);
        } else if (kind == 'R') {
            std::string userId, bookId;
            if (!(row >> std::quoted(userId) >> std::quoted(bookId))) continue;
            int quantity = 1;
            if (!(row >> quantity)) {
                if (!row.eof()) continue;
            } else if (quantity <= 0) {
                continue;
            }
            if (findUser(userId) && findBook(bookId))
                records_[userId][bookId] += quantity;
        }
    }
    return true;
}
