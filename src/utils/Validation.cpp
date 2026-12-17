#include "utils/Validation.h"

#include <cstdlib>
#include <iostream>
#include <sstream>

namespace Validation {

bool isNonEmpty(const std::string& text) {
    return text.find_first_not_of(" \t\r\n\f\v") != std::string::npos;
}

bool hasNoDelimiter(const std::string& text) {
    return text.find('|') == std::string::npos;
}

bool isValidPrice(double price) {
    return price > 0.0;
}

bool isValidStock(int stock) {
    return stock >= 0;
}

bool isPositiveQuantity(int qty) {
    return qty > 0;
}

bool isValidDiscountRate(double rate) {
    return rate >= 0.0 && rate <= 100.0;
}

int readInt(const std::string& prompt) {
    while (true) {
        std::istringstream in(readLine(prompt));
        int value;
        if (in >> value && (in >> std::ws).eof()) {
            return value;
        }
        std::cout << "Please enter a whole number.\n";
    }
}

double readDouble(const std::string& prompt) {
    while (true) {
        std::istringstream in(readLine(prompt));
        double value;
        if (in >> value && (in >> std::ws).eof()) {
            return value;
        }
        std::cout << "Please enter a number.\n";
    }
}

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        std::cout << "\nInput closed. Exiting.\n";
        std::exit(0);
    }
    return line;
}

}
