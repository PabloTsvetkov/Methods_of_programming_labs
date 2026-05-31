/**
 * @file statistic_tests.h
 * @brief Статистические тесты для проверки ГПСЧ
 */

#ifndef STATISTIC_TESTS_H
#define STATISTIC_TESTS_H

#include <vector>
#include <string>

struct Statistics {
    double mean;
    double stdDev;
    double cv;
    double chiSquare;
    bool isUniform;
};

struct NISTResult {
    std::string name;
    double pValue;
    bool passed;
};

class StatisticalAnalyzer {
public:
    static Statistics analyze(const std::vector<double>& data, int numBins = 20);
    static void printStatistics(const std::vector<double>& data, const std::string& name);
};

class NISTTests {
public:
    static double frequencyTest(const std::vector<double>& data);
    static double blockFrequencyTest(const std::vector<double>& data, int blockSize = 100);
    static double runsTest(const std::vector<double>& data);
    static double longestRunTest(const std::vector<double>& data);
    static double overlappingTemplateTest(const std::vector<double>& data, int m = 9);
    static void runAllTests(const std::vector<double>& data, const std::string& generatorName);
};

#endif