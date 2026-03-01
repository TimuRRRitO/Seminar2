#pragma once

#include "Person.hpp"
#include "RecordBook.hpp"

class Student : public Person {
private:
    RecordBook recordBook;

public:
    Student() = delete;
    explicit Student(const std::string& name,
        const std::string& recordNumber);

    RecordBook& getRecordBook();
    const RecordBook& getRecordBook() const;

    void addGrade(double grade);
    double getAverage() const;

    void print() const override;
};