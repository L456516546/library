#pragma once

#include "Book.h"
#include "Person.h"

#include <map>
#include <memory>
#include <string>
#include <vector>

class LibrarySystem {
private:
    std::vector<std::unique_ptr<Book>> books_;
    std::vector<std::unique_ptr<Person>> users_;
    std::map<std::string, std::map<std::string, int>> records_;

    Book* findBook(const std::string& id) const;
    Person* findUser(const std::string& id) const;

public:
    bool loadFromFile(const std::string& filename);
    bool saveToFile(const std::string& filename) const;
    bool addBook(const std::string& id, const std::string& title,
                 const std::string& author, const std::string& publisher,
                 int stock);
    bool addUser(const std::string& type, const std::string& id,
                 const std::string& name, const std::string& department);
    bool updateBook(const std::string& id, const std::string& title,
                    const std::string& author, const std::string& publisher,
                    int stock);
    bool updateUser(const std::string& id, const std::string& name,
                    const std::string& department);
    void listBooks() const;
    void listUsers() const;
    void searchBooks(const std::string& keyword) const;
    void searchUsers(const std::string& keyword) const;
    void listBorrowRecords(const std::string& userId) const;
    void borrowBook(const std::string& userId, const std::string& bookId);
    void returnBook(const std::string& userId, const std::string& bookId);
};
