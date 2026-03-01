#include "Student.hpp"

#include <iostream>

Student::Student(const std::string& name, const std::string& recordNumber)
    : Person(name), recordBook(recordNumber) {}

RecordBook& Student::getRecordBook() {
    return recordBook;
}

const RecordBook& Student::getRecordBook() const {
    return recordBook;
}

void Student::addGrade(double grade) {
    recordBook.addGrade(grade);
}

double Student::getAverage() const {
    return recordBook.calculateAverage();
}

void Student::print() const {
    std::cout << "Student: " << name
        << ", record book: " << recordBook.getNumber()
        << ", average: " << getAverage() << '\n';
    recordBook.printGrades();
}