#include "managers/CustomerManager.h"

CustomerManager::CustomerManager(IdGenerator& idGen) : idGen(idGen) {
    // Initializes the customer manager with an ID generator reference.
}

Customer* CustomerManager::signIn(const std::string& username, const std::string& password) {
    // Authenticates a customer by username and password.
    (void)username;
    (void)password;
    return nullptr;
}

Customer* CustomerManager::registerCustomer(const std::string& name,
                                            const std::string& username,
                                            const std::string& password) {
    // Registers a new customer with a unique username and auto-generated ID.
    (void)name;
    (void)username;
    (void)password;
    return nullptr;
}

Customer* CustomerManager::findById(const std::string& id) {
    // Searches for a customer by ID.
    (void)id;
    return nullptr;
}

Customer* CustomerManager::findByUsername(const std::string& username) {
    // Searches for a customer by username.
    (void)username;
    return nullptr;
}

LinkedList<Customer>& CustomerManager::getCustomers() {
    // Returns a mutable reference to the customer linked list.
    return customers;
}

const LinkedList<Customer>& CustomerManager::getCustomers() const {
    // Returns a read-only reference to the customer linked list.
    return customers;
}
