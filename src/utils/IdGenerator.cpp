#include "utils/IdGenerator.h"

static void syncCounter(int& next, const std::string& existingId) {
    const int number = std::stoi(existingId.substr(1));
    if (number >= next) {
        next = number + 1;
    }
}

IdGenerator::IdGenerator()
    : nextAdminNum(3201), nextCustomerNum(3201), nextProductNum(3201), nextOrderNum(3201) {}

std::string IdGenerator::nextAdminId() {
    return "A" + std::to_string(nextAdminNum++);
}

std::string IdGenerator::nextCustomerId() {
    return "C" + std::to_string(nextCustomerNum++);
}

std::string IdGenerator::nextProductId() {
    return "P" + std::to_string(nextProductNum++);
}

std::string IdGenerator::nextOrderId() {
    return "O" + std::to_string(nextOrderNum++);
}

void IdGenerator::syncAdminId(const std::string& existingId) {
    syncCounter(nextAdminNum, existingId);
}

void IdGenerator::syncCustomerId(const std::string& existingId) {
    syncCounter(nextCustomerNum, existingId);
}

void IdGenerator::syncProductId(const std::string& existingId) {
    syncCounter(nextProductNum, existingId);
}

void IdGenerator::syncOrderId(const std::string& existingId) {
    syncCounter(nextOrderNum, existingId);
}