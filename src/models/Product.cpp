#include "models/Product.h"

Product::Product()
    : id(""), name(""), price(0.0), stock(0), minBulkQty(1), discountThreshold(0), discountRate(0.0) {
    // Initializes an empty product object.
}

Product::Product(const std::string& id,
                 const std::string& name,
                 double price,
                 int stock,
                 int minBulkQty,
                 int discountThreshold,
                 double discountRate)
    : id(id),
      name(name),
      price(price),
      stock(stock),
      minBulkQty(minBulkQty),
      discountThreshold(discountThreshold),
      discountRate(discountRate) {
    // Initializes a product with pricing, stock, and wholesale settings.
}

const std::string& Product::getId() const {
    // Returns the product ID.
    return id;
}

const std::string& Product::getName() const {
    // Returns the product name.
    return name;
}

double Product::getPrice() const {
    // Returns the unit price.
    return price;
}

int Product::getStock() const {
    // Returns the available stock quantity.
    return stock;
}

int Product::getMinBulkQty() const {
    // Returns the minimum bulk order quantity.
    return minBulkQty;
}

int Product::getDiscountThreshold() const {
    // Returns the quantity threshold for a wholesale discount.
    return discountThreshold;
}

double Product::getDiscountRate() const {
    // Returns the wholesale discount percentage.
    return discountRate;
}

void Product::setName(const std::string& name) {
    // Updates the product name.
    this->name = name;
}

void Product::setPrice(double price) {
    // Updates the unit price.
    this->price = price;
}

void Product::setStock(int stock) {
    // Updates the available stock quantity.
    this->stock = stock;
}

void Product::setMinBulkQty(int minBulkQty) {
    // Updates the minimum bulk order quantity.
    this->minBulkQty = minBulkQty;
}

void Product::setDiscountThreshold(int discountThreshold) {
    // Updates the wholesale discount quantity threshold.
    this->discountThreshold = discountThreshold;
}

void Product::setDiscountRate(double discountRate) {
    // Updates the wholesale discount percentage.
    this->discountRate = discountRate;
}

bool Product::meetsMinBulk(int quantity) const {
    // Checks whether the requested quantity meets the minimum bulk requirement.
    (void)quantity;
    return false;
}

bool Product::qualifiesForDiscount(int quantity) const {
    // Checks whether the requested quantity qualifies for a wholesale discount.
    (void)quantity;
    return false;
}

bool Product::hasStock(int quantity) const {
    // Checks whether enough stock is available for the requested quantity.
    (void)quantity;
    return false;
}

bool Product::decreaseStock(int quantity) {
    // Decreases stock by the given quantity if sufficient stock exists.
    (void)quantity;
    return false;
}

void Product::increaseStock(int quantity) {
    // Increases stock by the given quantity.
    (void)quantity;
}
