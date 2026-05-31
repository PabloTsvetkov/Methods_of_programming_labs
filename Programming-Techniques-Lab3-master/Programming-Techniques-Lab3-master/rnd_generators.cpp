/**
 * @file rnd_generators.cpp
 * @brief Реализация генераторов псевдослучайных чисел
 */

#include "rnd_generators.h"
#include <algorithm>
#include <cstdint>


// XORSHIFT-128

XORShift128::XORShift128(unsigned int seed) {
    x = seed;
    y = 69'228'1337;
    z = 228'69'1337;
    w = 1337'228'69;
}

unsigned int XORShift128::next() {
    unsigned int t = x ^ (x << 11);
    x = y;
    y = z;
    z = w;
    w = w ^ (w >> 19) ^ t ^ (t >> 8);
    return w;
}

double XORShift128::nextDouble() {
    return next() / (double)UINT32_MAX;
}

int XORShift128::nextInt(int min, int max) {
    return min + (next() % (max - min + 1));
}

// МУЛЬТИПЛИКАТИВНЫЙ LCG

MultiplicativeLCG::MultiplicativeLCG(unsigned long long seed) : state(seed) {}

unsigned long long MultiplicativeLCG::next() {
    state = state * A;
    return state;
}

double MultiplicativeLCG::nextDouble() {
    return next() / (double)UINT64_MAX;
}

int MultiplicativeLCG::nextInt(int min, int max) {
    return min + (next() % (max - min + 1));
}

// ГЕНЕРАТОР ФИБОНАЧЧИ С ЗАПАЗДЫВАНИЕМ

void LaggedFibonacci::initialize(unsigned int seed) {
    buffer.resize(std::max(lag1, lag2) + 1);
    
    unsigned long long temp = seed;
    for (size_t i = 0; i < buffer.size(); i++) {
        temp = temp * 6364136223846793005ULL + 1;
        buffer[i] = (unsigned int)(temp >> 32);
    }
}

LaggedFibonacci::LaggedFibonacci(unsigned int seed, int l1, int l2) 
    : lag1(l1), lag2(l2), index(0) {
    initialize(seed);
}

unsigned int LaggedFibonacci::next() {
    size_t idx1 = (index + buffer.size() - lag1) % buffer.size();
    size_t idx2 = (index + buffer.size() - lag2) % buffer.size();
    
    unsigned int result = buffer[idx1] + buffer[idx2];
    buffer[index] = result;
    index = (index + 1) % buffer.size();
    return result;
}

double LaggedFibonacci::nextDouble() {
    return next() / (double)UINT32_MAX;
}

int LaggedFibonacci::nextInt(int min, int max) {
    return min + (next() % (max - min + 1));
}

// MERSENNE TWISTER

MersenneTwister::MersenneTwister(unsigned int seed) : index(312) {
    state[0] = seed;
    for (int i = 1; i < 312; i++) {
        state[i] = 6364136223846793005ULL * (state[i-1] ^ (state[i-1] >> 62)) + i;
    }
}

void MersenneTwister::twist() {
    for (int i = 0; i < 312; i++) {
        unsigned long long x = (state[i] & 0xFFFFFFFF80000000ULL) | (state[(i+1) % 312] & 0x7FFFFFFFULL);
        unsigned long long xA = x >> 1;
        if (x & 1) xA ^= 0xB5026F5AA96619E9ULL;
        state[i] = state[(i + 156) % 312] ^ xA;
    }
    index = 0;
}

unsigned long long MersenneTwister::next() {
    if (index >= 312) twist();
    
    unsigned long long y = state[index++];
    y ^= (y >> 29) & 0x5555555555555555ULL;
    y ^= (y << 17) & 0x71D67FFFEDA60000ULL;
    y ^= (y << 37) & 0xFFF7EEE000000000ULL;
    y ^= (y >> 43);
    
    return y;
}

double MersenneTwister::nextDouble() {
    return next() / (double)UINT64_MAX;
}

int MersenneTwister::nextInt(int min, int max) {
    return min + (next() % (max - min + 1));
}