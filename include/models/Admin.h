#pragma once

#include <string>

class Admin {
private:
    std::string id;
    std::string username;
    std::string password;
    std::string name;

public:
    Admin();
    Admin(const std::string& id, const std::string& username, const std::string& password, const std::string& name);

    const std::string& getId() const;
    const std::string& getUsername() const;
    const std::string& getPassword() const;
    const std::string& getName() const;

    void setUsername(const std::string& username);
    void setPassword(const std::string& password);
    void setName(const std::string& name);

    bool checkPassword(const std::string& input) const;
};
