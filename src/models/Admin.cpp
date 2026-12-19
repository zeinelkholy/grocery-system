#include "models/Admin.h"

Admin::Admin() : id(""), username(""), password(""), name("") {
}

Admin::Admin(const std::string& id,
             const std::string& username,
             const std::string& password,
             const std::string& name)
    : id(id), username(username), password(password), name(name) {
}

const std::string& Admin::getId() const {
    return id;
}

const std::string& Admin::getUsername() const {
    return username;
}

const std::string& Admin::getPassword() const {
    return password;
}

const std::string& Admin::getName() const {
    return name;
}

void Admin::setUsername(const std::string& username) {
    this->username = username;
}

void Admin::setPassword(const std::string& password) {
    this->password = password;
}

void Admin::setName(const std::string& name) {
    this->name = name;
}

bool Admin::checkPassword(const std::string& input) const {
    return password == input;
}
