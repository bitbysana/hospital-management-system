#pragma once

#include "Person.hpp"

class Patient : public Person {
public:
    void read() override;
    void print() const override;

private:
    int age = 0;
    std::string city;
    std::string phone;
    std::string email;
    std::string postOffice;
};
