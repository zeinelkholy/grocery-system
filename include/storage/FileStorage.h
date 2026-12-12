#pragma once

#include <string>

#include "core/LinkedList.h"
#include "models/Admin.h"
#include "models/Customer.h"
#include "models/Order.h"
#include "models/Product.h"
#include "utils/IdGenerator.h"

class FileStorage {
private:
    std::string dataDir;

public:
    explicit FileStorage(const std::string& dataDir = DATA_DIR);

    bool loadAdmins(LinkedList<Admin>& admins, IdGenerator& idGen);
    bool saveAdmins(const LinkedList<Admin>& admins);

    bool loadCustomers(LinkedList<Customer>& customers, IdGenerator& idGen);
    bool saveCustomers(const LinkedList<Customer>& customers);

    bool loadProducts(LinkedList<Product>& products, IdGenerator& idGen);
    bool saveProducts(const LinkedList<Product>& products);

    bool loadOrders(LinkedList<Order>& orders, IdGenerator& idGen);
    bool saveOrders(const LinkedList<Order>& orders);

    bool loadAll(LinkedList<Admin>& admins,
                 LinkedList<Customer>& customers,
                 LinkedList<Product>& products,
                 LinkedList<Order>& orders,
                 IdGenerator& idGen);
    bool saveAll(const LinkedList<Admin>& admins,
                 const LinkedList<Customer>& customers,
                 const LinkedList<Product>& products,
                 const LinkedList<Order>& orders);
};
