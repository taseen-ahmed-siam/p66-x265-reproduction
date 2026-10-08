#include <cassert>
#include <iostream>

#include "p66.h"

int main()
{
    const int highFreq[] =
    {
        3,
        6, 7,
        9, 10, 11,
        12, 13, 14, 15
    };

    for (unsigned int i = 0;
         i < sizeof(highFreq) / sizeof(highFreq[0]);
         i++)
    {
        assert(p66::isHighFrequency4x4(highFreq[i]));
    }

    const int lowFreq[] =
    {
        0, 1, 2,
        4, 5,
        8
    };

    for (unsigned int i = 0;
         i < sizeof(lowFreq) / sizeof(lowFreq[0]);
         i++)
    {
        assert(!p66::isHighFrequency4x4(lowFreq[i]));
    }

    assert(!p66::isHighFrequency4x4(-1));
    assert(!p66::isHighFrequency4x4(16));

    std::cout
        << "[PASS] P66 4x4 high-frequency region"
        << std::endl;


    /*
     * Fig. 2 reconstructed scan order.
     */
    const int expectedScan[10] =
    {
        15,
        11, 14,
        7, 10, 13,
        3, 6, 9, 12
    };

    for (int i = 0; i < 10; i++)
    {
        assert(p66::highFrequencyIndex4x4(i) == expectedScan[i]);
    }

    assert(p66::highFrequencyIndex4x4(-1) == -1);
    assert(p66::highFrequencyIndex4x4(10) == -1);

    /*
     * N = 3 uses first three HF scan positions.
     */
    assert(p66::highFrequencyIndex4x4(0) == 15);
    assert(p66::highFrequencyIndex4x4(1) == 11);
    assert(p66::highFrequencyIndex4x4(2) == 14);

    std::cout
        << "[PASS] P66 N=3 high-frequency scan order"
        << std::endl;

    return 0;
}
