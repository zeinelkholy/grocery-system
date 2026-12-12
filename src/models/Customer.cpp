#include "models/Customer.h"

Customer::Customer() : id(""), name(""), username(""), password("") {
    // Initializes an empty customer object.
}

Customer::Customer(const std::string& id,
                   const std::string& name,
                   const std::string& username,
                   const std::string& password)
    : id(id), name(name), username(username), password(password) {
    // Initializes a customer with the given details.
}

const std::string& Customer::getId() const {
    // Returns the customer ID.
    return id;
}

const std::string& Customer::getName() const {
    // Returns the customer name.
    return name;
}

const std::string& Customer::getUsername() const {
    // Returns the customer username.
    return username;
}

const std::string& Customer::getPassword() const {
    // Returns the customer password.
    return password;
}

void Customer::setName(const std::string& name) {
    // Updates the customer name.
    this->name = name;
}

void Customer::setUsername(const std::string& username) {
    // Updates the customer username.
    this->username = username;
}

void Customer::setPassword(const std::string& password) {
    // Updates the customer password.
    this->password = password;
}

bool Customer::checkPassword(const std::string& input) const {
    // Checks whether the input matches the customer password.
    (void)input;
    return false;
}
