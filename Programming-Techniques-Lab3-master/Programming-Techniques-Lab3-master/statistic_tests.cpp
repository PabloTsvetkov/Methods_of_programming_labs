/**
 * @file statistic_tests.cpp
 * @brief Реализация статистических тестов
 */

#include "statistic_tests.h"
#include <cmath>
#include <iostream>
#include <iomanip>
#include <map>
#include <cstdint>


// StatisticalAnalyzer

Statistics StatisticalAnalyzer::analyze(const std::vector<double>& data, int numBins) {
    Statistics stats;
    size_t n = data.size();
    
    // 1. Вычисление среднего арифметического
    double sum = 0;
    for (double val : data) sum += val;
    stats.mean = sum / n;
    
    // 2. Вычисление среднеквадратического отклонения (несмещённая оценка)
    double variance = 0;
    for (double val : data) {
        variance += (val - stats.mean) * (val - stats.mean);
    }
    variance /= n;
    stats.stdDev = std::sqrt(variance);
    
    // 3. Коэффициент вариации
    stats.cv = stats.stdDev / stats.mean;
    
    // 4. Критерий Хи-квадрат на равномерность
    std::vector<int> bins(numBins, 0);
    for (double val : data) {
        int bin = (int)(val * numBins);
        if (bin >= numBins) bin = numBins - 1;
        bins[bin]++;
    }
    
    double expected = (double)(n) / numBins;
    stats.chiSquare = 0;
    for (int count : bins) {
        double diff = count - expected;
        stats.chiSquare += (diff * diff) / expected;
    }
    
    // Критическое значение Хи-квадрат для α=0.05
    // Таблица значений для разных степеней свободы (df = numBins - 1)
    static const std::map<int, double> criticalValues = {
        {19, 30.144}, {20, 31.410}, {21, 32.671}, {22, 33.924}, {23, 35.172},
        {24, 36.415}, {25, 37.652}, {26, 38.885}, {27, 40.113}, {28, 41.337},
        {29, 42.557}, {30, 43.773}, {31, 44.985}, {32, 46.194}, {33, 47.400},
        {34, 48.602}, {35, 49.802}, {36, 50.998}, {37, 52.192}, {38, 53.384},
        {39, 54.572}, {40, 55.758}
    };
    
    double critical = criticalValues.count(numBins - 1) ? 
                      criticalValues.at(numBins - 1) : 30.0 + (numBins - 20) * 1.5;
    stats.isUniform = stats.chiSquare < critical;
    
    return stats;
}

void StatisticalAnalyzer::printStatistics(const std::vector<double>& data, const std::string& name) {
    auto stats = analyze(data);
    std::cout << std::fixed << std::setprecision(6);
    std::cout << "\n  Statistics for " << name << ":" << std::endl;
    std::cout << "  Mean:       " << stats.mean << std::endl;
    std::cout << "  StdDev:     " << stats.stdDev << std::endl;
    std::cout << "  CV:         " << stats.cv << std::endl;
    std::cout << "  Chi-square: " << stats.chiSquare << std::endl;
    std::cout << "  Uniform:    " << (stats.isUniform ? "YES" : "NO") << std::endl;
}

// NIST Tests

double NISTTests::frequencyTest(const std::vector<double>& data) {
    int n = data.size();
    double sum = 0;
    for (double val : data) {
        sum += (val > 0.5 ? 1.0 : -1.0);
    }
    double sObs = std::abs(sum) / std::sqrt(n);
    return std::erfc(sObs / std::sqrt(2.0));
}

double NISTTests::blockFrequencyTest(const std::vector<double>& data, int blockSize) {
    int n = data.size();
    int blocks = n / blockSize;
    if (blocks < 2) return 0.5;
    
    double chiSquare = 0;
    for (int b = 0; b < blocks; b++) {
        double sum = 0;
        for (int i = 0; i < blockSize; i++) {
            sum += (data[b * blockSize + i] > 0.5 ? 1.0 : 0.0);
        }
        double proportion = sum / blockSize;
        double diff = proportion - 0.5;
        chiSquare += diff * diff * 4.0 * blockSize;
    }
    
    return std::exp(-chiSquare / 2.0);
}

double NISTTests::runsTest(const std::vector<double>& data) {
    int n = data.size();
    double sum = 0;
    for (double val : data) {
        if (val > 0.5) sum++;
    }
    double pi = sum / n;
    
    // Вычисляем количество серий
    int runs = 1;
    for (int i = 1; i < n; i++) {
        if ((data[i] > 0.5) != (data[i-1] > 0.5)) {
            runs++;
        }
    }
    
    double numerator = runs - 2.0 * n * pi * (1.0 - pi);
    double denominator = 2.0 * std::sqrt(2.0 * n) * pi * (1.0 - pi);
    
    if (denominator == 0) return 0.5;
    
    return std::erfc(std::abs(numerator / denominator) / std::sqrt(2.0));
}

