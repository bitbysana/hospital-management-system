#pragma once

#include "Patient.hpp"

#include <string>

struct Visit {
    std::string doctor;
    std::string specialty;
    std::string time;
    std::string day;
    std::string date;
};

class Service {
public:
    virtual ~Service() = default;

    virtual void run() = 0;
    virtual std::string name() const = 0;
};

class Emergency : public Service {
public:
    void run() override;
    std::string name() const override;
};

class Pharmacy : public Service {
public:
    void run() override;
    std::string name() const override;

    static void printBill(const Patient& patient, const Visit& visit);
};

class Laboratory : public Service {
public:
    void run() override;
    std::string name() const override;

    static void printReport(const Patient& patient, const Visit& visit);
};

class Appointment : public Service {
public:
    void run() override;
    std::string name() const override;
};
