#include "models/Order.h"

Order::Order()
    : id(""),
      customerId(""),
      productId(""),
      productName(""),
      quantity(0),
      returnedQuantity(0),
      unitPrice(0.0),
      discountRate(0.0),
      discountAmount(0.0),
      totalPrice(0.0) {
}

Order::Order(const std::string& id,
             const std::string& customerId,
             const std::string& productId,
             const std::string& productName,
             int quantity,
             int returnedQuantity,
             double unitPrice,
             double discountRate,
             double discountAmount,
             double totalPrice)
    : id(id),
      customerId(customerId),
      productId(productId),
      productName(productName),
      quantity(quantity),
      returnedQuantity(returnedQuantity),
      unitPrice(unitPrice),
      discountRate(discountRate),
      discountAmount(discountAmount),
      totalPrice(totalPrice) {
}

const std::string& Order::getId() const {
    return id;
}

const std::string& Order::getCustomerId() const {
    return customerId;
}

const std::string& Order::getProductId() const {
    return productId;
}

const std::string& Order::getProductName() const {
    return productName;
}

int Order::getQuantity() const {
    return quantity;
}

int Order::getReturnedQuantity() const {
    return returnedQuantity;
}

int Order::getRemainingQuantity() const {
    int remaining = quantity - returnedQuantity;
    return remaining > 0 ? remaining : 0;
}

double Order::getUnitPrice() const {
    return unitPrice;
}

double Order::getDiscountRate() const {
    return discountRate;
}

double Order::getDiscountAmount() const {
    return discountAmount;
}

double Order::getTotalPrice() const {
    return totalPrice;
}

bool Order::addReturnedQuantity(int qty) {
    if (qty <= 0 || qty > getRemainingQuantity()) {
        return false;
    }
    returnedQuantity += qty;
    return true;
}
