#include <cassert>
#include <cstdint>
#include <iostream>
#include "p66.h"

static void makePaperBlock(int16_t block[16])
{
    for (int i = 0; i < 16; i++)
        block[i] = 0;

    // Keep block non-zero independently of HF modification
    block[0] = 1;

    // Fig.2 reconstructed N=3 carrier order:
    // indexes 15, 11, 14
    block[15] = -3;
    block[11] = 1;
    block[14] = 2;
}

int main()
{
    // MSB-first:
    // 10 | 00 | 00 | 00
    const uint8_t payload[1] = { 0x80 };

    p66::EmbedState state(1);

    // --------------------------------------------------
    // 1. First rho(seed=1) < 0.6, so this block selected.
    // Payload symbol "10" = decimal 2.
    // Paper example: [-3,1,2] -> [-3,1,1]
    // --------------------------------------------------
    int16_t block1[16];
    makePaperBlock(block1);

    assert(p66::tryEmbedPayloadN3HighFrequency4x4(
        block1,
        state,
        payload,
        8,
        0.6));

    assert(block1[15] == -3);
    assert(block1[11] == 1);
    assert(block1[14] == 1);

    assert(state.payloadSymbolIndex == 1);
    assert(state.embeddedSymbols == 1);


    // --------------------------------------------------
    // 2. Second rho(seed=1) is also < 0.6.
    // Next payload symbol is "00".
    // Successful carrier must consume exactly one symbol.
    // --------------------------------------------------
    int16_t block2[16];
    makePaperBlock(block2);

    assert(p66::tryEmbedPayloadN3HighFrequency4x4(
        block2,
        state,
        payload,
        8,
        0.6));

    assert(state.payloadSymbolIndex == 2);
    assert(state.embeddedSymbols == 2);


    // --------------------------------------------------
    // 3. Third rho(seed=1) is > 0.6.
    // Therefore block must be skipped and payload cursor
    // must NOT advance.
    // --------------------------------------------------
    int16_t block3[16];
    makePaperBlock(block3);

    assert(!p66::tryEmbedPayloadN3HighFrequency4x4(
        block3,
        state,
        payload,
        8,
        0.6));

    assert(state.payloadSymbolIndex == 2);
    assert(state.embeddedSymbols == 2);


    std::cout
        << "[PASS] P66 RNG + payload + 4x4 embedding decision"
        << std::endl;

    return 0;
}
