/**
 * @file perf_test.h
 * @brief Тестирование производительности генераторов
 */

#ifndef PERF_TEST_H
#define PERF_TEST_H

#include <vector>
#include <string>
#include <functional>

/**
 * @struct SpeedResult
 * @brief Результат замера скорости генерации
 */
struct SpeedResult {
    int size;                   // Размер выборки
    std::string generatorName;  // Название генератора
    double timeMs;              // Время в миллисекундах
};

/**
 * @class PerformanceTest
 * @brief Класс для тестирования производительности ГПСЧ
 */
class PerformanceTest {
public:
    /**
     * @brief Замер времени генерации N чисел
     * @param generator Функция-генератор случайных чисел
     * @param count Количество чисел для генерации
     * @return Время в миллисекундах
     */
    static double measureTime(std::function<double()> generator, int count);
    
    /**
     * @brief Замер скорости для всех генераторов при разных размерах
     * @param sizes Массив размеров выборок
     * @param generators Вектор пар (название, генератор)
     * @return Вектор результатов
     */
    static std::vector<SpeedResult> measureAll(
        const std::vector<int>& sizes,
        const std::vector<std::pair<std::string, std::function<double()>>>& generators
    );
    
    /**
     * @brief Сохранение результатов в CSV файл
     * @param results Вектор результатов
     * @param filename Имя файла
     */
    static void saveToCSV(const std::vector<SpeedResult>& results, const std::string& filename);
    
    /**
     * @brief Вывод сводной таблицы скоростей
     * @param results Вектор результатов
     */
    static void printSummary(const std::vector<SpeedResult>& results);
};

#endif