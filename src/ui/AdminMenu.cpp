#include "ui/AdminMenu.h"

#include <iostream>
#include <string>

#include "utils/Validation.h"

AdminMenu::AdminMenu(ProductManager& productManager,
                     OrderManager& orderManager,
                     CustomerManager& customerManager,
                     FileStorage& storage)
    : productManager(productManager),
      orderManager(orderManager),
      customerManager(customerManager),
      storage(storage) {
}

void AdminMenu::run(const Admin& currentAdmin) {
    bool running = true;
    while (running) {
        std::cout << "\n=== Admin Menu (" << currentAdmin.getName() << ") ===\n"
                  << "1. Display all products\n"
                  << "2. Adjust product by ID\n"
                  << "3. Delete product by ID\n"
                  << "4. Add new product\n"
                  << "5. Low-stock report\n"
                  << "6. Customer order report\n"
                  << "7. Log out\n";

        int choice = Validation::readInt("Choose an option: ");

        switch (choice) {
            case 1:
                handleDisplayProducts();
                break;
            case 2:
                handleAdjustProduct();
                break;
            case 3:
                handleDeleteProduct();
                break;
            case 4:
                handleAddProduct();
                break;
            case 5:
                handleLowStockReport();
                break;
            case 6:
                handleCustomerOrderReport();
                break;
            case 7:
                std::cout << "Logged out.\n";
                running = false;
                break;
            default:
                std::cout << "Invalid option. Please try again.\n";
                break;
        }
    }
}

void AdminMenu::handleDisplayProducts() {
    productManager.displayAllProducts();
}

void AdminMenu::handleAdjustProduct() {
    std::string id = Validation::readLine("Enter product ID to adjust: ");
    Product* existing = productManager.findById(id);
    if (existing == nullptr) {
        std::cout << "Product not found.\n";
        return;
    }

    std::cout << "Current details -> Name: " << existing->getName()
              << ", Price: " << existing->getPrice()
              << ", Stock: " << existing->getStock()
              << ", MinBulk: " << existing->getMinBulkQty()
              << ", DiscountQty: " << existing->getDiscountThreshold()
              << ", DiscountRate: " << existing->getDiscountRate() << "%\n";

    std::string name = Validation::readLine("Enter new product name: ");
    if (!Validation::isNonEmpty(name) || !Validation::hasNoDelimiter(name)) {
        std::cout << "Invalid product name.\n";
        return;
    }

    double price = Validation::readDouble("Enter new unit price (EGP): ");
    if (!Validation::isValidPrice(price)) {
        std::cout << "Price must be greater than zero.\n";
        return;
    }

    int stock = Validation::readInt("Enter new stock quantity: ");
    if (!Validation::isValidStock(stock)) {
        std::cout << "Stock cannot be negative.\n";
        return;
    }

    int minBulkQty = Validation::readInt("Enter new minimum bulk quantity: ");
    if (!Validation::isPositiveQuantity(minBulkQty)) {
        std::cout << "Minimum bulk quantity must be at least 1.\n";
        return;
    }

    int discountThreshold = Validation::readInt("Enter new discount quantity threshold (0 for none): ");
    if (discountThreshold < 0) {
        std::cout << "Discount threshold cannot be negative.\n";
        return;
    }

    double discountRate = Validation::readDouble("Enter new discount rate (0-100%): ");
    if (!Validation::isValidDiscountRate(discountRate)) {
        std::cout << "Discount rate must be between 0 and 100.\n";
        return;
    }

    if (productManager.adjustProduct(id, name, price, stock, minBulkQty, discountThreshold, discountRate)) {
        storage.saveProducts(productManager.getProducts());
        std::cout << "Product updated successfully.\n";
    } else {
        std::cout << "Failed to update product.\n";
    }
}

void AdminMenu::handleDeleteProduct() {
    std::string id = Validation::readLine("Enter product ID to delete: ");
    if (productManager.deleteProduct(id)) {
        storage.saveProducts(productManager.getProducts());
        std::cout << "Product deleted successfully.\n";
    } else {
        std::cout << "Product not found.\n";
    }
}

void AdminMenu::handleAddProduct() {
    std::string name = Validation::readLine("Enter product name: ");
    if (!Validation::isNonEmpty(name) || !Validation::hasNoDelimiter(name)) {
        std::cout << "Invalid product name.\n";
        return;
    }

    double price = Validation::readDouble("Enter unit price (EGP): ");
    if (!Validation::isValidPrice(price)) {
        std::cout << "Price must be greater than zero.\n";
        return;
    }

    int stock = Validation::readInt("Enter opening stock: ");
    if (!Validation::isValidStock(stock)) {
        std::cout << "Stock cannot be negative.\n";
        return;
    }

    int minBulkQty = Validation::readInt("Enter minimum bulk quantity: ");
    if (!Validation::isPositiveQuantity(minBulkQty)) {
        std::cout << "Minimum bulk quantity must be at least 1.\n";
        return;
    }

    int discountThreshold = Validation::readInt("Enter discount quantity threshold (0 for none): ");
    if (discountThreshold < 0) {
        std::cout << "Discount threshold cannot be negative.\n";
        return;
    }

    double discountRate = Validation::readDouble("Enter discount rate (0-100%): ");
    if (!Validation::isValidDiscountRate(discountRate)) {
        std::cout << "Discount rate must be between 0 and 100.\n";
        return;
    }

    Product* added = productManager.addProduct(name, price, stock, minBulkQty, discountThreshold, discountRate);
    if (added != nullptr) {
        storage.saveProducts(productManager.getProducts());
        std::cout << "Product added successfully with ID: " << added->getId() << "\n";
    } else {
        std::cout << "Failed to add product.\n";
    }
}

void AdminMenu::handleLowStockReport() {
    int threshold = Validation::readInt("Enter low-stock threshold: ");
    if (threshold < 0) {
        std::cout << "Threshold cannot be negative.\n";
        return;
    }

    productManager.displayLowStockReport(threshold);
}

void AdminMenu::handleCustomerOrderReport() {
    std::string customerId = Validation::readLine("Enter customer ID: ");
    Customer* customer = customerManager.findById(customerId);
    if (customer == nullptr) {
        std::cout << "Customer not found.\n";
        return;
    }

    std::size_t orderCount = orderManager.countOrdersByCustomer(customerId);
    std::cout << "Customer " << customer->getName()
              << " (" << customerId << ") has placed "
              << orderCount << " order(s).\n";
}
