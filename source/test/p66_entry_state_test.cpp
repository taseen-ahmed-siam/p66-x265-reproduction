#include <cassert>
#include <iostream>
#include "p66.h"

int main()
{
    p66::EmbedState committed(1);
    committed.payloadSymbolIndex = 10;
    committed.embeddedSymbols = 4;

    // Parent CU entry snapshot
    p66::EmbedState entry = committed;

    // Simulate split candidate consuming state
    p66::EmbedState split = entry;
    split.payloadSymbolIndex += 3;
    split.embeddedSymbols += 3;

    // Simulate a non-split candidate starting again from SAME entry
    p66::EmbedState nonSplit = entry;

    assert(nonSplit.payloadSymbolIndex == 10);
    assert(nonSplit.embeddedSymbols == 4);

    // If non-split wins, committed state must become only its end state
    nonSplit.payloadSymbolIndex += 1;
    nonSplit.embeddedSymbols += 1;

    committed = nonSplit;

    assert(committed.payloadSymbolIndex == 11);
    assert(committed.embeddedSymbols == 5);

    std::cout << "[PASS] P66 CU entry rollback and winner commit" << std::endl;
    return 0;
}
