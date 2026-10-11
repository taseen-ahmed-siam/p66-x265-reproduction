#include <cassert>
#include <cstdint>
#include <iostream>
#include "p66.h"

int main()
{
    const uint8_t payload[1] = { 0x80 }; // first symbol 10 = 2

    // Paper-style non-all-zero 4x4 block.
    // DC is zero, but residual block is not all zero.
    int16_t block[16] = {0};

    block[15] = -3;
    block[11] = 1;
    block[14] = 2;

    p66::EmbedState state(1);

    assert(
        p66::tryEmbedPayloadN3HighFrequency4x4(
            block,
            state,
            payload,
            8,
            1.0)
    );

    assert(block[15] == -3);
    assert(block[11] == 1);
    assert(block[14] == 1);

    assert(state.payloadSymbolIndex == 1);
    assert(state.embeddedSymbols == 1);

    // All-zero TB must still be rejected.
    int16_t zero[16] = {0};
    p66::EmbedState zeroState(1);

    assert(
        !p66::tryEmbedPayloadN3HighFrequency4x4(
            zero,
            zeroState,
            payload,
            8,
            1.0)
    );

    std::cout
        << "[PASS] P66 paper non-all-zero 4x4 carrier rule"
        << std::endl;

    return 0;
}
