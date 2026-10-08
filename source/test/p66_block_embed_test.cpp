#include <cassert>
#include <stdint.h>
#include <iostream>

#include "p66.h"

int main()
{
    /*
     * P66 paper example placed into our N=3 HF positions:
     *
     * carrier[0] = block[15] = -3
     * carrier[1] = block[11] =  1
     * carrier[2] = block[14] =  2
     *
     * secret bits "10" => decimal 2
     */

    int16_t block[16] = {0};

    block[15] = -3;
    block[11] = 1;
    block[14] = 2;

    bool ok = p66::embedPayloadN3HighFrequency4x4(block, 2);

    assert(ok);

    /*
     * Paper example should become:
     * [-3, 1, 1]
     */
    assert(block[15] == -3);
    assert(block[11] == 1);
    assert(block[14] == 1);

    assert(p66::extractPayloadN3HighFrequency4x4(block) == 2);

    std::cout
        << "[PASS] P66 2-bit payload block embedding"
        << std::endl;


    /*
     * Payload is 2 bits in our N=3 reproduction,
     * therefore only decimal values 0..3 are valid.
     */
    int16_t invalidBlock[16] = {0};

    invalidBlock[15] = -3;
    invalidBlock[11] = 1;
    invalidBlock[14] = 2;

    assert(!p66::embedPayloadN3HighFrequency4x4(
        invalidBlock, 4));

    /*
     * Invalid payload must not modify coefficients.
     */
    assert(invalidBlock[15] == -3);
    assert(invalidBlock[11] == 1);
    assert(invalidBlock[14] == 2);

    std::cout
        << "[PASS] P66 rejects payload values outside 2 bits"
        << std::endl;

    return 0;
}
