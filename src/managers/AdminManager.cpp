#include "managers/AdminManager.h"

AdminManager::AdminManager(IdGenerator& idGen) : idGen(idGen) {
    // Initializes the admin manager with an ID generator reference.
}

Admin* AdminManager::signIn(const std::string& username, const std::string& password) {
    // Authenticates an admin by username and password.
    (void)username;
    (void)password;
    return nullptr;
}

Admin* AdminManager::addAdmin(const std::string& username,
                              const std::string& password,
                              const std::string& name) {
    // Creates and appends a new admin with an auto-generated ID.
    (void)username;
    (void)password;
    (void)name;
    return nullptr;
}

Admin* AdminManager::findById(const std::string& id) {
    // Searches for an admin by ID.
    (void)id;
    return nullptr;
}

Admin* AdminManager::findByUsername(const std::string& username) {
    // Searches for an admin by username.
    (void)username;
    return nullptr;
}

LinkedList<Admin>& AdminManager::getAdmins() {
    // Returns a mutable reference to the admin linked list.
    return admins;
}

const LinkedList<Admin>& AdminManager::getAdmins() const {
    // Returns a read-only reference to the admin linked list.
    return admins;
}
