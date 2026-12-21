#include "models/Customer.h"

Customer::Customer() : id(""), name(""), username(""), password("") {
}

Customer::Customer(const std::string& id,
                   const std::string& name,
                   const std::string& username,
                   const std::string& password)
    : id(id), name(name), username(username), password(password) {
}

const std::string& Customer::getId() const {
    return id;
}

const std::string& Customer::getName() const {
    return name;
}

const std::string& Customer::getUsername() const {
    return username;
}

const std::string& Customer::getPassword() const {
    return password;
}

void Customer::setName(const std::string& name) {
    this->name = name;
}

void Customer::setUsername(const std::string& username) {
    this->username = username;
}

void Customer::setPassword(const std::string& password) {
    this->password = password;
}

bool Customer::checkPassword(const std::string& input) const {
    return password == input;
}
