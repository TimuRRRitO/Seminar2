#pragma once

#include <string>
#include <iostream>

class Person {
protected:
    std::string name;

public:
    explicit Person(const std::string& name);
    virtual ~Person();

    const std::string& getName() const { return name; }

    void setName(const std::string& newName);

    virtual void print() const;
};