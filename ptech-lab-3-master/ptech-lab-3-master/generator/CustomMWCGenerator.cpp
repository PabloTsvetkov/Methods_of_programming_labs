#pragma once
#include <cstdint>

/**
 * Multiply-With-Carry + bit mixing
 * https://en.wikipedia.org/wiki/Multiply-with-carry
 */
class CustomMWCGenerator {
    uint32_t state;
    uint32_t carry;

    const uint32_t MULT = 0x9E3779B9u; // golden ratio * 2^32

public:
    explicit CustomMWCGenerator(const uint32_t seed) {
        state = seed;
        carry = (seed >> 16) ^ 0x87654321u;
        if (state == 0) {
            state = 1;
        }
    }

    uint32_t generate() {
        const uint64_t temp = static_cast<uint64_t>(state) * MULT + carry;

        // [64 bit] -> [carry = 32 bit][state = 32 bit]
        state = static_cast<uint32_t>(temp);
        carry = static_cast<uint32_t>(temp >> 32);

        // bit mix
        uint32_t output = state;
        output ^= (output >> 11);
        output ^= (output << 7);

        return output;
    }
};
