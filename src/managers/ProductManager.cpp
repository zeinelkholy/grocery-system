#include "managers/ProductManager.h"

#include <iomanip>
#include <iostream>

static bool isValidProductData(const std::string& name,
                               double price,
                               int stock,
                               int minBulkQty,
                               int discountThreshold,
                               double discountRate) {
    return !name.empty() &&
           name.find('|') == std::string::npos &&
           price > 0.0 &&
           stock >= 0 &&
           minBulkQty >= 1 &&
           discountThreshold >= 0 &&
           discountRate >= 0.0 &&
           discountRate <= 100.0;
}

static void printProductHeader() {
    std::cout << std::left
              << std::setw(8) << "ID"
              << std::setw(22) << "Name"
              << std::setw(12) << "Price(EGP)"
              << std::setw(8) << "Stock"
              << std::setw(10) << "MinBulk"
              << std::setw(12) << "DiscQty"
              << "Disc(%)\n";
    std::cout << std::string(78, '-') << "\n";
}

static void printProductRow(const Product& p) {
    std::cout << std::left
              << std::setw(8) << p.getId()
              << std::setw(22) << p.getName()
              << std::setw(12) << std::fixed << std::setprecision(2) << p.getPrice()
              << std::setw(8) << p.getStock()
              << std::setw(10) << p.getMinBulkQty()
              << std::setw(12) << p.getDiscountThreshold()
              << std::fixed << std::setprecision(1) << p.getDiscountRate() << "%\n";
}

ProductManager::ProductManager(IdGenerator& idGen) : idGen(idGen) {
}

Product* ProductManager::addProduct(const std::string& name,
                                    double price,
                                    int stock,
                                    int minBulkQty,
                                    int discountThreshold,
                                    double discountRate) {
    if (!isValidProductData(name, price, stock, minBulkQty, discountThreshold, discountRate)) {
        return nullptr;
    }

    std::string newId = idGen.nextProductId();
    products.pushBack(Product(newId, name, price, stock, minBulkQty, discountThreshold, discountRate));
    return findById(newId);
}

bool ProductManager::adjustProduct(const std::string& id,
                                   const std::string& name,
                                   double price,
                                   int stock,
                                   int minBulkQty,
                                   int discountThreshold,
                                   double discountRate) {
    if (!isValidProductData(name, price, stock, minBulkQty, discountThreshold, discountRate)) {
        return false;
    }

    Product* product = findById(id);
    if (product == nullptr) {
        return false;
    }

    product->setName(name);
    product->setPrice(price);
    product->setStock(stock);
    product->setMinBulkQty(minBulkQty);
    product->setDiscountThreshold(discountThreshold);
    product->setDiscountRate(discountRate);
    return true;
}

bool ProductManager::deleteProduct(const std::string& id) {
    return products.remove([&id](const Product& p) { return p.getId() == id; });
}

Product* ProductManager::findById(const std::string& id) {
    return products.find([&id](const Product& p) { return p.getId() == id; });
}

const Product* ProductManager::findById(const std::string& id) const {
    return products.find([&id](const Product& p) { return p.getId() == id; });
}

void ProductManager::displayAvailableProducts() const {
    bool found = false;
    products.forEach([&found](const Product& p) {
        if (p.getStock() > 0) {
            if (!found) {
                printProductHeader();
                found = true;
            }
            printProductRow(p);
        }
    });

    if (!found) {
        std::cout << "No available products in stock.\n";
    }
}

void ProductManager::displayAllProducts() const {
    if (products.empty()) {
        std::cout << "No products found.\n";
        return;
    }

    printProductHeader();
    products.forEach([](const Product& p) {
        printProductRow(p);
    });
}

void ProductManager::displayLowStockReport(int threshold) const {
    bool found = false;
    products.forEach([threshold, &found](const Product& p) {
        if (p.getStock() < threshold) {
            if (!found) {
                printProductHeader();
                found = true;
            }
            printProductRow(p);
        }
    });

    if (!found) {
        std::cout << "No products below stock threshold " << threshold << ".\n";
    }
}

LinkedList<Product>& ProductManager::getProducts() {
    return products;
}

const LinkedList<Product>& ProductManager::getProducts() const {
    return products;
}
