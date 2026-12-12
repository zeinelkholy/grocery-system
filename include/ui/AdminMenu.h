#pragma once

#include "managers/CustomerManager.h"
#include "managers/OrderManager.h"
#include "managers/ProductManager.h"
#include "models/Admin.h"
#include "storage/FileStorage.h"

class AdminMenu {
private:
    ProductManager& productManager;
    OrderManager& orderManager;
    CustomerManager& customerManager;
    FileStorage& storage;

    void handleDisplayProducts();
    void handleAdjustProduct();
    void handleDeleteProduct();
    void handleAddProduct();
    void handleLowStockReport();
    void handleCustomerOrderReport();

public:
    AdminMenu(ProductManager& productManager,
              OrderManager& orderManager,
              CustomerManager& customerManager,
              FileStorage& storage);

    void run(const Admin& currentAdmin);
};
