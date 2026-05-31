/**
 * @file main.cpp
 * @brief Главный модуль лабораторной работы №3
 * 
 * @details Выполняет:
 * - Генерацию 20 выборок по 5000 элементов каждым методом
 * - Расчёт среднего, отклонения и коэффициента вариации
 * - Проверку на равномерность (критерий Хи-квадрат)
 * - Проверку на случайность (5 тестов NIST)
 * - Замер скорости генерации от 1000 до 1 млн элементов
 */

#include "rnd_generators.h"
#include "statistic_tests.h"
#include "perf_test.h"
#include <iostream>
#include <iomanip>
#include <vector>

using namespace std;

const int NUM_SAMPLES = 20;    // Количество выборок для анализа
const int SAMPLE_SIZE = 5000;  // Размер каждой выборки
const int NUM_BINS = 20;       // Количество интервалов для критерия Хи-квадрат

/**
 * @brief Главная функция программы
 * @return Код возврата (0 - успешное выполнение)
 */
int main() {
    cout << "\n1. Generation methods:" << endl;
    cout << "   XORShift-128" << endl;
    cout << "   Multiplicative LCG" << endl;
    cout << "   Lagged Fibonacci" << endl;
    
    XORShift128 xorGen(12345);
    MultiplicativeLCG mulGen(12345);
    LaggedFibonacci fibGen(12345);
    MersenneTwister mtGen(12345);
    
    vector<tuple<string, function<double()>>> generators = {
        {"XORShift-128", [&xorGen]() { return xorGen.nextDouble(); }},
        {"Multiplicative LCG", [&mulGen]() { return mulGen.nextDouble(); }},
        {"Lagged Fibonacci", [&fibGen]() { return fibGen.nextDouble(); }},
        {"Mersenne Twister", [&mtGen]() { return mtGen.nextDouble(); }}
    };
    
    cout << "\n2. Statistic analysys" << endl;
    
    for (const auto& gen : generators) {
        string name = get<0>(gen);
        auto generate = get<1>(gen);
        
        cout << "\nGENERATOR: " << name << endl;
        
        vector<Statistics> stats;
        vector<vector<double>> allSamples;
        
        for (int s = 0; s < NUM_SAMPLES; s++) {
            vector<double> sample;
            sample.reserve(SAMPLE_SIZE);
            for (int i = 0; i < SAMPLE_SIZE; i++) {
                sample.push_back(generate());
            }
            allSamples.push_back(sample);
            stats.push_back(StatisticalAnalyzer::analyze(sample, NUM_BINS));
        }
        
        double meanMean = 0, meanStd = 0, meanCV = 0, meanChi = 0;
        int uniformCount = 0;
        
        for (const auto& s : stats) {
            meanMean += s.mean;
            meanStd += s.stdDev;
            meanCV += s.cv;
            meanChi += s.chiSquare;
            if (s.isUniform) uniformCount++;
        }
        
        meanMean /= NUM_SAMPLES;
        meanStd /= NUM_SAMPLES;
        meanCV /= NUM_SAMPLES;
        meanChi /= NUM_SAMPLES;
        
        cout << fixed << setprecision(6);
        cout << "  Mean:            " << meanMean << endl;
        cout << "  StdDev:          " << meanStd << endl;
        cout << "  CV:              " << meanCV << endl;
        cout << "  Chi-square:      " << meanChi << endl;
        cout << "  Uniform samples: " << uniformCount << "/" << NUM_SAMPLES << endl;
        
        vector<double> combined;
        combined.reserve(NUM_SAMPLES * SAMPLE_SIZE);
        for (const auto& sample : allSamples) {
            combined.insert(combined.end(), sample.begin(), sample.end());
        }
        
        NISTTests::runAllTests(combined, name);
    }
    
    cout << "\n3. Speed test" << endl;
    
    vector<int> sizes = {1000, 10000, 50000, 100000, 500000, 1000000};
    
    vector<pair<string, function<double()>>> speedGenerators = {
        {"XORShift-128", []() { 
            static XORShift128 gen(12345); 
            return gen.nextDouble(); 
        }},
        {"Multiplicative LCG", []() { 
            static MultiplicativeLCG gen(12345); 
            return gen.nextDouble(); 
        }},
        {"Lagged Fibonacci", []() { 
            static LaggedFibonacci gen(12345); 
            return gen.nextDouble(); 
        }},
        {"Mersenne Twister", []() { 
            static MersenneTwister gen(12345); 
            return gen.nextDouble(); 
        }}
    };
    
    auto speedResults = PerformanceTest::measureAll(sizes, speedGenerators);
    PerformanceTest::printSummary(speedResults);
    PerformanceTest::saveToCSV(speedResults, "speed_results.csv");
    
    return 0;
}