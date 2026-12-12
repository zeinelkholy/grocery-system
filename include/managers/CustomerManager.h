#pragma once

#include <string>

#include "core/LinkedList.h"
#include "models/Customer.h"
#include "utils/IdGenerator.h"

class CustomerManager {
private:
    LinkedList<Customer> customers;
    IdGenerator& idGen;

public:
    explicit CustomerManager(IdGenerator& idGen);

    Customer* signIn(const std::string& username, const std::string& password);
    Customer* registerCustomer(const std::string& name, const std::string& username, const std::string& password);
    Customer* findById(const std::string& id);
    Customer* findByUsername(const std::string& username);

    LinkedList<Customer>& getCustomers();
    const LinkedList<Customer>& getCustomers() const;
};
