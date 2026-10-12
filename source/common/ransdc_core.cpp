#include "ransdc_core.h"

#include <limits.h>
#include <vector>

namespace ransdc
{

namespace
{

static const uint64_t MASK64 = UINT64_MAX;
static const uint64_t REJECTION_LIMIT = UINT64_MAX - 1ULL;

static inline uint64_t rotl64(uint64_t value, unsigned shift)
{
    return (value << shift) | (value >> (64 - shift));
}

static inline uint64_t load64le(const uint8_t* p)
{
    return ((uint64_t)p[0]) |
           ((uint64_t)p[1] << 8) |
           ((uint64_t)p[2] << 16) |
           ((uint64_t)p[3] << 24) |
           ((uint64_t)p[4] << 32) |
           ((uint64_t)p[5] << 40) |
           ((uint64_t)p[6] << 48) |
           ((uint64_t)p[7] << 56);
}

static inline void sipRound(uint64_t& v0, uint64_t& v1, uint64_t& v2, uint64_t& v3)
{
    v0 = (v0 + v1) & MASK64;
    v1 = rotl64(v1, 13);
    v1 ^= v0;
    v0 = rotl64(v0, 32);

    v2 = (v2 + v3) & MASK64;
    v3 = rotl64(v3, 16);
    v3 ^= v2;

    v0 = (v0 + v3) & MASK64;
    v3 = rotl64(v3, 21);
    v3 ^= v0;

    v2 = (v2 + v1) & MASK64;
    v1 = rotl64(v1, 17);
    v1 ^= v2;
    v2 = rotl64(v2, 32);
}

static inline void append64le(std::vector<uint8_t>& out, uint64_t value)
{
    for (unsigned i = 0; i < 8; ++i)
        out.push_back((uint8_t)(value >> (8 * i)));
}

static inline void append32le(std::vector<uint8_t>& out, uint32_t value)
{
    for (unsigned i = 0; i < 4; ++i)
        out.push_back((uint8_t)(value >> (8 * i)));
}

} // namespace

uint64_t siphash24(const uint8_t key[16], const uint8_t* message, size_t length)
{
    const uint64_t k0 = load64le(key);
    const uint64_t k1 = load64le(key + 8);

    uint64_t v0 = 0x736f6d6570736575ULL ^ k0;
    uint64_t v1 = 0x646f72616e646f6dULL ^ k1;
    uint64_t v2 = 0x6c7967656e657261ULL ^ k0;
    uint64_t v3 = 0x7465646279746573ULL ^ k1;

    const size_t end = length - (length % 8);
    for (size_t offset = 0; offset < end; offset += 8)
    {
        const uint64_t m = load64le(message + offset);
        v3 ^= m;
        sipRound(v0, v1, v2, v3);
        sipRound(v0, v1, v2, v3);
        v0 ^= m;
    }

    uint64_t b = ((uint64_t)(length & 0xFF)) << 56;
    for (size_t i = 0; i < length - end; ++i)
        b |= ((uint64_t)message[end + i]) << (8 * i);

    v3 ^= b;
    sipRound(v0, v1, v2, v3);
    sipRound(v0, v1, v2, v3);
    v0 ^= b;

    v2 ^= 0xFF;
    for (unsigned i = 0; i < 4; ++i)
        sipRound(v0, v1, v2, v3);

    return v0 ^ v1 ^ v2 ^ v3;
}

uint8_t mask7(
    const uint8_t key[16],
    uint64_t index,
    const uint8_t* domain,
    size_t domainLength)
{
    uint32_t retry = 0;

    for (;;)
    {
        std::vector<uint8_t> message;
        message.reserve(domainLength + 12);
        message.insert(message.end(), domain, domain + domainLength);
        append64le(message, index);
        append32le(message, retry);

        const uint64_t value = siphash24(key, message.data(), message.size());
        if (value < REJECTION_LIMIT)
            return (uint8_t)(value % 7);

        ++retry;
    }
}

SymbolDelta symbolDelta(uint8_t symbol)
{
    switch (symbol)
    {
    case 0: return SymbolDelta{-1, 0};
    case 1: return SymbolDelta{0, 1};
    case 2: return SymbolDelta{1, 1};
    case 3: return SymbolDelta{2, 1};
    case 4: return SymbolDelta{2, -1};
    case 5: return SymbolDelta{1, -1};
    case 6: return SymbolDelta{0, -1};
    default: return SymbolDelta{-1, 0};
    }
}

uint8_t extractSymbolN3(const int32_t coeffs[3])
{
    int64_t value =
        (int64_t)coeffs[0] +
        2 * (int64_t)coeffs[1] +
        3 * (int64_t)coeffs[2];

    int64_t reduced = value % 7;
    if (reduced < 0)
        reduced += 7;
    return (uint8_t)reduced;
}

bool embedSymbolN3(int32_t coeffs[3], uint8_t target)
{
    if (!coeffs || target > 6)
        return false;

    const uint8_t current = extractSymbolN3(coeffs);
    const uint8_t delta = (uint8_t)((target + 7 - current) % 7);
    const SymbolDelta change = symbolDelta(delta);

    if (change.coeffIndex < 0)
        return true;

    coeffs[(unsigned)change.coeffIndex] += change.step;
    return true;
}

} // namespace ransdc
