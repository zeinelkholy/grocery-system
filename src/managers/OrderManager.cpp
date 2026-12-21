#include "managers/OrderManager.h"

OrderManager::OrderManager(IdGenerator& idGen) : idGen(idGen) {
}

Order* OrderManager::buyProduct(const std::string& customerId,
                                const std::string& productId,
                                int quantity,
                                ProductManager& productManager,
                                std::string& errorMessage) {
    (void)customerId;
    (void)productId;
    (void)quantity;
    (void)productManager;
    (void)errorMessage;
    return nullptr;
}

bool OrderManager::returnProduct(const std::string& customerId,
                                 const std::string& productId,
                                 int quantity,
                                 ProductManager& productManager,
                                 std::string& errorMessage) {
    (void)customerId;
    (void)productId;
    (void)quantity;
    (void)productManager;
    (void)errorMessage;
    return false;
}

std::size_t OrderManager::countOrdersByCustomer(const std::string& customerId) const {
    (void)customerId;
    return 0;
}

void OrderManager::displayCustomerReceipt(const std::string& customerId) const {
    (void)customerId;
}

Order* OrderManager::findById(const std::string& orderId) {
    (void)orderId;
    return nullptr;
}

LinkedList<Order>& OrderManager::getOrders() {
    return orders;
}

const LinkedList<Order>& OrderManager::getOrders() const {
    return orders;
}
