#include "managers/CustomerManager.h"

#include "utils/Validation.h"

CustomerManager::CustomerManager(IdGenerator& idGen) : idGen(idGen) {
}

Customer* CustomerManager::signIn(const std::string& username, const std::string& password) {
    Customer* customer = findByUsername(username);
    if (customer != nullptr && customer->checkPassword(password)) {
        return customer;
    }
    return nullptr;
}

Customer* CustomerManager::registerCustomer(const std::string& name,
                                            const std::string& username,
                                            const std::string& password) {
    if (!Validation::isNonEmpty(name) || !Validation::hasNoDelimiter(name) ||
        !Validation::isNonEmpty(username) || !Validation::hasNoDelimiter(username) ||
        !Validation::isNonEmpty(password) || !Validation::hasNoDelimiter(password)) {
        return nullptr;
    }

    if (findByUsername(username) != nullptr) {
        return nullptr;
    }

    std::string newId = idGen.nextCustomerId();
    customers.pushBack(Customer(newId, name, username, password));
    return findById(newId);
}

Customer* CustomerManager::findById(const std::string& id) {
    return customers.find([&id](const Customer& c) { return c.getId() == id; });
}

Customer* CustomerManager::findByUsername(const std::string& username) {
    return customers.find([&username](const Customer& c) { return c.getUsername() == username; });
}

LinkedList<Customer>& CustomerManager::getCustomers() {
    return customers;
}

const LinkedList<Customer>& CustomerManager::getCustomers() const {
    return customers;
}
