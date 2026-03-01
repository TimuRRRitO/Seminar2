#pragma once

#include "Person.hpp"

class Teacher : public Person {
private:
    std::string discipline;

public:
    Teacher() = delete;
    Teacher(const std::string& name, const std::string& discipline);

    const std::string& getDiscipline() const;
    void setDiscipline(const std::string& newDiscipline);

    void print() const override;
};