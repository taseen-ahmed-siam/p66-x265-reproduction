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

uint64_t siphash24(const uint8_t key[16], const uint8_t* message, size_t length);

uint8_t mask7(
    const uint8_t key[16],
    uint64_t index,
    const uint8_t* domain,
    size_t domainLength);

SymbolDelta symbolDelta(uint8_t symbol);

} // namespace ransdc

#endif // X265_RANSDC_CORE_H
