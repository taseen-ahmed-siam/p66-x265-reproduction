#ifndef X265_RANSDC_RUNTIME_H
#define X265_RANSDC_RUNTIME_H

#include <stddef.h>
#include <stdint.h>
#include <vector>
#include <cmath>
#include <limits>
#include "ransdc_core.h"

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

template<typename CoeffT>
bool tryEmbed(
    CoeffT* coeff16,
    EmbedState& state,
    const RuntimeState& runtime,
    uint8_t sliceType)
{
    if (!coeff16)
        return false;

    static const unsigned carrierPos[3] = { 15, 11, 14 };

    uint64_t energy = 0;
    uint32_t nonzero = 0;
    for (unsigned i = 0; i < 16; ++i)
    {
        if (i == carrierPos[0] || i == carrierPos[1] || i == carrierPos[2])
            continue;

        int64_t value = (int64_t)coeff16[i];
        if (value)
            ++nonzero;
        energy += (uint64_t)(value < 0 ? -value : value);
    }

    if (!nonzero)
        return false;

    const bool bootstrap =
        state.bootstrapCursor < (uint32_t)runtime.bootstrapSymbols.size();

    uint8_t target = 0;
    bool selected = true;

    if (bootstrap)
    {
        target = runtime.bootstrapSymbols[state.bootstrapCursor];
    }
    else
    {
        if (state.bodyCursor >= (uint32_t)runtime.bodySymbols.size())
            return false;

        if (runtime.selectionProfile != 0)
        {
            const double ct = 1.0 / (1.0 + std::log(1.0 + (double)energy));
            const double cs = 1.0 / (1.0 + (double)nonzero);
            const double cf = sliceType == 0 ? 1.0 : (sliceType == 1 ? 0.5 : 0.0);

            double score;
            if (runtime.selectionProfile == 1)
                score = 0.5 * ct + 0.5 * cs;
            else
                score = 0.4 * ct + 0.4 * cs + 0.2 * cf;

            const double lambda = (double)runtime.lambdaQ / 64.0;
            double probability = lambda * std::exp(-score);
            if (probability > 1.0)
                probability = 1.0;
            if (probability < 0.0)
                probability = 0.0;

            uint8_t message[11] = { 'S', 'E', 'L', 0, 0, 0, 0, 0, 0, 0, 0 };
            uint64_t index = state.carrierIndex;
            for (unsigned i = 0; i < 8; ++i)
                message[3 + i] = (uint8_t)(index >> (8 * i));

            const uint64_t word = siphash24(runtime.selKey, message, sizeof(message));
            const long double denom = 18446744073709551616.0L;
            const double u = (double)((long double)word / denom);
            selected = u < probability;
        }

        if (selected)
            target = runtime.bodySymbols[state.bodyCursor];
    }

    ++state.carrierIndex;

    if (!selected)
        return false;

    int32_t carriers[3] =
    {
        (int32_t)coeff16[carrierPos[0]],
        (int32_t)coeff16[carrierPos[1]],
        (int32_t)coeff16[carrierPos[2]]
    };

    if (!embedSymbolN3(carriers, target))
        return false;

    for (unsigned i = 0; i < 3; ++i)
    {
        if (carriers[i] < (int64_t)std::numeric_limits<CoeffT>::min() ||
            carriers[i] > (int64_t)std::numeric_limits<CoeffT>::max())
            return false;
    }

    for (unsigned i = 0; i < 3; ++i)
        coeff16[carrierPos[i]] = (CoeffT)carriers[i];

    if (bootstrap)
        ++state.bootstrapCursor;
    else
        ++state.bodyCursor;

    return true;
}

} // namespace ransdc

#endif // X265_RANSDC_RUNTIME_H
