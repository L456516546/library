#include "Person.h"

#include <utility>

Person::Person(std::string id, std::string name, std::string department)
    : id_(std::move(id)), name_(std::move(name)),
      department_(std::move(department)) {}

const std::string& Person::getId() const { return id_; }
const std::string& Person::getName() const { return name_; }
const std::string& Person::getDepartment() const { return department_; }

void Person::updateInfo(std::string name, std::string department) {
    name_ = std::move(name);
    department_ = std::move(department);
}

int Student::getMaxBorrow() const { return 5; }
std::string Student::getType() const { return "学生"; }

int Teacher::getMaxBorrow() const { return 10; }
std::string Teacher::getType() const { return "教师"; }
