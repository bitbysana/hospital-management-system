#pragma once

#include <string>

class Person {
public:
    virtual ~Person() = default;

    virtual void read() = 0;
    virtual void print() const = 0;

    std::string fullName() const;

protected:
    void readName();

private:
    std::string firstName;
    std::string lastName;
};
