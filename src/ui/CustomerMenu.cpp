#include "ui/CustomerMenu.h"

#include <iomanip>
#include <iostream>
#include <string>

#include "utils/Validation.h"

CustomerMenu::CustomerMenu(ProductManager& productManager,
                           OrderManager& orderManager,
                           FileStorage& storage)
    : productManager(productManager),
      orderManager(orderManager),
      storage(storage) {
}

void CustomerMenu::run(const Customer& currentCustomer) {
    bool running = true;
    while (running) {
        std::cout << "\n=== Customer Menu (" << currentCustomer.getName() << ") ===\n"
                  << "1. Display available products\n"
                  << "2. Buy a product\n"
                  << "3. Return a product\n"
                  << "4. Display receipt\n"
                  << "5. Log out\n";

        int choice = Validation::readInt("Choose an option: ");

        switch (choice) {
            case 1:
                handleDisplayProducts();
                break;
            case 2:
                handleBuyProduct(currentCustomer);
                break;
            case 3:
                handleReturnProduct(currentCustomer);
                break;
            case 4:
                handleDisplayReceipt(currentCustomer);
                break;
            case 5:
                std::cout << "Logged out.\n";
                running = false;
                break;
            default:
                std::cout << "Invalid option. Please try again.\n";
                break;
        }
    }
}

void CustomerMenu::handleDisplayProducts() {
    productManager.displayAvailableProducts();
}

void CustomerMenu::handleBuyProduct(const Customer& currentCustomer) {
    std::string productId = Validation::readLine("Enter product ID to buy: ");
    if (!Validation::isNonEmpty(productId)) {
        std::cout << "Product ID cannot be empty.\n";
        return;
    }

    Product* existing = productManager.findById(productId);
    if (existing == nullptr) {
        std::cout << "Product not found.\n";
        return;
    }

    std::cout << "Selected: " << existing->getName()
              << " | Price: " << std::fixed << std::setprecision(2) << existing->getPrice() << " EGP"
              << " | Stock: " << existing->getStock()
              << " | MinBulk: " << existing->getMinBulkQty();
    if (existing->getDiscountThreshold() > 0 && existing->getDiscountRate() > 0.0) {
        std::cout << " | Discount: " << std::setprecision(1) << existing->getDiscountRate()
                  << "% at " << existing->getDiscountThreshold() << "+";
    }
    std::cout << "\n";

    int quantity = Validation::readInt("Enter quantity to buy: ");
    if (!Validation::isPositiveQuantity(quantity)) {
        std::cout << "Quantity must be greater than zero.\n";
        return;
    }

    std::string errorMessage;
    Order* order = orderManager.buyProduct(currentCustomer.getId(),
                                           productId,
                                           quantity,
                                           productManager,
                                           errorMessage);
    if (order == nullptr) {
        std::cout << (errorMessage.empty() ? "Purchase failed." : errorMessage) << "\n";
        return;
    }

    bool productsSaved = storage.saveProducts(productManager.getProducts());
    bool ordersSaved = storage.saveOrders(orderManager.getOrders());
    if (!productsSaved || !ordersSaved) {
        std::cout << "Warning: purchase completed, but failed to save updated data.\n";
    }

    std::cout << "Purchase successful! Order ID: " << order->getId() << "\n"
              << "Item: " << order->getProductName()
              << " x" << order->getQuantity()
              << " @ " << std::fixed << std::setprecision(2) << order->getUnitPrice() << " EGP\n";
    if (order->getDiscountAmount() > 0.0) {
        std::cout << "Wholesale discount (" << std::setprecision(1) << order->getDiscountRate()
                  << "%): -" << std::setprecision(2) << order->getDiscountAmount() << " EGP\n";
    }
    std::cout << "Total: " << std::fixed << std::setprecision(2) << order->getTotalPrice() << " EGP\n";
}

void CustomerMenu::handleReturnProduct(const Customer& currentCustomer) {
    std::string productId = Validation::readLine("Enter product ID to return: ");
    if (!Validation::isNonEmpty(productId)) {
        std::cout << "Product ID cannot be empty.\n";
        return;
    }

    int quantity = Validation::readInt("Enter quantity to return: ");
    if (!Validation::isPositiveQuantity(quantity)) {
        std::cout << "Quantity must be greater than zero.\n";
        return;
    }

    std::string errorMessage;
    bool ok = orderManager.returnProduct(currentCustomer.getId(),
                                         productId,
                                         quantity,
                                         productManager,
                                         errorMessage);
    if (!ok) {
        std::cout << (errorMessage.empty() ? "Return failed." : errorMessage) << "\n";
        return;
    }

    bool productsSaved = storage.saveProducts(productManager.getProducts());
    bool ordersSaved = storage.saveOrders(orderManager.getOrders());
    if (!productsSaved || !ordersSaved) {
        std::cout << "Warning: return completed, but failed to save updated data.\n";
    }

    std::cout << "Return processed successfully for " << quantity
              << " unit(s) of product " << productId << ".\n";
}

void CustomerMenu::handleDisplayReceipt(const Customer& currentCustomer) {
    orderManager.displayCustomerReceipt(currentCustomer.getId());
}
