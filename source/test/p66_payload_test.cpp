#include <cassert>
#include <cstdint>
#include <iostream>
#include "p66.h"

int main()
{
    const uint8_t data[2] = { 0x9C, 0x60 };
    // 0x9C = 10 01 11 00
    // 0x60 = 01 10 00 00

    int symbol = -1;

    assert(p66::payloadSymbol2Bit(data, 16, 0, symbol) && symbol == 2);
    assert(p66::payloadSymbol2Bit(data, 16, 1, symbol) && symbol == 1);
    assert(p66::payloadSymbol2Bit(data, 16, 2, symbol) && symbol == 3);
    assert(p66::payloadSymbol2Bit(data, 16, 3, symbol) && symbol == 0);

    assert(p66::payloadSymbol2Bit(data, 16, 4, symbol) && symbol == 1);
    assert(p66::payloadSymbol2Bit(data, 16, 5, symbol) && symbol == 2);

    assert(!p66::payloadSymbol2Bit(data, 16, 8, symbol));

    std::cout << "[PASS] P66 MSB-first 2-bit payload symbols" << std::endl;
    return 0;
}
