#include <cassert>
#include <cstdlib>
#include <iostream>

#include "p66.h"

int main()
{
    /*
     * =====================================================
     * TEST 1: P66 paper N=3 mapping example
     * =====================================================
     */

    int coeff[3] = {-3, 1, 2};

    assert(p66::map3(coeff) == 5);

    bool changed = p66::embed3(coeff, 2);

    assert(changed == true);

    assert(coeff[0] == -3);
    assert(coeff[1] == 1);
    assert(coeff[2] == 1);

    assert(p66::extract3(coeff) == 2);

    int original[3] = {-3, 1, 2};

    int changedCount = 0;

    for (int i = 0; i < 3; i++)
    {
        int diff = coeff[i] - original[i];

        if (diff != 0)
        {
            changedCount++;
            assert(std::abs(diff) == 1);
        }
    }

    assert(changedCount <= 1);

    std::cout << "[PASS] P66 paper mapping example" << std::endl;


    /*
     * =====================================================
     * TEST 2: Deterministic RNG
     * =====================================================
     */

    p66::Rng rng1(1);
    p66::Rng rng2(1);

    for (int i = 0; i < 100; i++)
    {
        assert(rng1.nextU32() == rng2.nextU32());
    }

    std::cout << "[PASS] P66 RNG deterministic with seed 1" << std::endl;


    /*
     * =====================================================
     * TEST 3: RNG reset
     * =====================================================
     */

    p66::Rng rng3(1);

    unsigned int first = rng3.nextU32();

    rng3.reset(1);

    assert(rng3.nextU32() == first);

    std::cout << "[PASS] P66 RNG reset" << std::endl;


    /*
     * =====================================================
     * TEST 4: epsilon selection is deterministic
     * =====================================================
     */

    p66::Rng selectA(1);
    p66::Rng selectB(1);

    for (int i = 0; i < 100; i++)
    {
        bool a = selectA.select(0.6);
        bool b = selectB.select(0.6);

        assert(a == b);
    }

    std::cout << "[PASS] P66 epsilon selection deterministic" << std::endl;

    return 0;
}
