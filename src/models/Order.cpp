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
    // Initializes an empty order object.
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
    // Initializes an order with purchase and wholesale discount details.
}

const std::string& Order::getId() const {
    // Returns the order ID.
    return id;
}

const std::string& Order::getCustomerId() const {
    // Returns the ID of the customer who placed the order.
    return customerId;
}

const std::string& Order::getProductId() const {
    // Returns the purchased product ID.
    return productId;
}

const std::string& Order::getProductName() const {
    // Returns the purchased product name.
    return productName;
}

int Order::getQuantity() const {
    // Returns the originally purchased quantity.
    return quantity;
}

int Order::getReturnedQuantity() const {
    // Returns the quantity already returned from this order.
    return returnedQuantity;
}

int Order::getRemainingQuantity() const {
    // Returns the remaining unreturned quantity for this order.
    return 0;
}

double Order::getUnitPrice() const {
    // Returns the unit price at purchase time.
    return unitPrice;
}

double Order::getDiscountRate() const {
    // Returns the wholesale discount percentage applied.
    return discountRate;
}

double Order::getDiscountAmount() const {
    // Returns the total discount amount deducted.
    return discountAmount;
}

double Order::getTotalPrice() const {
    // Returns the final payable order total after discount.
    return totalPrice;
}

bool Order::addReturnedQuantity(int qty) {
    // Records a returned quantity if it does not exceed the remaining quantity.
    (void)qty;
    return false;
}
