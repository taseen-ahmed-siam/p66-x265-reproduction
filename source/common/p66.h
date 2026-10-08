#ifndef X265_P66_H
#define X265_P66_H

#include <stdint.h>

namespace p66
{

int normalize7(int value);

int map3(const int coeff[3]);

bool embed3(int coeff[3], int target);

int extract3(const int coeff[3]);

bool isHighFrequency4x4(int index);

int highFrequencyIndex4x4(int scanPosition);

void loadN3HighFrequency4x4(
    const int16_t block[16],
    int carrier[3]);

void storeN3HighFrequency4x4(
    int16_t block[16],
    const int carrier[3]);

bool embedPayloadN3HighFrequency4x4(
    int16_t block[16],
    int payload);

int extractPayloadN3HighFrequency4x4(
    const int16_t block[16]);

bool hasNonZeroCoefficient4x4(
    const int16_t block[16]);


/*
 * Deterministic PRNG used by our P66 reproduction.
 *
 * NOTE:
 * The paper reports seed = 1 but does not specify
 * the exact random-number-generator algorithm.
 */
class Rng
{
public:

    explicit Rng(uint32_t seed = 1);

    void reset(uint32_t seed);

    uint32_t nextU32();

    double next01();

    bool select(double epsilon);

private:

    uint32_t m_state;
};

}

#endif
