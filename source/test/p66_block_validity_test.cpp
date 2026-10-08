#include <cassert>
#include <stdint.h>
#include <iostream>

#include "p66.h"

int main()
{
    /*
     * Case 1:
     * Entire 4x4 quantized coefficient block is zero.
     * P66 must skip this TB.
     */
    int16_t zeroBlock[16] = {0};

    assert(!p66::hasNonZeroCoefficient4x4(zeroBlock));

    std::cout
        << "[PASS] P66 rejects all-zero 4x4 TB"
        << std::endl;


    /*
     * Case 2:
     * A low-frequency coefficient is non-zero.
     * The complete TB is therefore non-zero.
     */
    int16_t lowNonZero[16] = {0};

    lowNonZero[0] = 5;

    assert(p66::hasNonZeroCoefficient4x4(lowNonZero));

    std::cout
        << "[PASS] P66 accepts non-zero 4x4 TB"
        << std::endl;


    /*
     * Case 3:
     * A selected high-frequency coefficient is non-zero.
     */
    int16_t highNonZero[16] = {0};

    highNonZero[15] = -2;

    assert(p66::hasNonZeroCoefficient4x4(highNonZero));

    std::cout
        << "[PASS] P66 detects HF non-zero coefficient"
        << std::endl;

    return 0;
}
