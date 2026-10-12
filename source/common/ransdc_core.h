#ifndef X265_RANSDC_CORE_H
#define X265_RANSDC_CORE_H

#include <stddef.h>
#include <stdint.h>

namespace ransdc
{

struct SymbolDelta
{
    int8_t coeffIndex;
    int8_t step;
};

struct EmbedState
{
    uint64_t carrierIndex;
    uint32_t bootstrapCursor;
    uint32_t bodyCursor;

    EmbedState()
        : carrierIndex(0)
        , bootstrapCursor(0)
        , bodyCursor(0)
    {}
};

uint64_t siphash24(const uint8_t key[16], const uint8_t* message, size_t length);

uint8_t mask7(
    const uint8_t key[16],
    uint64_t index,
    const uint8_t* domain,
    size_t domainLength);

SymbolDelta symbolDelta(uint8_t symbol);
uint8_t extractSymbolN3(const int32_t coeffs[3]);
bool embedSymbolN3(int32_t coeffs[3], uint8_t target);

} // namespace ransdc

#endif // X265_RANSDC_CORE_H
