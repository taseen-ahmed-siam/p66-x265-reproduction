#include "p66.h"

#include <fstream>

namespace p66
{

int normalize7(int value)
{
    int r = value % 7;

    if (r < 0)
        r += 7;

    return r;
}


int map3(const int coeff[3])
{
    const int x1 = normalize7(coeff[0]);
    const int x2 = normalize7(coeff[1]);
    const int x3 = normalize7(coeff[2]);

    return (x1 + 2 * x2 + 3 * x3) % 7;
}


bool embed3(int coeff[3], int target)
{
    if (target < 0 || target > 6)
        return false;

    const int current = map3(coeff);

    if (current == target)
        return false;

    for (int i = 0; i < 3; i++)
    {
        /*
         * Positive neighbour
         */
        coeff[i] += 1;

        if (map3(coeff) == target)
            return true;

        coeff[i] -= 1;


        /*
         * Negative neighbour
         */
        coeff[i] -= 1;

        if (map3(coeff) == target)
            return true;

        coeff[i] += 1;
    }

    return false;
}


int extract3(const int coeff[3])
{
    return map3(coeff);
}



bool isHighFrequency4x4(int index)
{
    if (index < 0 || index >= 16)
        return false;

    const int row = index / 4;
    const int col = index % 4;

    /*
     * P66 Fig. 2 high-frequency triangular region:
     *
     * . . . X
     * . . X X
     * . X X X
     * X X X X
     */
    return (row + col) >= 3;
}



int highFrequencyIndex4x4(int scanPosition)
{
    /*
     * P66 Fig. 2 reconstructed scan order:
     *
     * Y3,3
     * Y2,3 -> Y3,2
     * Y1,3 -> Y2,2 -> Y3,1
     * Y0,3 -> Y1,2 -> Y2,1 -> Y3,0
     *
     * x265 row-major indices:
     * 15, 11, 14, 7, 10, 13, 3, 6, 9, 12
     */
    static const int scan[10] =
    {
        15,
        11, 14,
        7, 10, 13,
        3, 6, 9, 12
    };

    if (scanPosition < 0 || scanPosition >= 10)
        return -1;

    return scan[scanPosition];
}



void loadN3HighFrequency4x4(
    const int16_t block[16],
    int carrier[3])
{
    for (int i = 0; i < 3; i++)
    {
        const int index = highFrequencyIndex4x4(i);
        carrier[i] = block[index];
    }
}


void storeN3HighFrequency4x4(
    int16_t block[16],
    const int carrier[3])
{
    for (int i = 0; i < 3; i++)
    {
        const int index = highFrequencyIndex4x4(i);
        block[index] = (int16_t)carrier[i];
    }
}



bool embedPayloadN3HighFrequency4x4(
    int16_t block[16],
    int payload)
{
    /*
     * N = 3 uses 2 secret bits in the P66 worked example.
     * Therefore valid payload symbols are 0..3.
     */
    if (payload < 0 || payload > 3)
        return false;

    int carrier[3];

    loadN3HighFrequency4x4(block, carrier);

    /*
     * Already represents requested payload.
     * Embedding succeeds without coefficient modification.
     */
    if (map3(carrier) == payload)
        return true;

    if (!embed3(carrier, payload))
        return false;

    storeN3HighFrequency4x4(block, carrier);

    return true;
}


int extractPayloadN3HighFrequency4x4(
    const int16_t block[16])
{
    int carrier[3];

    loadN3HighFrequency4x4(block, carrier);

    return extract3(carrier);
}



bool hasNonZeroCoefficient4x4(
    const int16_t block[16])
{
    for (int i = 0; i < 16; i++)
    {
        if (block[i] != 0)
            return true;
    }

    return false;
}

bool hasNonZeroDC4x4(
    const int16_t block[16])
{
    return block[0] != 0;
}

bool payloadSymbol2Bit(
    const uint8_t* data,
    uint64_t payloadBitCount,
    uint64_t symbolIndex,
    int& symbol)
{
    if (!data)
        return false;

    if (symbolIndex > (UINT64_MAX / 2))
        return false;

    const uint64_t bitOffset = symbolIndex * 2;

    if (bitOffset > payloadBitCount ||
        payloadBitCount - bitOffset < 2)
        return false;

    const uint64_t byteIndex = bitOffset >> 3;
    const uint32_t bitInByte = (uint32_t)(bitOffset & 7);
    const uint32_t shift = 6 - bitInByte;

    symbol = (data[byteIndex] >> shift) & 0x03;

    return true;
}

bool loadPayloadFile(
    const char* path,
    std::vector<uint8_t>& payload)
{
    payload.clear();

    if (!path || !path[0])
        return false;

    std::ifstream file(path, std::ios::binary | std::ios::ate);

    if (!file)
        return false;

    const std::streamoff size = file.tellg();

    if (size < 0)
        return false;

    file.seekg(0, std::ios::beg);

    payload.resize((size_t)size);

    if (size > 0 &&
        !file.read(reinterpret_cast<char*>(&payload[0]),
                   (std::streamsize)size))
    {
        payload.clear();
        return false;
    }

    return true;
}



/* =========================================================
 * Deterministic P66 reproduction RNG
 * ========================================================= */

Rng::Rng(uint32_t seed)
{
    reset(seed);
}


void Rng::reset(uint32_t seed)
{
    /*
     * xorshift32 cannot use zero state.
     * P66 experiment uses seed = 1.
     */
    if (seed == 0)
        seed = 1;

    m_state = seed;
}


uint32_t Rng::nextU32()
{
    /*
     * xorshift32
     *
     * Chosen only as a deterministic reproduction RNG.
     * The P66 paper does not report its exact PRNG.
     */
    uint32_t x = m_state;

    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;

    m_state = x;

    return x;
}


double Rng::next01()
{
    /*
     * Convert uint32 into [0, 1).
     */
    return static_cast<double>(nextU32()) / 4294967296.0;
}


bool Rng::select(double epsilon)
{
    if (epsilon <= 0.0)
        return false;

    if (epsilon >= 1.0)
        return true;

    const double rho = next01();

    return rho < epsilon;
}



bool hasNonZeroUnmodifiedN3Coefficient4x4(
    const int16_t block[16])
{
    if (!block)
        return false;

    /*
     * N=3 modifies only indexes 15, 11 and 14.
     * A non-zero coefficient anywhere else cannot be changed
     * by embedding and therefore guarantees CBF stays non-zero.
     */
    for (int i = 0; i < 16; ++i)
    {
        if (i == 15 || i == 11 || i == 14)
            continue;

        if (block[i] != 0)
            return true;
    }

    return false;
}


bool tryEmbedPayloadN3HighFrequency4x4(
    int16_t block[16],
    EmbedState& state,
    const uint8_t* payload,
    uint64_t payloadBitCount,
    double epsilon)
{
    if (!block || !payload)
        return false;

    int symbol = -1;

    // No more complete 2-bit symbols available.
    if (!payloadSymbol2Bit(
            payload,
            payloadBitCount,
            state.payloadSymbolIndex,
            symbol))
        return false;

    // Paper: each eligible 4x4 TB corresponds to rho.
    if (!state.rng.select(epsilon))
        return false;

    if (!hasNonZeroCoefficient4x4(block))
        return false;

    if (!embedPayloadN3HighFrequency4x4(block, symbol))
        return false;

    state.payloadSymbolIndex++;
    state.embeddedSymbols++;

    return true;
}

}
