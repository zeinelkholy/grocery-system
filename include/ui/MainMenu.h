#pragma once

#include "managers/AdminManager.h"
#include "managers/CustomerManager.h"
#include "managers/OrderManager.h"
#include "managers/ProductManager.h"
#include "storage/FileStorage.h"
#include "ui/AdminMenu.h"
#include "ui/CustomerMenu.h"

class MainMenu {
private:
    AdminManager& adminManager;
    CustomerManager& customerManager;
    ProductManager& productManager;
    OrderManager& orderManager;
    FileStorage& storage;
    AdminMenu& adminMenu;
    CustomerMenu& customerMenu;

    void handleCustomerSignIn();
    void handleCustomerRegister();
    void handleAdminSignIn();

public:
    MainMenu(AdminManager& adminManager,
             CustomerManager& customerManager,
             ProductManager& productManager,
             OrderManager& orderManager,
             FileStorage& storage,
             AdminMenu& adminMenu,
             CustomerMenu& customerMenu);

    void run();
};
