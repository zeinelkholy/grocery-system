#pragma once

#include "managers/OrderManager.h"
#include "managers/ProductManager.h"
#include "models/Customer.h"
#include "storage/FileStorage.h"

class CustomerMenu {
private:
    ProductManager& productManager;
    OrderManager& orderManager;
    FileStorage& storage;

    void handleDisplayProducts();
    void handleBuyProduct(const Customer& currentCustomer);
    void handleReturnProduct(const Customer& currentCustomer);
    void handleDisplayReceipt(const Customer& currentCustomer);

public:
    CustomerMenu(ProductManager& productManager,
                 OrderManager& orderManager,
                 FileStorage& storage);

    void run(const Customer& currentCustomer);
};
