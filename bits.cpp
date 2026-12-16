#include "bits.h"
#include <climits>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <type_traits>

static_assert(CHAR_BIT == 8, "Requires 8-bit bytes");
static_assert(sizeof(float) == 4 && sizeof(double) == 8, "Requires binary32 and binary64");
static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<double>::is_iec559,
              "Requires IEEE 754");
static_assert(sizeof(int) <= sizeof(std::uint64_t), "int is too wide");

std::uint64_t changeBit(std::uint64_t value, unsigned index, unsigned width, Operation op) {
    if (width == 0 || width > 64 || index >= width)
        throw std::out_of_range("bit index outside representation");
    const std::uint64_t mask = std::uint64_t{1} << index;
    switch (op) {
        case Operation::Set: value |= mask; break;
        case Operation::Clear: value &= ~mask; break;
        case Operation::Toggle: value ^= mask; break;
    }
    return value;
}

unsigned countOnes(std::uint32_t value) {
    unsigned count = 0;
    while (value != 0) { value &= value - 1; ++count; }
    return count;
}

template<typename U> static void showBits(U bits, unsigned width, unsigned sign, unsigned exponent) {
    for (unsigned i = width; i-- > 0;) {
        std::cout << ((bits >> i) & U{1});
        if (i == sign || (exponent && i == exponent)) std::cout << " | ";
    }
    std::cout << '\n';
}

void printSizes() {
    std::cout << "\nType sizes (bytes)\n";
#define SIZE(T, COMMENT) std::cout << std::left << std::setw(15) << #T << std::setw(4) << sizeof(T) << COMMENT << '\n'
    SIZE(bool, "logical"); SIZE(char, "character"); SIZE(short int, "integer");
    SIZE(int, "integer"); SIZE(long int, "integer"); SIZE(float, "IEEE binary32");
    SIZE(double, "IEEE binary64"); SIZE(long double, "extended, platform dependent");
#undef SIZE
}

void printInteger(int value) {
    using U = std::make_unsigned_t<int>;
    U bits;
    std::memcpy(&bits, &value, sizeof bits);
    std::cout << value << "  sign | remaining bits: ";
    showBits(bits, sizeof(bits) * CHAR_BIT, sizeof(bits) * CHAR_BIT - 1, 0);
}
void printUnsigned(unsigned value) {
    std::cout << value << "  unsigned bits: ";
    showBits(value, sizeof(value) * CHAR_BIT, sizeof(value) * CHAR_BIT, 0);
}
void printFloat(float value) {
    std::uint32_t bits;
    std::memcpy(&bits, &value, sizeof bits);
    std::cout << value << "  sign | exponent | fraction: ";
    showBits(bits, 32, 31, 23);
}
void printDouble(double value) {
    std::uint64_t bits;
    std::memcpy(&bits, &value, sizeof bits);
    std::cout << value << "  sign | exponent | fraction: ";
    showBits(bits, 64, 63, 52);
}
float editFloat(float value, unsigned index, Operation op) {
    std::uint32_t bits;
    std::memcpy(&bits, &value, sizeof bits);
    bits = static_cast<std::uint32_t>(changeBit(bits, index, 32, op));
    std::memcpy(&value, &bits, sizeof value);
    return value;
}
double editDouble(double value, unsigned index, Operation op) {
    std::uint64_t bits;
    std::memcpy(&bits, &value, sizeof bits);
    bits = changeBit(bits, index, 64, op);
    std::memcpy(&value, &bits, sizeof value);
    return value;
}
int editInteger(int value, unsigned index, Operation op) {
    using U = std::make_unsigned_t<int>;
    U bits;
    std::memcpy(&bits, &value, sizeof bits);
    bits = static_cast<U>(changeBit(bits, index, sizeof(bits) * CHAR_BIT, op));
    std::memcpy(&value, &bits, sizeof value);
    return value;
}

