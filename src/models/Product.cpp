#include "models/Product.h"

Product::Product()
    : id(""), name(""), price(0.0), stock(0), minBulkQty(1), discountThreshold(0), discountRate(0.0) {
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
}

const std::string& Product::getId() const {
    return id;
}

const std::string& Product::getName() const {
    return name;
}

double Product::getPrice() const {
    return price;
}

int Product::getStock() const {
    return stock;
}

int Product::getMinBulkQty() const {
    return minBulkQty;
}

int Product::getDiscountThreshold() const {
    return discountThreshold;
}

double Product::getDiscountRate() const {
    return discountRate;
}

void Product::setName(const std::string& name) {
    this->name = name;
}

void Product::setPrice(double price) {
    this->price = price;
}

void Product::setStock(int stock) {
    this->stock = stock;
}

void Product::setMinBulkQty(int minBulkQty) {
    this->minBulkQty = minBulkQty;
}

void Product::setDiscountThreshold(int discountThreshold) {
    this->discountThreshold = discountThreshold;
}

void Product::setDiscountRate(double discountRate) {
    this->discountRate = discountRate;
}

bool Product::meetsMinBulk(int quantity) const {
    return quantity>0 && quantity>=minBulkQty;
}

bool Product::qualifiesForDiscount(int quantity) const {

    return discountThreshold > 0 && discountRate>0.0 && quantity>=discountThreshold;
}

bool Product::hasStock(int quantity) const {

    return quantity>0 && stock>=quantity;
}

bool Product::decreaseStock(int quantity) {
    if (!hasStock(quantity)) return false;
    stock-=quantity;
    return true;
}

void Product::increaseStock(int quantity) {
    if (quantity>0) stock+=quantity;
}
