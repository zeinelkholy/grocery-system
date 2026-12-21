#include "managers/OrderManager.h"

#include <iomanip>
#include <iostream>

OrderManager::OrderManager(IdGenerator& idGen) : idGen(idGen) {
}

Order* OrderManager::buyProduct(const std::string& customerId,
                                const std::string& productId,
                                int quantity,
                                ProductManager& productManager,
                                std::string& errorMessage) {
    errorMessage.clear();

    if (customerId.empty()) {
        errorMessage = "Customer ID cannot be empty.";
        return nullptr;
    }

    if (quantity <= 0) {
        errorMessage = "Quantity must be greater than zero.";
        return nullptr;
    }

    Product* product = productManager.findById(productId);
    if (product == nullptr) {
        errorMessage = "Product not found.";
        return nullptr;
    }

    if (product->getStock() == 0) {
        errorMessage = "Product is out of stock.";
        return nullptr;
    }

    if (!product->meetsMinBulk(quantity)) {
        errorMessage = "Minimum bulk quantity for " + product->getName() +
                       " is " + std::to_string(product->getMinBulkQty()) + ".";
        return nullptr;
    }

    if (!product->hasStock(quantity)) {
        errorMessage = "Insufficient stock. Available: " +
                       std::to_string(product->getStock()) + ".";
        return nullptr;
    }

    double unitPrice = product->getPrice();
    double subtotal = unitPrice * quantity;
    double discountRate = 0.0;
    double discountAmount = 0.0;

    if (product->qualifiesForDiscount(quantity)) {
        discountRate = product->getDiscountRate();
        discountAmount = subtotal * (discountRate / 100.0);
    }

    double totalPrice = subtotal - discountAmount;

    if (!product->decreaseStock(quantity)) {
        errorMessage = "Failed to update stock.";
        return nullptr;
    }

    std::string newId = idGen.nextOrderId();
    orders.pushBack(Order(newId,
                          customerId,
                          product->getId(),
                          product->getName(),
                          quantity,
                          0,
                          unitPrice,
                          discountRate,
                          discountAmount,
                          totalPrice));
    return findById(newId);
}

bool OrderManager::returnProduct(const std::string& customerId,
                                 const std::string& productId,
                                 int quantity,
                                 ProductManager& productManager,
                                 std::string& errorMessage) {
    errorMessage.clear();

    if (quantity <= 0) {
        errorMessage = "Return quantity must be greater than zero.";
        return false;
    }

    Product* product = productManager.findById(productId);
    if (product == nullptr) {
        errorMessage = "Product not found.";
        return false;
    }

    int availableToReturn = 0;
    orders.forEach([&](const Order& o) {
        if (o.getCustomerId() == customerId && o.getProductId() == productId) {
            availableToReturn += o.getRemainingQuantity();
        }
    });

    if (availableToReturn == 0) {
        errorMessage = "No previous returnable purchase found for this product.";
        return false;
    }

    if (quantity > availableToReturn) {
        errorMessage = "Cannot return more than purchased. Returnable quantity: " +
                       std::to_string(availableToReturn) + ".";
        return false;
    }

    int remaining = quantity;
    orders.forEach([&](Order& o) {
        if (remaining > 0 && o.getCustomerId() == customerId && o.getProductId() == productId) {
            int canReturn = o.getRemainingQuantity();
            if (canReturn > 0) {
                int toReturn = (remaining < canReturn) ? remaining : canReturn;
                o.addReturnedQuantity(toReturn);
                remaining -= toReturn;
            }
        }
    });

    product->increaseStock(quantity);
    return true;
}

std::size_t OrderManager::countOrdersByCustomer(const std::string& customerId) const {
    return orders.countIf([&customerId](const Order& o) {
        return o.getCustomerId() == customerId;
    });
}

void OrderManager::displayCustomerReceipt(const std::string& customerId) const {
    bool found = false;
    double grandSubtotal = 0.0;
    double grandDiscount = 0.0;
    double grandTotal = 0.0;
    double grandRefund = 0.0;

    std::ios_base::fmtflags oldFlags = std::cout.flags();
    std::streamsize oldPrecision = std::cout.precision();

    orders.forEach([&](const Order& o) {
        if (o.getCustomerId() == customerId) {
            if (!found) {
                std::cout << "\n=== Customer Receipt (" << customerId << ") ===\n";
                std::cout << std::left
                          << std::setw(8) << "Order"
                          << std::setw(22) << "Product"
                          << std::setw(5) << "Qty"
                          << std::setw(5) << "Ret"
                          << std::setw(10) << "Unit"
                          << std::setw(9) << "Disc(%)"
                          << std::setw(11) << "Disc(EGP)"
                          << "Total(EGP)\n";
                std::cout << std::string(80, '-') << "\n";
                found = true;
            }

            double ratio = (o.getQuantity() > 0)
                               ? (static_cast<double>(o.getRemainingQuantity()) / o.getQuantity())
                               : 0.0;
            double rowSubtotal = o.getUnitPrice() * o.getRemainingQuantity();
            double rowDiscount = o.getDiscountAmount() * ratio;
            double rowTotal = o.getTotalPrice() * ratio;

            std::cout << std::left
                      << std::setw(8) << o.getId()
                      << std::setw(22) << o.getProductName()
                      << std::setw(5) << o.getQuantity()
                      << std::setw(5) << o.getReturnedQuantity()
                      << std::setw(10) << std::fixed << std::setprecision(2) << o.getUnitPrice()
                      << std::setw(9) << std::fixed << std::setprecision(1) << o.getDiscountRate()
                      << std::setw(11) << std::fixed << std::setprecision(2) << rowDiscount
                      << std::fixed << std::setprecision(2) << rowTotal << "\n";

            grandSubtotal += rowSubtotal;
            grandDiscount += rowDiscount;
            grandTotal += rowTotal;
            if (o.getQuantity() > 0 && o.getReturnedQuantity() > 0) {
                grandRefund += o.getTotalPrice() *
                               (static_cast<double>(o.getReturnedQuantity()) / o.getQuantity());
            }
        }
    });

    if (!found) {
        std::cout << "No orders found for customer " << customerId << ".\n";
    } else {
        std::cout << std::string(80, '-') << "\n";
        std::cout << std::fixed << std::setprecision(2)
                  << "Subtotal: " << grandSubtotal << " EGP\n"
                  << "Total Wholesale Discount: -" << grandDiscount << " EGP\n"
                  << "Grand Total: " << grandTotal << " EGP\n";
        if (grandRefund > 0.0) {
            std::cout << "Returned Items Refund (deducted): " << grandRefund << " EGP\n";
        }
    }

    std::cout.flags(oldFlags);
    std::cout.precision(oldPrecision);
}

Order* OrderManager::findById(const std::string& orderId) {
    return orders.find([&orderId](const Order& o) {
        return o.getId() == orderId;
    });
}

LinkedList<Order>& OrderManager::getOrders() {
    return orders;
}

const LinkedList<Order>& OrderManager::getOrders() const {
    return orders;
}
