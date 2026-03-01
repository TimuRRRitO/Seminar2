#pragma once

#include <string>
#include <vector>

class RecordBook {
private:
    std::string number;
    std::vector<double> grades;

public:
    explicit RecordBook(const std::string& number = "");

    const std::string& getNumber() const;
    void setNumber(const std::string& newNumber);

    void addGrade(double grade);
    const std::vector<double>& getGrades() const;

    double calculateAverage() const;
    void printGrades() const;
};