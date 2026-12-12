#pragma once

#include <string>

#include "core/LinkedList.h"
#include "models/Admin.h"
#include "utils/IdGenerator.h"

class AdminManager {
private:
    LinkedList<Admin> admins;
    IdGenerator& idGen;

public:
    explicit AdminManager(IdGenerator& idGen);

    Admin* signIn(const std::string& username, const std::string& password);
    Admin* addAdmin(const std::string& username, const std::string& password, const std::string& name);
    Admin* findById(const std::string& id);
    Admin* findByUsername(const std::string& username);

    LinkedList<Admin>& getAdmins();
    const LinkedList<Admin>& getAdmins() const;
};
