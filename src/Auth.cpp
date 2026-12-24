#include "Auth.hpp"
#include "Console.hpp"

#include <fstream>
#include <utility>
#include <iostream>

namespace {

std::string askWord(const std::string& prompt) {
    while (true) {
        const std::string value = console::ask(prompt);

        if (value.find_first_of(" \t") == std::string::npos) {
            return value;
        }

        std::cout << "Spaces are not allowed.\n";
    }
}

}

Auth::Auth(std::string path) : path(std::move(path)) {}

bool Auth::start() const {
    switch (console::choose("Welcome to the Login Page", {"Register", "Log in", "Exit"})) {
        case 0:
            return registerUser() && login();
        case 1:
            return login();
        default:
            std::cout << "Thanks!\n";
            return false;
    }
}

bool Auth::login() const {
    console::heading("Log In");

    const std::string user = askWord("Username");
    const std::string password = askWord("Password");

    if (!matches(user, password)) {
        std::cout << "Login failed. Check your username and password.\n";
        return false;
    }

    std::cout << "Welcome, " << user << "!\n";
    return true;
}

bool Auth::registerUser() const {
    console::heading("Register");

    const std::string user = askWord("Username");

    if (exists(user)) {
        std::cout << "This username is already taken.\n";
        return false;
    }

    const std::string password = askWord("Password");
    std::ofstream file(path, std::ios::app);

    if (!(file << user << ' ' << password << '\n')) {
        std::cout << "The account could not be saved.\n";
        return false;
    }

    std::cout << "Registration successful.\n";
    return true;
}

bool Auth::exists(const std::string& user) const {
    std::string name, password;
    std::ifstream file(path);

    while (file >> name >> password) {
        if (name == user) {
            return true;
        }
    }

    return false;
}

bool Auth::matches(const std::string& user, const std::string& password) const {
    std::string name, secret;
    std::ifstream file(path);

    while (file >> name >> secret) {
        if (name == user && secret == password) {
            return true;
        }
    }

    return false;
}
