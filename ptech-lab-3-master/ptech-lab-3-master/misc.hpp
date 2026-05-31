#pragma once
#include <chrono>
#include <ctime>

template<typename F>
double measure_func_recall(F func, const int call_times, const int repeat_times = 10) {
    return measure_func([func, call_times] {
        for (int i = 0; i < call_times; i++) {
            func();
        }
    }, repeat_times);
}

/**
 * Measure the execution time of a function that takes a vector as an argument
 *
 * Uses linux system call clock_gettime with CLOCK_THREAD_CPUTIME_ID to get
 * the CPU time consumed by the thread executing the function.
 *
 * @tparam F Function type to be measured
 * @param func Function to be measured
 * @param repeat_times How many times run function to measure average
 * @return Time taken by the function to execute in milliseconds
 */
template<typename F>
double measure_func(F func, const int repeat_times = 10) {
    if (repeat_times <= 0) return -1.0;

    double total = 0.0;

    for (int i = 0; i < repeat_times; ++i) {
        auto start = std::chrono::high_resolution_clock::now();

        func();

        auto end = std::chrono::high_resolution_clock::now();

        double elapsed_ms = std::chrono::duration<double, std::milli>(end - start).count();
        total += elapsed_ms;
    }

    return total / repeat_times;
}
