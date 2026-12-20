#include "storage/FileStorage.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

// One record per line, fields separated by '|'.

static const int MAX_FIELDS = 10;

// Splits a line into exactly 'expected' fields. Returns false otherwise.
static bool splitLine(const std::string& line, std::string fields[], int expected) {
    std::istringstream in(line);
    std::string part;
    int count = 0;
    while (std::getline(in, part, '|')) {
        if (count == expected) return false;
        fields[count++] = part;
    }
    return count == expected;
}

// Converts text to a number. The whole text must be used.
template <typename T>
static bool toNumber(const std::string& text, T& value) {
    std::istringstream in(text);
    return (in >> value) && (in >> std::ws).eof();
}

// Reads a data file line by line and passes each record's fields to 'addRecord'.
// If the file does not exist yet, the starting data in the seed folder is used.
template <typename Fn>
static bool readRecords(const std::string& dataDir, const std::string& fileName,
                        int fieldCount, Fn addRecord) {
    std::string path = dataDir + fileName;
    std::ifstream file(path);
    if (!file) {
        path = dataDir + "seed/" + fileName;
        file.open(path);
        if (!file) return true;  // no data and no seed means no records
    }

    std::string line;
    int lineNumber = 0;
    bool ok = true;
    while (std::getline(file, line)) {
        ++lineNumber;
        if (!line.empty() && line.back() == '\r') line.pop_back();  // Windows line ending
        if (line.empty()) continue;

        std::string fields[MAX_FIELDS];
        if (!splitLine(line, fields, fieldCount) || !addRecord(fields)) {
            std::cout << "Warning: skipped bad line " << lineNumber << " in " << path << "\n";
            ok = false;
        }
    }
    return ok;
}

// Overwrites a file with every record in the list.
template <typename T, typename Fn>
static bool writeRecords(const std::string& path, const LinkedList<T>& list, Fn writeRecord) {
    std::ofstream file(path);
    if (!file) {
        std::cout << "Error: could not write " << path << "\n";
        return false;
    }

    file << std::setprecision(15);  // keep prices exact
    list.forEach([&file, &writeRecord](const T& item) {
        writeRecord(file, item);
        file << '\n';
    });

    file.flush();
    return file.good();
}

FileStorage::FileStorage(const std::string& dataDir) : dataDir(dataDir) {
    // Initializes file storage with the target data directory path.
}

// ---------- Admins: id|name|username|password ----------

bool FileStorage::loadAdmins(LinkedList<Admin>& admins, IdGenerator& idGen) {
    admins.clear();
    return readRecords(dataDir, "admins.txt", 4, [&](const std::string f[]) {
        // The Admin constructor takes (id, username, password, name).
        admins.pushBack(Admin(f[0], f[2], f[3], f[1]));
        idGen.syncAdminId(f[0]);
        return true;
    });
}

bool FileStorage::saveAdmins(const LinkedList<Admin>& admins) {
    return writeRecords(dataDir + "admins.txt", admins, [](std::ostream& out, const Admin& a) {
        out << a.getId() << '|' << a.getName() << '|' << a.getUsername() << '|' << a.getPassword();
    });
}

// ---------- Customers: id|name|username|password ----------

bool FileStorage::loadCustomers(LinkedList<Customer>& customers, IdGenerator& idGen) {
    customers.clear();
    return readRecords(dataDir, "customers.txt", 4, [&](const std::string f[]) {
        customers.pushBack(Customer(f[0], f[1], f[2], f[3]));
        idGen.syncCustomerId(f[0]);
        return true;
    });
}

bool FileStorage::saveCustomers(const LinkedList<Customer>& customers) {
    return writeRecords(dataDir + "customers.txt", customers, [](std::ostream& out, const Customer& c) {
        out << c.getId() << '|' << c.getName() << '|' << c.getUsername() << '|' << c.getPassword();
    });
}

// ---------- Products: id|name|price|stock|minBulkQty|discountThreshold|discountRate ----------

bool FileStorage::loadProducts(LinkedList<Product>& products, IdGenerator& idGen) {
    products.clear();
    return readRecords(dataDir, "products.txt", 7, [&](const std::string f[]) {
        double price = 0.0, rate = 0.0;
        int stock = 0, minBulk = 0, threshold = 0;
        if (!toNumber(f[2], price) || !toNumber(f[3], stock) || !toNumber(f[4], minBulk) ||
            !toNumber(f[5], threshold) || !toNumber(f[6], rate)) {
            return false;
        }
        products.pushBack(Product(f[0], f[1], price, stock, minBulk, threshold, rate));
        idGen.syncProductId(f[0]);
        return true;
    });
}

bool FileStorage::saveProducts(const LinkedList<Product>& products) {
    return writeRecords(dataDir + "products.txt", products, [](std::ostream& out, const Product& p) {
        out << p.getId() << '|' << p.getName() << '|' << p.getPrice() << '|' << p.getStock() << '|'
            << p.getMinBulkQty() << '|' << p.getDiscountThreshold() << '|' << p.getDiscountRate();
    });
}

// ---------- Orders: id|customerId|productId|productName|quantity|returnedQuantity|
//                    unitPrice|discountRate|discountAmount|totalPrice ----------

bool FileStorage::loadOrders(LinkedList<Order>& orders, IdGenerator& idGen) {
    orders.clear();
    return readRecords(dataDir, "orders.txt", 10, [&](const std::string f[]) {
        int quantity = 0, returned = 0;
        double unitPrice = 0.0, rate = 0.0, discount = 0.0, total = 0.0;
        if (!toNumber(f[4], quantity) || !toNumber(f[5], returned) || !toNumber(f[6], unitPrice) ||
            !toNumber(f[7], rate) || !toNumber(f[8], discount) || !toNumber(f[9], total)) {
            return false;
        }
        orders.pushBack(Order(f[0], f[1], f[2], f[3], quantity, returned,
                              unitPrice, rate, discount, total));
        idGen.syncOrderId(f[0]);
        idGen.syncProductId(f[2]);  // never reuse a deleted product's ID
        return true;
    });
}

bool FileStorage::saveOrders(const LinkedList<Order>& orders) {
    return writeRecords(dataDir + "orders.txt", orders, [](std::ostream& out, const Order& o) {
        out << o.getId() << '|' << o.getCustomerId() << '|' << o.getProductId() << '|'
            << o.getProductName() << '|' << o.getQuantity() << '|' << o.getReturnedQuantity() << '|'
            << o.getUnitPrice() << '|' << o.getDiscountRate() << '|' << o.getDiscountAmount() << '|'
            << o.getTotalPrice();
    });
}

// ---------- Everything ----------

bool FileStorage::loadAll(LinkedList<Admin>& admins,
                          LinkedList<Customer>& customers,
                          LinkedList<Product>& products,
                          LinkedList<Order>& orders,
                          IdGenerator& idGen) {
    // Each call comes first so that one failure does not stop the others.
    bool ok = loadAdmins(admins, idGen);
    ok = loadCustomers(customers, idGen) && ok;
    ok = loadProducts(products, idGen) && ok;
    ok = loadOrders(orders, idGen) && ok;
    return ok;
}

bool FileStorage::saveAll(const LinkedList<Admin>& admins,
                          const LinkedList<Customer>& customers,
                          const LinkedList<Product>& products,
                          const LinkedList<Order>& orders) {
    bool ok = saveAdmins(admins);
    ok = saveCustomers(customers) && ok;
    ok = saveProducts(products) && ok;
    ok = saveOrders(orders) && ok;
    return ok;
}