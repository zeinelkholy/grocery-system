#include "managers/AdminManager.h"

#include "utils/Validation.h"

AdminManager::AdminManager(IdGenerator& idGen) : idGen(idGen) {
}

Admin* AdminManager::signIn(const std::string& username, const std::string& password) {
    Admin* admin = findByUsername(username);
    if (admin != nullptr && admin->checkPassword(password)) {
        return admin;
    }
    return nullptr;
}

Admin* AdminManager::addAdmin(const std::string& username,
                              const std::string& password,
                              const std::string& name) {
    if (!Validation::isNonEmpty(username) || !Validation::hasNoDelimiter(username) ||
        !Validation::isNonEmpty(password) || !Validation::hasNoDelimiter(password) ||
        !Validation::isNonEmpty(name) || !Validation::hasNoDelimiter(name)) {
        return nullptr;
    }

    if (findByUsername(username) != nullptr) {
        return nullptr;
    }

    std::string newId = idGen.nextAdminId();
    admins.pushBack(Admin(newId, username, password, name));
    return findById(newId);
}

Admin* AdminManager::findById(const std::string& id) {
    return admins.find([&id](const Admin& a) { return a.getId() == id; });
}

Admin* AdminManager::findByUsername(const std::string& username) {
    return admins.find([&username](const Admin& a) { return a.getUsername() == username; });
}

LinkedList<Admin>& AdminManager::getAdmins() {
    return admins;
}

const LinkedList<Admin>& AdminManager::getAdmins() const {
    return admins;
}
