#pragma once

#include <string>

class Customer {
private:
    std::string id;
    std::string name;
    std::string username;
    std::string password;

public:
    Customer();
    Customer(const std::string& id, const std::string& name, const std::string& username, const std::string& password);

    const std::string& getId() const;
    const std::string& getName() const;
    const std::string& getUsername() const;
    const std::string& getPassword() const;

    void setName(const std::string& name);
    void setUsername(const std::string& username);
    void setPassword(const std::string& password);

    bool checkPassword(const std::string& input) const;
};
