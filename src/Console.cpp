#include "Console.hpp"

#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace console {

void heading(const std::string& title) {
    const std::string line(60, '-');

    std::cout << '\n' << line << '\n' << title << '\n' << line << '\n';
}

void row(const std::string& label, const std::string& value) {
    std::cout << std::left << std::setw(16) << label + ":" << value << '\n';
}

std::string ask(const std::string& prompt) {
    std::string value;

    while (true) {
        std::cout << prompt << ": ";

        if (!std::getline(std::cin, value)) {
            throw std::runtime_error("Input closed.");
        }

        const auto start = value.find_first_not_of(" \t\r");
        const auto end = value.find_last_not_of(" \t\r");

        if (start != std::string::npos) {
            return value.substr(start, end - start + 1);
        }

        std::cout << "This field is required.\n";
    }
}

int askNumber(const std::string& prompt, int min, int max) {
    while (true) {
        const std::string value = ask(prompt);

        try {
            std::size_t used = 0;
            const int number = std::stoi(value, &used);

            if (used == value.size() && number >= min && number <= max) {
                return number;
            }
        } catch (const std::logic_error&) {
        }

        std::cout << "Enter a number from " << min << " to " << max << ".\n";
    }
}

int choose(const std::string& title, const std::vector<std::string>& options) {
    heading(title);

    for (std::size_t i = 0; i < options.size(); ++i) {
        std::cout << i + 1 << ". " << options[i] << '\n';
    }

    return askNumber("Enter your choice", 1, static_cast<int>(options.size())) - 1;
}

}
