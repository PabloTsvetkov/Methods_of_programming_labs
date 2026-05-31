#pragma once

#include <cmath>
#include <cstdint>
#include <vector>

struct Stats {
    double mean;
    double stddev;
    double cv;
    double chi_square;
    bool uniform_pass;
};

inline Stats analyze_sample(const std::vector<uint32_t>& sample, int range = 5000) {
    int n = sample.size();
    double sum = 0.0, sum_sq = 0.0;

    for (uint32_t x : sample) {
        double val = x % range; // [0, range)
        sum += val;
        sum_sq += val * val;
    }

    double mean = sum / n;
    double variance = (sum_sq / n) - (mean * mean);
    double stddev = std::sqrt(variance);
    double cv = (stddev / mean) * 100.0;

    // Chi-square
    int buckets = 20;
    std::vector<int> observed(buckets, 0);
    double expected = n / (double)buckets;

    for (uint32_t x : sample) {
        int bucket = (x % range) * buckets / range;
        observed[bucket]++;
    }

    double chi_square = 0.0;
    for (int obs : observed) {
        chi_square += (obs - expected) * (obs - expected) / expected;
    }

    // 19 (alpha=0.05) ~ 30.14
    bool pass = chi_square < 30.14;
    return {mean, stddev, cv, chi_square, pass};
}
