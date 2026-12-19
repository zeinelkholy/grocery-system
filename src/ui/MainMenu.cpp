#include "ui/MainMenu.h"

#include <iostream>
#include <string>

#include "utils/Validation.h"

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
}

void MainMenu::run() {
    bool running = true;
    while (running) {
        std::cout << "\n=== Grocery System Main Menu ===\n"
                  << "1. Customer Sign In\n"
                  << "2. Customer Register\n"
                  << "3. Admin Sign In\n"
                  << "4. Exit\n";

        int choice = Validation::readInt("Choose an option: ");

        switch (choice) {
            case 1:
                handleCustomerSignIn();
                break;
            case 2:
                handleCustomerRegister();
                break;
            case 3:
                handleAdminSignIn();
                break;
            case 4:
                std::cout << "Goodbye.\n";
                running = false;
                break;
            default:
                std::cout << "Invalid option. Please try again.\n";
                break;
        }
    }
}

void MainMenu::handleCustomerSignIn() {
    std::string username = Validation::readLine("Enter username: ");
    std::string password = Validation::readLine("Enter password: ");

    if (!Validation::isNonEmpty(username) || !Validation::isNonEmpty(password)) {
        std::cout << "Username and password cannot be empty.\n";
        return;
    }

    Customer* customer = customerManager.signIn(username, password);
    if (customer == nullptr) {
        std::cout << "Invalid username or password.\n";
        return;
    }

    std::cout << "Welcome, " << customer->getName() << "!\n";
    customerMenu.run(*customer);
}

void MainMenu::handleCustomerRegister() {
    std::string name = Validation::readLine("Enter full name: ");
    if (!Validation::isNonEmpty(name) || !Validation::hasNoDelimiter(name)) {
        std::cout << "Invalid name (must be non-empty and cannot contain '|').\n";
        return;
    }

    std::string username = Validation::readLine("Choose a username: ");
    if (!Validation::isNonEmpty(username) || !Validation::hasNoDelimiter(username)) {
        std::cout << "Invalid username (must be non-empty and cannot contain '|').\n";
        return;
    }

    std::string password = Validation::readLine("Choose a password: ");
    if (!Validation::isNonEmpty(password) || !Validation::hasNoDelimiter(password)) {
        std::cout << "Invalid password (must be non-empty and cannot contain '|').\n";
        return;
    }

    Customer* created = customerManager.registerCustomer(name, username, password);
    if (created == nullptr) {
        std::cout << "Registration failed. Username may already exist.\n";
        return;
    }

    storage.saveCustomers(customerManager.getCustomers());
    std::cout << "Registration successful! Your customer ID is: " << created->getId() << "\n";
}

void MainMenu::handleAdminSignIn() {
    std::string username = Validation::readLine("Enter admin username: ");
    std::string password = Validation::readLine("Enter admin password: ");

    if (!Validation::isNonEmpty(username) || !Validation::isNonEmpty(password)) {
        std::cout << "Username and password cannot be empty.\n";
        return;
    }

    Admin* admin = adminManager.signIn(username, password);
    if (admin == nullptr) {
        std::cout << "Invalid admin username or password.\n";
        return;
    }

    std::cout << "Welcome, " << admin->getName() << "!\n";
    adminMenu.run(*admin);
}
