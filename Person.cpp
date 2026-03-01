#include "Person.hpp"

Person::Person(const std::string& name)
    : name(name) {}

Person::~Person() = default;

void Person::setName(const std::string& newName) {
    name = newName;
}

void Person::print() const {
    std::cout << "Person: " << name << '\n';
}