#pragma once

#include <string>

class IdGenerator {
private:
    int nextAdminNum;
    int nextCustomerNum;
    int nextProductNum;
    int nextOrderNum;

public:
    IdGenerator();

    std::string nextAdminId();
    std::string nextCustomerId();
    std::string nextProductId();
    std::string nextOrderId();

    void syncAdminId(const std::string& existingId);
    void syncCustomerId(const std::string& existingId);
    void syncProductId(const std::string& existingId);
    void syncOrderId(const std::string& existingId);
};
