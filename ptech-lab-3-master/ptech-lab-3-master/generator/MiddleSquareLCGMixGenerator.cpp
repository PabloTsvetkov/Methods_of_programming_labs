#pragma once
#include <cstdint>

/**
 * MiddleSquare + LCG + bit mixing
 * https://en.wikipedia.org/wiki/Middle-square_method
 * https://en.wikipedia.org/wiki/Linear_congruential_generator
 */
class MiddleSquareLCGMixGenerator {
    uint32_t value;

public:
    explicit MiddleSquareLCGMixGenerator(const uint32_t seed) {
        value = seed;
        if (value == 0) {
            // 01010101...
            value = 0x55555555u;
        }

        // warm-up
        for (int i = 0; i < 10; ++i) {
            const uint64_t sq = static_cast<uint64_t>(value) * value;
            value = static_cast<uint32_t>(sq >> 16) ^ static_cast<uint32_t>(sq >> 32);
            value ^= 0x5A5A5A5Au;
            value = value * 25214903917u + 11;
        }
    }

    uint32_t generate() {
        // Middle-square method
        const uint64_t sq = static_cast<uint64_t>(value) * value;

        // mix the middle 32 bits of the square and the upper 32 bits to get most random bits
        value = static_cast<uint32_t>(sq >> 16) ^ static_cast<uint32_t>(sq >> 32);

        // LCG
        // linear congruential step Java's java.util.Random
        value = value * 25214903917u + 11;

        // bit mix (avalanche)
        uint32_t output = value;
        output ^= (output >> 14);
        output ^= (output << 9);
        output ^= (output >> 7);

        return output;
    }
};
