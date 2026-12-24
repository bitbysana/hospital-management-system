#include "Service.hpp"
#include "Console.hpp"
#include "Directory.hpp"

#include <vector>
#include <iostream>

namespace {

const std::string FEE = "1000 Rs";

void printVisit(const Visit& visit) {
    console::row("Doctor", visit.doctor + " (" + visit.specialty + ")");

    if (!visit.time.empty()) {
        console::row("Time", visit.time);
        console::row("Day", visit.day);
    }

    console::row("Date", visit.date);
}

}

std::string Appointment::name() const {
    return "Appointment";
}

void Appointment::run() {
    Patient patient;
    patient.read();

    const std::string city = Directory::cities()[console::choose("Cities", Directory::cities())];
    const std::string specialty =
        Directory::specialties()[console::choose("Specialists", Directory::specialties())];

    std::vector<std::string> names;
    const std::vector<Doctor> doctors = Directory::doctors(city, specialty);

    for (const Doctor& doctor : doctors) {
        names.push_back(doctor.name);
    }

    const Doctor& doctor = doctors[console::choose("Doctors Available in " + city, names)];
    std::vector<std::string> times;

    for (const Slot& slot : doctor.slots) {
        times.push_back(slot.time + " on " + slot.day + ", " + slot.date);
    }

    const Slot& slot = doctor.slots[console::choose(doctor.name + " Is Available At", times)];
    const Visit visit = {doctor.name, specialty, slot.time, slot.day, slot.date};

    console::heading("Your Appointment Has Been Booked");
    patient.print();
    printVisit(visit);
    console::row("Room", std::to_string(slot.room));

    Laboratory::printReport(patient, visit);
    Pharmacy::printBill(patient, visit);
}

std::string Emergency::name() const {
    return "Emergency";
}

void Emergency::run() {
    console::heading("Emergency Details");

    const std::string city = console::ask("City");
    Visit visit;

    visit.time = console::ask("Time");
    visit.day = console::ask("Day");
    visit.date = console::ask("Date (dd/mm/yyyy)");
    visit.doctor = console::ask("Doctor");
    visit.specialty = console::ask("Specialization");
    const std::string room = console::ask("Room number");

    console::heading("Emergency Recorded");
    console::row("City", city);
    printVisit(visit);
    console::row("Room", room);
}

std::string Pharmacy::name() const {
    return "Pharmacy";
}

void Pharmacy::run() {
    Visit visit;
    Patient patient;

    patient.read();
    visit.specialty = console::ask("Specialist");
    visit.doctor = console::ask("Doctor who recommended the medicines");
    visit.date = console::ask("Date (dd/mm/yyyy)");

    printBill(patient, visit);
}

void Pharmacy::printBill(const Patient& patient, const Visit& visit) {
    console::heading("Pharmacy Bill");
    patient.print();
    printVisit(visit);
    console::row("Balance", FEE);

    std::cout << "The medicines will be delivered to your home.\n";
}

std::string Laboratory::name() const {
    return "Laboratory / Test Reports";
}

void Laboratory::run() {
    Visit visit;
    Patient patient;

    patient.read();
    visit.specialty = console::ask("Specialist");
    visit.doctor = console::ask("Doctor who requested the test");
    visit.day = console::ask("Day");
    visit.time = console::ask("Time");
    visit.date = console::ask("Date (dd/mm/yyyy)");

    printReport(patient, visit);
}

void Laboratory::printReport(const Patient& patient, const Visit& visit) {
    console::heading("Laboratory Report");
    patient.print();
    printVisit(visit);
    console::row("Result", "Pending");
    console::row("Balance", FEE);
}
