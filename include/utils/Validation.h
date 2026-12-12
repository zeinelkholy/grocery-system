#pragma once

#include <string>

namespace Validation {
    bool isNonEmpty(const std::string& text);
    bool hasNoDelimiter(const std::string& text);
    bool isValidPrice(double price);
    bool isValidStock(int stock);
    bool isPositiveQuantity(int qty);
    bool isValidDiscountRate(double rate);

    int readInt(const std::string& prompt);
    double readDouble(const std::string& prompt);
    std::string readLine(const std::string& prompt);
}
