#pragma once

#include <string>
#include <vector>

#include "Student.hpp"

class Group {
private:
    std::string name;
    std::vector<Student*> students;

public:
    explicit Group(const std::string& name);

    const std::string& getName() const;
    void setName(const std::string& newName);

    const std::vector<Student*>& getStudents() const;

    void addStudent(Student* student);
    void removeStudentByName(const std::string& studentName);

    void printStudents() const;
    double calculateAverage() const;

    void sortByAverage();
    void filterByAverage(double threshold);
};