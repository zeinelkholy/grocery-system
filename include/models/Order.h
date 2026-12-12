#pragma once

#include <string>

class Order {
private:
    std::string id;
    std::string customerId;
    std::string productId;
    std::string productName;
    int quantity;
    int returnedQuantity;
    double unitPrice;
    double discountRate;
    double discountAmount;
    double totalPrice;

public:
    Order();
    Order(const std::string& id,
          const std::string& customerId,
          const std::string& productId,
          const std::string& productName,
          int quantity,
          int returnedQuantity,
          double unitPrice,
          double discountRate,
          double discountAmount,
          double totalPrice);

    const std::string& getId() const;
    const std::string& getCustomerId() const;
    const std::string& getProductId() const;
    const std::string& getProductName() const;
    int getQuantity() const;
    int getReturnedQuantity() const;
    int getRemainingQuantity() const;
    double getUnitPrice() const;
    double getDiscountRate() const;
    double getDiscountAmount() const;
    double getTotalPrice() const;

    bool addReturnedQuantity(int qty);
};
