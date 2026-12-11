#pragma once

#include <string>

class Book {
private:
    std::string id_;
    std::string title_;
    std::string author_;
    std::string publisher_;
    int stock_;

public:
    Book(std::string id, std::string title, std::string author,
         std::string publisher, int stock);

    const std::string& getId() const;
    const std::string& getTitle() const;
    const std::string& getAuthor() const;
    const std::string& getPublisher() const;
    int getStock() const;
    bool borrow();
    void returnBook();
    void updateInfo(std::string title, std::string author,
                    std::string publisher, int stock);
    void display() const;
};
