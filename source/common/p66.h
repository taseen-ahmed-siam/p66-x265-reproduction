#ifndef X265_P66_H
#define X265_P66_H

#include <stdint.h>
#include <vector>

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

bool hasNonZeroDC4x4(
    const int16_t block[16]);

bool payloadSymbol2Bit(
    const uint8_t* data,
    uint64_t payloadBitCount,
    uint64_t symbolIndex,
    int& symbol);

bool loadPayloadFile(
    const char* path,
    std::vector<uint8_t>& payload);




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


struct EmbedState
{
    Rng rng;
    uint64_t payloadSymbolIndex;
    uint64_t embeddedSymbols;

    explicit EmbedState(uint32_t seed = 1)
        : rng(seed),
          payloadSymbolIndex(0),
          embeddedSymbols(0)
    {
    }
};

bool tryEmbedPayloadN3HighFrequency4x4(
    int16_t block[16],
    EmbedState& state,
    const uint8_t* payload,
    uint64_t payloadBitCount,
    double epsilon);



bool hasNonZeroUnmodifiedN3Coefficient4x4(
    const int16_t block[16]);

}

#endif
