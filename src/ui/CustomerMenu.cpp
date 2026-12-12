#include "ui/CustomerMenu.h"

CustomerMenu::CustomerMenu(ProductManager& productManager,
                           OrderManager& orderManager,
                           FileStorage& storage)
    : productManager(productManager),
      orderManager(orderManager),
      storage(storage) {
    // Initializes the customer menu with manager and storage references.
}

void CustomerMenu::run(const Customer& currentCustomer) {
    // Runs the interactive customer menu loop until logout.
    (void)currentCustomer;
}

void CustomerMenu::handleDisplayProducts() {
    // Displays all products currently in stock.
}

void CustomerMenu::handleBuyProduct(const Customer& currentCustomer) {
    // Prompts for product ID and quantity and processes a wholesale purchase.
    (void)currentCustomer;
}

void CustomerMenu::handleReturnProduct(const Customer& currentCustomer) {
    // Prompts for product ID and quantity and processes a product return.
    (void)currentCustomer;
}

void CustomerMenu::handleDisplayReceipt(const Customer& currentCustomer) {
    // Displays the receipt for the logged-in customer's orders.
    (void)currentCustomer;
}
