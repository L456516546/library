#include "Book.h"

#include <iostream>
#include <utility>

Book::Book(std::string id, std::string title, std::string author,
           std::string publisher, int stock)
    : id_(std::move(id)), title_(std::move(title)),
      author_(std::move(author)), publisher_(std::move(publisher)),
      stock_(stock < 0 ? 0 : stock) {}

const std::string& Book::getId() const { return id_; }
const std::string& Book::getTitle() const { return title_; }
const std::string& Book::getAuthor() const { return author_; }
const std::string& Book::getPublisher() const { return publisher_; }
int Book::getStock() const { return stock_; }

bool Book::borrow() {
    if (stock_ <= 0) return false;
    --stock_;
    return true;
}

void Book::returnBook() { ++stock_; }

void Book::updateInfo(std::string title, std::string author,
                      std::string publisher, int stock) {
    title_ = std::move(title);
    author_ = std::move(author);
    publisher_ = std::move(publisher);
    stock_ = stock;
}

void Book::display() const {
    std::cout << id_ << "\t" << title_ << "\t作者：" << author_
              << "\t出版社：" << publisher_ << "\t库存：" << stock_ << '\n';
}
