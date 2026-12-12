#include "ui/AdminMenu.h"

AdminMenu::AdminMenu(ProductManager& productManager,
                     OrderManager& orderManager,
                     CustomerManager& customerManager,
                     FileStorage& storage)
    : productManager(productManager),
      orderManager(orderManager),
      customerManager(customerManager),
      storage(storage) {
    // Initializes the admin menu with manager and storage references.
}

void AdminMenu::run(const Admin& currentAdmin) {
    // Runs the interactive admin menu loop until logout.
    (void)currentAdmin;
}

void AdminMenu::handleDisplayProducts() {
    // Displays all products including zero-stock items.
}

void AdminMenu::handleAdjustProduct() {
    // Prompts for a product ID and updates its details.
}

void AdminMenu::handleDeleteProduct() {
    // Prompts for a product ID and deletes it from inventory.
}

void AdminMenu::handleAddProduct() {
    // Prompts for new product and wholesale details and adds the product.
}

void AdminMenu::handleLowStockReport() {
    // Prompts for a stock threshold and displays low-stock products.
}

void AdminMenu::handleCustomerOrderReport() {
    // Prompts for a customer ID and displays their total order count.
}
