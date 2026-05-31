#pragma once
#include <cstdint>

/**
 * Xorshift32 + rotation
 * https://en.wikipedia.org/wiki/Xorshift
 */
class RotatedXorshiftGenerator {
    uint32_t state;

public:
    explicit RotatedXorshiftGenerator(const uint32_t seed) {
        state = seed ? seed : 0x87654321u;
    }

    uint32_t generate() {
        uint32_t x = state;

        // xorshift
        x ^= x << 7;
        x ^= x >> 15;
        x ^= x << 13;

        // + rotation
        x = (x << 11) | (x >> (32 - 11));
        return state = x;
    }
};
