#pragma once

#include <cstddef>
#include <string>

#include "core/LinkedList.h"
#include "managers/ProductManager.h"
#include "models/Order.h"
#include "utils/IdGenerator.h"

class OrderManager {
private:
    LinkedList<Order> orders;
    IdGenerator& idGen;

public:
    explicit OrderManager(IdGenerator& idGen);

    Order* buyProduct(const std::string& customerId,
                      const std::string& productId,
                      int quantity,
                      ProductManager& productManager,
                      std::string& errorMessage);
    bool returnProduct(const std::string& customerId,
                       const std::string& productId,
                       int quantity,
                       ProductManager& productManager,
                       std::string& errorMessage);

    std::size_t countOrdersByCustomer(const std::string& customerId) const;
    void displayCustomerReceipt(const std::string& customerId) const;
    Order* findById(const std::string& orderId);

    LinkedList<Order>& getOrders();
    const LinkedList<Order>& getOrders() const;
};
