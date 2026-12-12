#include "storage/FileStorage.h"

FileStorage::FileStorage(const std::string& dataDir) : dataDir(dataDir) {
    // Initializes file storage with the target data directory path.
}

bool FileStorage::loadAdmins(LinkedList<Admin>& admins, IdGenerator& idGen) {
    // Loads admins from disk into the linked list and syncs admin IDs.
    (void)admins;
    (void)idGen;
    return false;
}

bool FileStorage::saveAdmins(const LinkedList<Admin>& admins) {
    // Writes all admins from the linked list to the admins data file.
    (void)admins;
    return false;
}

bool FileStorage::loadCustomers(LinkedList<Customer>& customers, IdGenerator& idGen) {
    // Loads customers from disk into the linked list and syncs customer IDs.
    (void)customers;
    (void)idGen;
    return false;
}

bool FileStorage::saveCustomers(const LinkedList<Customer>& customers) {
    // Writes all customers from the linked list to the customers data file.
    (void)customers;
    return false;
}

bool FileStorage::loadProducts(LinkedList<Product>& products, IdGenerator& idGen) {
    // Loads products from disk into the linked list and syncs product IDs.
    (void)products;
    (void)idGen;
    return false;
}

bool FileStorage::saveProducts(const LinkedList<Product>& products) {
    // Writes all products from the linked list to the products data file.
    (void)products;
    return false;
}

bool FileStorage::loadOrders(LinkedList<Order>& orders, IdGenerator& idGen) {
    // Loads orders from disk into the linked list and syncs order IDs.
    (void)orders;
    (void)idGen;
    return false;
}

bool FileStorage::saveOrders(const LinkedList<Order>& orders) {
    // Writes all orders from the linked list to the orders data file.
    (void)orders;
    return false;
}

bool FileStorage::loadAll(LinkedList<Admin>& admins,
                          LinkedList<Customer>& customers,
                          LinkedList<Product>& products,
                          LinkedList<Order>& orders,
                          IdGenerator& idGen) {
    // Loads all four entity files into memory at startup.
    (void)admins;
    (void)customers;
    (void)products;
    (void)orders;
    (void)idGen;
    return false;
}

bool FileStorage::saveAll(const LinkedList<Admin>& admins,
                          const LinkedList<Customer>& customers,
                          const LinkedList<Product>& products,
                          const LinkedList<Order>& orders) {
    // Saves all four entity lists back to their data files.
    (void)admins;
    (void)customers;
    (void)products;
    (void)orders;
    return false;
}
