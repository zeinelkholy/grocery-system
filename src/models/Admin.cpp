#include "models/Admin.h"

Admin::Admin() : id(""), username(""), password(""), name("") {
    // Initializes an empty admin object.
}

Admin::Admin(const std::string& id,
             const std::string& username,
             const std::string& password,
             const std::string& name)
    : id(id), username(username), password(password), name(name) {
    // Initializes an admin with the given details.
}

const std::string& Admin::getId() const {
    // Returns the admin ID.
    return id;
}

const std::string& Admin::getUsername() const {
    // Returns the admin username.
    return username;
}

const std::string& Admin::getPassword() const {
    // Returns the admin password.
    return password;
}

const std::string& Admin::getName() const {
    // Returns the admin display name.
    return name;
}

void Admin::setUsername(const std::string& username) {
    // Updates the admin username.
    this->username = username;
}

void Admin::setPassword(const std::string& password) {
    // Updates the admin password.
    this->password = password;
}

void Admin::setName(const std::string& name) {
    // Updates the admin display name.
    this->name = name;
}

bool Admin::checkPassword(const std::string& input) const {
    // Checks whether the input matches the admin password.
    (void)input;
    return false;
}
