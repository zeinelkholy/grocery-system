#include "ui/MainMenu.h"

MainMenu::MainMenu(AdminManager& adminManager,
                   CustomerManager& customerManager,
                   ProductManager& productManager,
                   OrderManager& orderManager,
                   FileStorage& storage,
                   AdminMenu& adminMenu,
                   CustomerMenu& customerMenu)
    : adminManager(adminManager),
      customerManager(customerManager),
      productManager(productManager),
      orderManager(orderManager),
      storage(storage),
      adminMenu(adminMenu),
      customerMenu(customerMenu) {
    // Initializes the main menu with all managers, storage, and sub-menus.
}

void MainMenu::run() {
    // Runs the top-level menu loop for sign in, registration, and exit.
}

void MainMenu::handleCustomerSignIn() {
    // Prompts for customer credentials and opens the customer menu on success.
}

void MainMenu::handleCustomerRegister() {
    // Prompts for new customer details, registers the account, and saves data.
}

void MainMenu::handleAdminSignIn() {
    // Prompts for admin credentials and opens the admin menu on success.
}
