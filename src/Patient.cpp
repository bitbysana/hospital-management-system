#include "Patient.hpp"
#include "Console.hpp"

void Patient::read() {
    console::heading("Patient Details");

    readName();
    age = console::askNumber("Age", 0, 130);
    city = console::ask("City");
    postOffice = console::ask("Post office");
    phone = console::ask("Phone number");
    email = console::ask("Email");
}

void Patient::print() const {
    console::row("Patient", fullName());
    console::row("Age", std::to_string(age));
    console::row("City", city);
    console::row("Post office", postOffice);
    console::row("Phone", phone);
    console::row("Email", email);
}
