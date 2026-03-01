#include "Teacher.hpp"

#include <iostream>

Teacher::Teacher(const std::string& name, const std::string& discipline)
    : Person(name), discipline(discipline) {}

const std::string& Teacher::getDiscipline() const {
    return discipline;
}

void Teacher::setDiscipline(const std::string& newDiscipline) {
    discipline = newDiscipline;
}

void Teacher::print() const {
    std::cout << "Teacher: " << name
        << ", discipline: " << discipline << '\n';
}