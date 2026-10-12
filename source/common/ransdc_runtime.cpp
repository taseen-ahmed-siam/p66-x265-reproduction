#include "ransdc_runtime.h"

#include <fstream>
#include <iterator>
#include <string.h>
#include <vector>

namespace ransdc
{

namespace
{

static uint16_t load16le(const uint8_t* p)
{
    return (uint16_t)p[0] | ((uint16_t)p[1] << 8);
}

static uint32_t load32le(const uint8_t* p)
{
    return (uint32_t)p[0] |
           ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) |
           ((uint32_t)p[3] << 24);
}

static bool readFile(const char* path, std::vector<uint8_t>& out)
{
    if (!path || !path[0])
        return false;

    std::ifstream file(path, std::ios::binary);
    if (!file)
        return false;

    out.assign(
        std::istreambuf_iterator<char>(file),
        std::istreambuf_iterator<char>());
    return file.good() || file.eof();
}

static bool validSymbols(const std::vector<uint8_t>& data, size_t begin)
{
    for (size_t i = begin; i < data.size(); ++i)
        if (data[i] > 6)
            return false;
    return true;
}

} // namespace

RuntimeState::RuntimeState()
    : selectionProfile(0)
    , lambdaQ(0)
{
    memset(bootKey, 0, sizeof(bootKey));
    memset(selKey, 0, sizeof(selKey));
    memset(sessionNonce, 0, sizeof(sessionNonce));
}

bool loadRuntimeFiles(
    const char* packagePath,
    const char* keyPath,
    RuntimeState& state,
    const char*& error)
{
    error = 0;
    std::vector<uint8_t> package;
    std::vector<uint8_t> key;

    if (!readFile(packagePath, package))
    {
        error = "unable to read RANP package";
        return false;
    }
    if (package.size() < 16)
    {
        error = "truncated RANP package";
        return false;
    }
    if (memcmp(&package[0], "RANP", 4))
    {
        error = "invalid RANP magic";
        return false;
    }
    if (package[4] != 1)
    {
        error = "unsupported RANP version";
        return false;
    }
    if (package[5] > 2)
    {
        error = "unsupported RANP selection profile";
        return false;
    }
    if (package[7] != 0 || load16le(&package[14]) != 0)
    {
        error = "RANP reserved fields must be zero";
        return false;
    }

    const uint32_t bodyCount = load32le(&package[8]);
    const uint16_t bootCount = load16le(&package[12]);
    if (bootCount != 140)
    {
        error = "invalid RANP bootstrap symbol count";
        return false;
    }

    const size_t expected = 16u + (size_t)bootCount + (size_t)bodyCount;
    if (package.size() != expected)
    {
        error = "RANP length/count mismatch";
        return false;
    }
    if (!validSymbols(package, 16))
    {
        error = "invalid RANP symbol";
        return false;
    }

    if (!readFile(keyPath, key))
    {
        error = "unable to read RKEY file";
        return false;
    }
    if (key.size() != 52)
    {
        error = "RKEY file must be exactly 52 bytes";
        return false;
    }
    if (memcmp(&key[0], "RKEY", 4))
    {
        error = "invalid RKEY magic";
        return false;
    }
    if (key[4] != 1)
    {
        error = "unsupported RKEY version";
        return false;
    }
    if (key[5] || key[6] || key[7])
    {
        error = "RKEY reserved bytes must be zero";
        return false;
    }

    state.selectionProfile = package[5];
    state.lambdaQ = package[6];
    state.bootstrapSymbols.assign(package.begin() + 16, package.begin() + 16 + bootCount);
    state.bodySymbols.assign(package.begin() + 16 + bootCount, package.end());
    memcpy(state.bootKey, &key[8], 16);
    memcpy(state.selKey, &key[24], 16);
    memcpy(state.sessionNonce, &key[40], 12);
    return true;
}

} // namespace ransdc
