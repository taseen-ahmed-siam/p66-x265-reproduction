#include <cassert>
#include <iostream>
#include "p66.h"

int main()
{
    int16_t dcNonZero[16] = {0};
    dcNonZero[0] = 2;

    int16_t onlyHighFrequencyNonZero[16] = {0};
    onlyHighFrequencyNonZero[15] = 3;

    int16_t allZero[16] = {0};

    assert(p66::hasNonZeroDC4x4(dcNonZero));
    assert(!p66::hasNonZeroDC4x4(onlyHighFrequencyNonZero));
    assert(!p66::hasNonZeroDC4x4(allZero));

    std::cout << "[PASS] P66 4x4 DC non-zero carrier constraint" << std::endl;
    return 0;
}
