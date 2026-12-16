#include "bits.h"
#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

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

    std::cout << "\nInteractive editor: type int, float or double (or quit): ";
    std::string type;
    while (std::cin >> type && type != "quit") {
        std::cout << "Value, bit index (0 = least significant), operation (set/clear/toggle): ";
        double input;
        unsigned index;
        std::string command;
        if (!(std::cin >> input >> index >> command)) return 1;
        Operation op;
        if (command == "set") op = Operation::Set;
        else if (command == "clear") op = Operation::Clear;
        else if (command == "toggle") op = Operation::Toggle;
        else { std::cout << "Unknown operation\n"; continue; }
        try {
            if (type == "int") {
                if (!(input >= std::numeric_limits<int>::min() && input <= std::numeric_limits<int>::max()) ||
                    input != static_cast<int>(input)) {
                    std::cout << "Expected an integer in int range\n";
                } else {
                    int value = static_cast<int>(input);
                    printInteger(value); printInteger(editInteger(value, index, op));
                }
            } else if (type == "float") {
                float value = static_cast<float>(input);
                printFloat(value); printFloat(editFloat(value, index, op));
            } else if (type == "double") {
                printDouble(input); printDouble(editDouble(input, index, op));
            } else std::cout << "Unknown type\n";
        } catch (const std::out_of_range& error) { std::cout << error.what() << '\n'; }
        std::cout << "\nType int, float or double (or quit): ";
    }
}

