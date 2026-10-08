#include <cassert>
#include <stdint.h>
#include <iostream>

#include "p66.h"

int main()
{
    int16_t block[16];

    for (int i = 0; i < 16; i++)
        block[i] = (int16_t)(100 + i);

    int carrier[3] = {0, 0, 0};

    /*
     * N=3 reconstructed HF positions:
     * index 15, 11, 14
     */
    p66::loadN3HighFrequency4x4(block, carrier);

    assert(carrier[0] == 115);
    assert(carrier[1] == 111);
    assert(carrier[2] == 114);

    /*
     * Simulate one-coefficient P66 modification.
     */
    carrier[1] -= 1;

    p66::storeN3HighFrequency4x4(block, carrier);

    assert(block[15] == 115);
    assert(block[11] == 110);
    assert(block[14] == 114);

    /*
     * Unselected coefficient must remain untouched.
     */
    assert(block[0] == 100);
    assert(block[3] == 103);
    assert(block[10] == 110);
    assert(block[12] == 112);

    std::cout
        << "[PASS] P66 N=3 carrier load/store"
        << std::endl;

    return 0;
}
