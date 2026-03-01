#include "Group.hpp"

#include <algorithm>
#include <iostream>

Group::Group(const std::string& name)
    : name(name) {}

const std::string& Group::getName() const {
    return name;
}

void Group::setName(const std::string& newName) {
    name = newName;
}

const std::vector<Student*>& Group::getStudents() const {
    return students;
}

void Group::addStudent(Student* student) {
    if (student) {
        students.push_back(student);
    }
}

void Group::removeStudentByName(const std::string& studentName) {
    students.erase(
        std::remove_if(students.begin(), students.end(),
            [&studentName](Student* s) {
                return s && s->getName() == studentName;
            }),
        students.end());
}

void Group::printStudents() const {
    std::cout << "Group \"" << name << "\" students:\n";
    for (const auto* s : students) {
        if (s) {
            s->print();
        }
    }
}

double Group::calculateAverage() const {
    if (students.empty()) {
        return 0.0;
    }

    double sum = 0.0;
    int count = 0;
    for (const auto* s : students) {
        if (s) {
            sum += s->getAverage();
            ++count;
        }
    }

    if (count == 0) {
        return 0.0;
    }
    return sum / static_cast<double>(count);
}

void Group::sortByAverage() {
    std::sort(
        students.begin(),
        students.end(),
        [](Student* a, Student* b) {
            if (!a || !b) {
                return a != nullptr;
            }
            const double avgA = a->getAverage();
            const double avgB = b->getAverage();
            if (avgA == avgB) {
                return a->getName() < b->getName();
            }
            return avgA > avgB;
        });
}

void Group::filterByAverage(double threshold) {
    students.erase(
        std::remove_if(students.begin(), students.end(),
            [threshold](Student* s) {
                return s && s->getAverage() < threshold;
            }),
        students.end());
}