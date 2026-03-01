#include "RecordBook.hpp"

#include <iostream>
#include <numeric>

RecordBook::RecordBook(const std::string& number)
    : number(number) {}

const std::string& RecordBook::getNumber() const {
    return number;
}

void RecordBook::setNumber(const std::string& newNumber) {
    number = newNumber;
}

void RecordBook::addGrade(double grade) {
    grades.push_back(grade);
}

const std::vector<double>& RecordBook::getGrades() const {
    return grades;
}

double RecordBook::calculateAverage() const {
    if (grades.empty()) {
        return 0.0;
    }
    double sum = std::accumulate(grades.begin(), grades.end(), 0.0);
    return sum / static_cast<double>(grades.size());
}

void RecordBook::printGrades() const {
    std::cout << "Grades: ";
    for (double g : grades) {
        std::cout << g << ' ';
    }
    std::cout << '\n';
}