#include "bits.h"
#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <cstring>
#include <sstream>
#include <cmath>
#include <type_traits>
#include <vector>

template<typename T>
void editRepresentation(T value, unsigned index, Operation op) {
    std::vector<unsigned char> bytes(sizeof value);
    std::memcpy(bytes.data(), &value, sizeof value);
    auto edited = changeRepresentation(bytes, index, op);
    std::cout << "Before: "; printRepresentation(bytes);
    std::cout << "After:  "; printRepresentation(edited);
    // Arbitrary representations of bool and long double can be invalid.
    // Retain the edited bytes without interpreting them as a C++ object.
    if constexpr (!std::is_same_v<T, bool> && !std::is_same_v<T, long double>) {
        std::memcpy(&value, edited.data(), sizeof value);
        if constexpr (std::is_same_v<T, char>)
            std::cout << "Result (char code): " << static_cast<int>(value) << '\n';
        else std::cout << "Result: " << value << '\n';
    } else {
        std::cout << "Edited object representation shown above.\n";
    }
}

template<typename T>
void editIntegral(const std::string& text, unsigned index, Operation op) {
    std::istringstream input(text);
    long long value;
    char extra;
    if (!(input >> value) || (input >> extra) ||
        value < static_cast<long long>(std::numeric_limits<T>::min()) ||
        value > static_cast<long long>(std::numeric_limits<T>::max())) {
        std::cout << "Invalid value for this type\n";
        return;
    }
    editRepresentation(static_cast<T>(value), index, op);
}

template<typename T>
void editReal(const std::string& text, unsigned index, Operation op) {
    std::istringstream input(text);
    T value;
    char extra;
    if (!(input >> value) || (input >> extra)) {
        std::cout << "Invalid floating point value\n";
        return;
    }
    editRepresentation(value, index, op);
}

int main() {
    printSizes();
    std::cout << "\nSigned and unsigned integers\n";
    for (int value : {42, -42, 0}) printInteger(value);
    printUnsigned(42u);
    std::cout << "\nFloat values\n";
    for (float value : {3.14f, -2.5f, 0.0f, std::numeric_limits<float>::denorm_min(),
                        std::numeric_limits<float>::infinity()}) printFloat(value);
    std::cout << "\nDouble values\n";
    for (double value : {3.14, -2.5, 0.0, std::numeric_limits<double>::denorm_min(),
                         std::numeric_limits<double>::infinity()}) printDouble(value);
    std::cout << "\nBit operations: set, clear, toggle\n";
    printInteger(editInteger(0, 3, Operation::Set));
    printInteger(editInteger(15, 2, Operation::Clear));
    printInteger(editInteger(0, 1, Operation::Toggle));
    printFloat(editFloat(1.0f, 31, Operation::Toggle));
    printDouble(editDouble(1.0, 63, Operation::Toggle));
    std::cout << "\nIndividual task: Kernighan bit count\n";
    for (std::uint32_t value : {0u, 1u, 15u, 0x80000001u})
        std::cout << value << " -> " << countOnes(value) << '\n';

    std::cout << "\nInteractive editor: bool, char, short, int, long, float, double, long_double (or quit): ";
    std::string type;
    while (std::cin >> type && type != "quit") {
        std::cout << "Value, bit index (0 = least significant), operation (set/clear/toggle): ";
        std::string input;
        unsigned index;
        std::string command;
        if (!(std::cin >> input >> index >> command)) return 1;
        Operation op;
        if (command == "set") op = Operation::Set;
        else if (command == "clear") op = Operation::Clear;
        else if (command == "toggle") op = Operation::Toggle;
        else { std::cout << "Unknown operation\n"; continue; }
        try {
            if (type == "bool") {
                if (input == "0" || input == "1") editRepresentation(input == "1", index, op);
                else std::cout << "Expected 0 or 1\n";
            } else if (type == "char") editIntegral<char>(input, index, op);
            else if (type == "short") editIntegral<short>(input, index, op);
            else if (type == "int") editIntegral<int>(input, index, op);
            else if (type == "long") editIntegral<long>(input, index, op);
            else if (type == "float") editReal<float>(input, index, op);
            else if (type == "double") editReal<double>(input, index, op);
            else if (type == "long_double") editReal<long double>(input, index, op);
            else std::cout << "Unknown type\n";
        } catch (const std::out_of_range& error) { std::cout << error.what() << '\n'; }
        std::cout << "\nType bool, char, short, int, long, float, double, long_double (or quit): ";
    }
}

