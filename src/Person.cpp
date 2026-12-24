#include "Person.hpp"
#include "Console.hpp"

std::string Person::fullName() const {
    return firstName + " " + lastName;
}

void Person::readName() {
    firstName = console::ask("First name");
    lastName = console::ask("Last name");
}
