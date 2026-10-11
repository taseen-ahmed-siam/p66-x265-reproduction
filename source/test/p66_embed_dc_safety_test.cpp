#include <cassert>
#include <cstdint>
#include <iostream>
#include "p66.h"

int main()
{
    const uint8_t payload[1] = { 0x80 }; // first symbol = 10 = 2

    int16_t block[16] = {0};

    // DC remains zero.
    // Only the N=3 high-frequency carrier is non-zero.
    block[15] = -3;
    block[11] = 1;
    block[14] = 2;

    p66::EmbedState state(1);

    assert(!p66::tryEmbedPayloadN3HighFrequency4x4(
        block,
        state,
        payload,
        8,
        1.0));

    // Payload must not be consumed.
    assert(state.payloadSymbolIndex == 0);
    assert(state.embeddedSymbols == 0);

    std::cout
        << "[PASS] P66 rejects 4x4 carrier with zero DC"
        << std::endl;

    return 0;
}
