#pragma once

#include <string>

#include "core/LinkedList.h"
#include "models/Product.h"
#include "utils/IdGenerator.h"

class ProductManager {
private:
    LinkedList<Product> products;
    IdGenerator& idGen;

public:
    explicit ProductManager(IdGenerator& idGen);

    Product* addProduct(const std::string& name,
                        double price,
                        int stock,
                        int minBulkQty,
                        int discountThreshold,
                        double discountRate);
    bool adjustProduct(const std::string& id,
                       const std::string& name,
                       double price,
                       int stock,
                       int minBulkQty,
                       int discountThreshold,
                       double discountRate);
    bool deleteProduct(const std::string& id);

    Product* findById(const std::string& id);
    const Product* findById(const std::string& id) const;

    void displayAvailableProducts() const;
    void displayAllProducts() const;
    void displayLowStockReport(int threshold) const;

    LinkedList<Product>& getProducts();
    const LinkedList<Product>& getProducts() const;
};
