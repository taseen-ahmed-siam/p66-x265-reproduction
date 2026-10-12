#ifndef X265_RANSDC_RUNTIME_H
#define X265_RANSDC_RUNTIME_H

#include <stddef.h>
#include <stdint.h>
#include <vector>

namespace ransdc
{

struct RuntimeState
{
    uint8_t selectionProfile;
    uint8_t lambdaQ;
    uint8_t bootKey[16];
    uint8_t selKey[16];
    uint8_t sessionNonce[12];
    std::vector<uint8_t> bootstrapSymbols;
    std::vector<uint8_t> bodySymbols;

    RuntimeState();
};

bool loadRuntimeFiles(
    const char* packagePath,
    const char* keyPath,
    RuntimeState& state,
    const char*& error);

} // namespace ransdc

#endif // X265_RANSDC_RUNTIME_H
