#pragma once

#include <string>

class Auth {
public:
    explicit Auth(std::string path);

    bool start() const;

private:
    std::string path;

    bool login() const;
    bool registerUser() const;
    bool exists(const std::string& user) const;
    bool matches(const std::string& user, const std::string& password) const;
};
