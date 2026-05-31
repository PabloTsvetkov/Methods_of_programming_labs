#include <fstream>
#include <iomanip>
#include <iostream>
#include <ostream>
#include <random>

#include "misc.hpp"
#include "generator/CustomMWCGenerator.cpp"
#include "generator/MiddleSquareLCGMixGenerator.cpp"
#include "generator/XorshiftRotationGenerator.cpp"
#include "stats_util.hpp"
#include "tests.hpp"

int main() {
    constexpr uint32_t seed = 54;
    constexpr int NUM_SAMPLES = 20;
    constexpr int SAMPLE_SIZE = 1000;
    constexpr int RANGE = 5000;

    CustomMWCGenerator gen1(seed);
    MiddleSquareLCGMixGenerator gen2(seed);
    RotatedXorshiftGenerator gen3(seed);

    std::cout << std::fixed << std::setprecision(4);

    auto test_generator = [&](auto &gen, const std::string &name) {
        std::cout << "\n=== " << name << " ===\n";
        double avg_mean = 0, avg_std = 0, avg_cv = 0, avg_chi = 0;
        int passed_chi = 0;

        for (int i = 0; i < NUM_SAMPLES; ++i) {
            std::vector<uint32_t> sample;
            sample.reserve(SAMPLE_SIZE);

            for (int j = 0; j < SAMPLE_SIZE; ++j) {
                sample.push_back(gen.generate());
            }

            Stats s = analyze_sample(sample, RANGE);

            avg_mean += s.mean;
            avg_std += s.stddev;
            avg_cv += s.cv;
            avg_chi += s.chi_square;
            if (s.uniform_pass) passed_chi++;

            if (i < 3) {
                std::cout << "Sample #" << i + 1 << ": mean=" << s.mean
                        << ", stddev=" << s.stddev
                        << ", cv=" << s.cv << "%, chi2=" << s.chi_square
                        << " (" << (s.uniform_pass ? "PASS" : "FAIL") << ")\n";
            }
        }

        avg_mean /= NUM_SAMPLES;
        avg_std /= NUM_SAMPLES;
        avg_cv /= NUM_SAMPLES;
        avg_chi /= NUM_SAMPLES;

        std::cout << "\nAvg across " << NUM_SAMPLES << " samples:\n";
        std::cout << "mean:          " << avg_mean << "\n";
        std::cout << "stddev:        " << avg_std << "\n";
        std::cout << "cv:            " << avg_cv << "%\n";
        std::cout << "chi2:          " << avg_chi << "\n";
        std::cout << "pass chi2:     " << passed_chi << "/" << NUM_SAMPLES << "\n";
    };

    test_generator(gen1, "CustomMWCGenerator");
    test_generator(gen2, "MiddleSquareLCGMixGenerator");
    test_generator(gen3, "RotatedXorshift");

    // theoretical:
    // mean: 2499.5
    // stddev: 1443.3756
    // cv: 57.7466%

    // chi2: <30.14 (95% confidence for 19 degrees of freedom)

    CustomMWCGenerator gen1_nist(seed);
    MiddleSquareLCGMixGenerator gen2_nist(seed);
    RotatedXorshiftGenerator gen3_nist(seed);

    std::vector<uint32_t> sample1, sample2, sample3;
    for (int i = 0; i < SAMPLE_SIZE * 10; ++i) {
        sample1.push_back(gen1_nist.generate());
        sample2.push_back(gen2_nist.generate());
        sample3.push_back(gen3_nist.generate());
    }

    std::cout << "\n===== NIST Tests =====\n";
    std::cout << "\n== CustomMWC tests ==\n";
    tests::runAllNistTests(sample1);
    std::cout << "\n== MiddleSquareLCGMix tests ==\n";
    tests::runAllNistTests(sample2);
    std::cout << "\n== RotatedXorshift tests ==\n";
    tests::runAllNistTests(sample3);

    std::ofstream results("generate_times.csv");
    results << "Size,CMWC,MSLCGM,RX,Std\n";
    std::vector<int> sizes = {1000, 5000, 10000, 50000, 100000, 250000, 500000, 1000000, 1500000};
    for (int size : sizes) {
        double d0, d1, d2, d3;

        CustomMWCGenerator gen0(seed);
        d0 = measure_func_recall([&gen0] { gen0.generate(); }, size);
        MiddleSquareLCGMixGenerator gen1(seed);
        d1 = measure_func_recall([&gen1] { gen1.generate(); }, size);
        RotatedXorshiftGenerator gen2(seed);
        d2 = measure_func_recall([&gen2] { gen2.generate(); }, size);
        std::mt19937 gen_std(seed);
        d3 = measure_func_recall([&gen_std] { gen_std(); }, size);

        results << size << "," << d0 << "," << d1 << "," << d2 << "," << d3 << "\n";
        std::cout << "done for size " << size << std::endl;
    }

    return 0;
}
