# Hospital Management System

A console-based hospital management system in C++ that uses the core OOP principles.

## Features

- Register and log in
- Book an appointment by city, specialist, doctor and time slot
- Record an emergency
- Print a pharmacy bill and a laboratory report

## OOP in this project

| Principle     | Where                                                                   |
| ------------- | ----------------------------------------------------------------------- |
| Abstraction   | `Service` and `Person` are abstract classes                             |
| Inheritance   | `Patient` extends `Person`; each hospital service extends `Service`     |
| Polymorphism  | The main menu runs every service through a `Service` pointer            |
| Encapsulation | Patient and account data are private and only reachable through methods |

## Requirements

- A C++17 compiler, such as GCC 8 or newer
- CMake 3.10 or newer, only for the second way to build

No other packages, environment variables or API keys are needed.

## Run

```bash
g++ -std=c++17 -Iinclude src/*.cpp -o hospital
./hospital
```

Or with CMake:

```bash
cmake -B build && cmake --build build
./build/hospital
```

Accounts are saved as plain text in `database.txt`. This is a learning project, so do not use a real password.

## Structure

```text
include/   class declarations
src/       class definitions and main
```
