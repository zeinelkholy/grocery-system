#include "utils/Validation.h"

namespace Validation {

bool isNonEmpty(const std::string& text) {
    // Checks that the string is not empty or whitespace-only.
    (void)text;
    return false;
}

bool hasNoDelimiter(const std::string& text) {
    // Checks that the string does not contain the file delimiter character.
    (void)text;
    return false;
}

bool isValidPrice(double price) {
    // Checks that the product price is strictly positive.
    (void)price;
    return false;
}

bool isValidStock(int stock) {
    // Checks that the stock quantity is zero or greater.
    (void)stock;
    return false;
}

bool isPositiveQuantity(int qty) {
    // Checks that a requested quantity is strictly greater than zero.
    (void)qty;
    return false;
}

bool isValidDiscountRate(double rate) {
    // Checks that the discount percentage is between 0 and 100.
    (void)rate;
    return false;
}

int readInt(const std::string& prompt) {
    // Safely reads and validates an integer from terminal input.
    (void)prompt;
    return 0;
}

double readDouble(const std::string& prompt) {
    // Safely reads and validates a floating-point number from terminal input.
    (void)prompt;
    return 0.0;
}

std::string readLine(const std::string& prompt) {
    // Prompts and reads a full line of text from terminal input.
    (void)prompt;
    return "";
}

}
