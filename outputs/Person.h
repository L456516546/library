#pragma once

#include <string>

class Person {
protected:
    std::string id_;
    std::string name_;
    std::string department_;

public:
    Person(std::string id, std::string name, std::string department);
    virtual ~Person() = default;

    const std::string& getId() const;
    const std::string& getName() const;
    const std::string& getDepartment() const;
    void updateInfo(std::string name, std::string department);
    virtual int getMaxBorrow() const = 0;
    virtual std::string getType() const = 0;
};

class Student : public Person {
public:
    using Person::Person;
    int getMaxBorrow() const override;
    std::string getType() const override;
};

class Teacher : public Person {
public:
    using Person::Person;
    int getMaxBorrow() const override;
    std::string getType() const override;
};