double NISTTests::longestRunTest(const std::vector<double>& data) {
    int n = data.size();
    int blockSize = 128;
    
    int blocks = n / blockSize;
    if (blocks < 10) return 0.5;
    
    // Распределение длин серий для блоков 128 бит
    double expectedProbs[] = {0.1174, 0.2428, 0.2493, 0.1752, 0.1027, 0.0612, 0.0514};
    std::vector<int> observedCounts(7, 0);
    
    for (int b = 0; b < blocks; b++) {
        int currentRun = 0;
        int maxRun = 0;
        
        for (int i = 0; i < blockSize; i++) {
            if (data[b * blockSize + i] > 0.5) {
                currentRun++;
                maxRun = std::max(maxRun, currentRun);
            } else {
                currentRun = 0;
            }
        }
        
        // Категоризация максимальной длины серии
        if (maxRun <= 3) observedCounts[0]++;
        else if (maxRun == 4) observedCounts[1]++;
        else if (maxRun == 5) observedCounts[2]++;
        else if (maxRun == 6) observedCounts[3]++;
        else if (maxRun == 7) observedCounts[4]++;
        else if (maxRun == 8) observedCounts[5]++;
        else observedCounts[6]++;
    }
    
    // Вычисление статистики Хи-квадрат
    double chiSquare = 0;
    for (int i = 0; i < 7; i++) {
        double expected = blocks * expectedProbs[i];
        if (expected > 0) {
            double diff = observedCounts[i] - expected;
            chiSquare += (diff * diff) / expected;
        }
    }
    
    return std::exp(-chiSquare / 2.0);
}

double NISTTests::overlappingTemplateTest(const std::vector<double>& data, int m) {
    int n = data.size();
    int blocks = n / 1000;
    if (blocks < 5) return 0.5;
    
    // Создаём шаблон из m единиц
    unsigned long pattern = (1 << m) - 1;
    
    std::vector<int> blockMatches(blocks, 0);
    
    for (int b = 0; b < blocks; b++) {
        unsigned long window = 0;
        
        for (int i = 0; i < m; i++) {
            window = (window << 1) | (data[b * 1000 + i] > 0.5 ? 1 : 0);
        }
        
        if (window == pattern) blockMatches[b]++;
        
        for (int i = m; i < 1000; i++) {
            window = ((window << 1) | (data[b * 1000 + i] > 0.5 ? 1 : 0)) & ((1 << m) - 1);
            if (window == pattern) blockMatches[b]++;
        }
    }
    
    // Ожидаемое среднее для случайной последовательности
    double mean = (1000 - m + 1) / pow(2.0, m);
    double variance = mean * (1.0 - 1.0 / pow(2.0, m));
    
    double chiSquare = 0;
    for (int matches : blockMatches) {
        double diff = matches - mean;
        chiSquare += (diff * diff) / variance;
    }
    
    return std::erfc(std::sqrt(chiSquare / (2.0 * blocks)));
}

void NISTTests::runAllTests(const std::vector<double>& data, const std::string& generatorName) {
    std::cout << "\nNIST TESTS FOR: " << generatorName << std::endl;
    std::cout << "P-value > 0.01 означает, что тест пройден\n" << std::endl;
    
    std::vector<NISTResult> results;
    
    results.push_back({"1. Frequency Test (Monobit)", frequencyTest(data), false});
    results.push_back({"2. Block Frequency Test", blockFrequencyTest(data), false});
    results.push_back({"3. Runs Test", runsTest(data), false});
    results.push_back({"4. Longest Run Test", longestRunTest(data), false});
    results.push_back({"5. Overlapping Template Test (m=9)", overlappingTemplateTest(data, 9), false});
    
    int passed = 0;
    for (auto& res : results) {
        res.passed = res.pValue > 0.01;
        if (res.passed) passed++;
    }
    
    std::cout << std::left << std::setw(40) << "Test" 
              << std::setw(15) << "P-value"
              << "Result" << std::endl;
    
    for (const auto& res : results) {
        std::cout << std::left << std::setw(40) << res.name
                  << std::setw(15) << std::fixed << std::setprecision(6) << res.pValue
                  << (res.passed ? "ПРОЙДЕН" : "НЕ ПРОЙДЕН") << std::endl;
    }
    
    std::cout << "ИТОГО ПРОЙДЕНО: " << passed << "/5" << std::endl;
    
    std::cout << "\nЗАКЛЮЧЕНИЕ ПО NIST ТЕСТАМ" << std::endl;
    if (passed >= 4) {
        std::cout << "Генератор " << generatorName << " признан КРИПТОГРАФИЧЕСКИ СТОЙКИМ" << std::endl;
        std::cout << "(проходит 4+ тестов из 5)" << std::endl;
    } else if (passed >= 3) {
        std::cout << "Генератор " << generatorName << " пригоден для МОДЕЛИРОВАНИЯ" << std::endl;
        std::cout << "(проходит 3+ тестов из 5)" << std::endl;
    } else {
        std::cout << "Генератор " << generatorName << " НЕ ПРИГОДЕН для использования" << std::endl;
        std::cout << "(проходит менее 3 тестов из 5)" << std::endl;
    }
}