/**
 * @file perf_test.cpp
 * @brief Реализация тестирования производительности
 */

#include "perf_test.h"
#include <chrono>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <map>

double PerformanceTest::measureTime(std::function<double()> generator, int count) {
    auto start = std::chrono::high_resolution_clock::now();
    
    volatile double sum = 0;
    for (int i = 0; i < count; i++) {
        sum += generator();
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    return std::chrono::duration<double, std::milli>(end - start).count();
}

std::vector<SpeedResult> PerformanceTest::measureAll(
    const std::vector<int>& sizes,
    const std::vector<std::pair<std::string, std::function<double()>>>& generators) {
    
    std::vector<SpeedResult> results;
    
    std::cout << "\nGeneration speed check (time in ms):" << std::endl;
    
    for (int size : sizes) {
        std::cout << "Size: " << size << std::endl;
        for (const auto& gen : generators) {
            SpeedResult result;
            result.size = size;
            result.generatorName = gen.first;
            result.timeMs = measureTime(gen.second, size);
            results.push_back(result);
            
            std::cout << "  " << gen.first << ": " 
                      << std::fixed << std::setprecision(2) << result.timeMs << " мс" << std::endl;
        }
        std::cout << std::endl;
    }
    
    return results;
}

void PerformanceTest::saveToCSV(const std::vector<SpeedResult>& results, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error while creating file: " << filename << std::endl;
        return;
    }
    
    file << "size,generator,time_ms\n";
    for (const auto& res : results) {
        file << res.size << "," << res.generatorName << "," << res.timeMs << "\n";
    }
    
    std::cout << "Results saved at " << filename << std::endl;
}

void PerformanceTest::printSummary(const std::vector<SpeedResult>& results) {
    // Группировка результатов по размеру
    std::map<int, std::map<std::string, double>> summary;
    for (const auto& res : results) {
        summary[res.size][res.generatorName] = res.timeMs;
    }
    
    std::cout << "\nSpeed table (time in ms):" << std::endl;
    
    // Заголовок
    std::cout << std::left << std::setw(12) << "Size";
    if (!summary.empty()) {
        for (const auto& gen : summary.begin()->second) {
            std::cout << std::setw(20) << gen.first;
        }
    }
    std::cout << std::endl;
    
    // Данные
    for (const auto& [size, generators] : summary) {
        std::cout << std::left << std::setw(12) << size;
        for (const auto& [name, time] : generators) {
            std::cout << std::setw(20) << std::fixed << std::setprecision(2) << time;
        }
        std::cout << std::endl;
    }
}