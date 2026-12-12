#pragma once

#include <string>

class Product {
private:
    std::string id;
    std::string name;
    double price;
    int stock;
    int minBulkQty;
    int discountThreshold;
    double discountRate;

public:
    Product();
    Product(const std::string& id,
            const std::string& name,
            double price,
            int stock,
            int minBulkQty,
            int discountThreshold,
            double discountRate);

    const std::string& getId() const;
    const std::string& getName() const;
    double getPrice() const;
    int getStock() const;
    int getMinBulkQty() const;
    int getDiscountThreshold() const;
    double getDiscountRate() const;

    void setName(const std::string& name);
    void setPrice(double price);
    void setStock(int stock);
    void setMinBulkQty(int minBulkQty);
    void setDiscountThreshold(int discountThreshold);
    void setDiscountRate(double discountRate);

    bool meetsMinBulk(int quantity) const;
    bool qualifiesForDiscount(int quantity) const;
    bool hasStock(int quantity) const;
    bool decreaseStock(int quantity);
    void increaseStock(int quantity);
};
