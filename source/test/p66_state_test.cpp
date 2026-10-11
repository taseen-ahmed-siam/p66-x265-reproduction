#include <cassert>
#include <stdint.h>
#include <iostream>

#include "p66.h"

int main()
{
    p66::EmbedState entry(1);

    entry.payloadSymbolIndex = 7;
    entry.embeddedSymbols = 3;

    p66::EmbedState candidateA = entry;
    p66::EmbedState candidateB = entry;

    // Copies must begin from exactly the same RNG state.
    uint32_t aRandom = candidateA.rng.nextU32();
    uint32_t bRandom = candidateB.rng.nextU32();

    assert(aRandom == bRandom);

    // Consuming state in one candidate must not affect another candidate.
    candidateA.payloadSymbolIndex++;
    candidateA.embeddedSymbols++;

    assert(candidateA.payloadSymbolIndex == 8);
    assert(candidateA.embeddedSymbols == 4);

    assert(candidateB.payloadSymbolIndex == 7);
    assert(candidateB.embeddedSymbols == 3);

    // The original entry state must also remain unchanged.
    assert(entry.payloadSymbolIndex == 7);
    assert(entry.embeddedSymbols == 3);

    std::cout << "[PASS] P66 candidate state snapshot isolation" << std::endl;

    return 0;
}
