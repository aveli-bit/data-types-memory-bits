#pragma once
#include <cstdint>
#include <string>

enum class Operation { Set, Clear, Toggle };
std::uint64_t changeBit(std::uint64_t value, unsigned index, unsigned width, Operation op);
unsigned countOnes(std::uint32_t value);
void printSizes();
void printInteger(int value);
void printUnsigned(unsigned value);
void printFloat(float value);
void printDouble(double value);
float editFloat(float value, unsigned index, Operation op);
double editDouble(double value, unsigned index, Operation op);
int editInteger(int value, unsigned index, Operation op);

