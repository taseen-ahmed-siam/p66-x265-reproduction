#include <cassert>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <vector>

#include "p66.h"

int main()
{
    const char* path = "/tmp/p66_payload_test.bin";

    {
        FILE* fp = fopen(path, "wb");
        assert(fp);

        const uint8_t expected[] = {0x9C, 0x60, 0xA5};
        assert(fwrite(expected, 1, sizeof(expected), fp) == sizeof(expected));

        fclose(fp);
    }

    std::vector<uint8_t> payload;

    assert(p66::loadPayloadFile(path, payload));
    assert(payload.size() == 3);
    assert(payload[0] == 0x9C);
    assert(payload[1] == 0x60);
    assert(payload[2] == 0xA5);

    payload.clear();

    assert(!p66::loadPayloadFile(
        "/tmp/p66_file_that_does_not_exist.bin",
        payload));

    assert(payload.empty());

    remove(path);

    std::cout << "[PASS] P66 binary payload file loader" << std::endl;
    return 0;
}
