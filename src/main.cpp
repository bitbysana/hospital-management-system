#include "Auth.hpp"
#include "Console.hpp"
#include "Service.hpp"

#include <memory>
#include <vector>
#include <iostream>
#include <exception>

int main() {
    try {
        const Auth auth("database.txt");

        if (!auth.start()) {
            return 0;
        }

        std::vector<std::unique_ptr<Service>> services;

        services.push_back(std::make_unique<Appointment>());
        services.push_back(std::make_unique<Emergency>());
        services.push_back(std::make_unique<Pharmacy>());
        services.push_back(std::make_unique<Laboratory>());

        std::vector<std::string> options;

        for (const auto& service : services) {
            options.push_back(service->name());
        }

        options.push_back("Exit");

        while (true) {
            const std::size_t choice = console::choose("Hospital Main Menu", options);

            if (choice == services.size()) {
                std::cout << "Thanks!\n";
                return 0;
            }

            services[choice]->run();
        }
    } catch (const std::exception& error) {
        std::cout << '\n' << error.what() << '\n';
        return 1;
    }
}
