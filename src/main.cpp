#include "managers/AdminManager.h"
#include "managers/CustomerManager.h"
#include "managers/OrderManager.h"
#include "managers/ProductManager.h"
#include "storage/FileStorage.h"
#include "ui/AdminMenu.h"
#include "ui/CustomerMenu.h"
#include "ui/MainMenu.h"
#include "utils/IdGenerator.h"

int main() {
    // Wires all managers, storage, and menus, loads data, runs the app, and saves on exit.
    IdGenerator idGen;
    AdminManager adminManager(idGen);
    CustomerManager customerManager(idGen);
    ProductManager productManager(idGen);
    OrderManager orderManager(idGen);
    FileStorage storage;

    storage.loadAll(adminManager.getAdmins(),
                    customerManager.getCustomers(),
                    productManager.getProducts(),
                    orderManager.getOrders(),
                    idGen);

    AdminMenu adminMenu(productManager, orderManager, customerManager, storage);
    CustomerMenu customerMenu(productManager, orderManager, storage);
    MainMenu mainMenu(adminManager,
                      customerManager,
                      productManager,
                      orderManager,
                      storage,
                      adminMenu,
                      customerMenu);

    mainMenu.run();

    storage.saveAll(adminManager.getAdmins(),
                    customerManager.getCustomers(),
                    productManager.getProducts(),
                    orderManager.getOrders());

    return 0;
}
