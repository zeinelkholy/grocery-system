#include "utils/IdGenerator.h"

IdGenerator::IdGenerator()
    : nextAdminNum(1), nextCustomerNum(1), nextProductNum(1), nextOrderNum(1) {
    // Initializes all entity ID counters starting from 1.
}

std::string IdGenerator::nextAdminId() {
    // Generates and returns the next formatted admin ID.
    return "";
}

std::string IdGenerator::nextCustomerId() {
    // Generates and returns the next formatted customer ID.
    return "";
}

std::string IdGenerator::nextProductId() {
    // Generates and returns the next formatted product ID.
    return "";
}

std::string IdGenerator::nextOrderId() {
    // Generates and returns the next formatted order ID.
    return "";
}

void IdGenerator::syncAdminId(const std::string& existingId) {
    // Advances the admin ID counter past a loaded admin ID.
    (void)existingId;
}

void IdGenerator::syncCustomerId(const std::string& existingId) {
    // Advances the customer ID counter past a loaded customer ID.
    (void)existingId;
}

void IdGenerator::syncProductId(const std::string& existingId) {
    // Advances the product ID counter past a loaded product ID.
    (void)existingId;
}

void IdGenerator::syncOrderId(const std::string& existingId) {
    // Advances the order ID counter past a loaded order ID.
    (void)existingId;
}
