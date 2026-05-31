/**
 * @file rnd_generators.h
 * @brief Генераторы псевдослучайных чисел
 * 
 * @details Содержит реализацию трёх модифицированных генераторов:
 * - XORShift128
 * - Multiplicative LCG
 * - Lagged Fibonacci
 * А также эталонный генератор Mersenne Twister для сравнения
 */

#ifndef RND_GENERATORS_H
#define RND_GENERATORS_H

#include <vector>

/**
 * @class XORShift128
 * @brief Генератор на основе XOR-сдвигов
 * 
 * Модификация оригинального алгоритма: использует 4 состояния вместо 3,
 * что увеличивает период с 2^96 до 2^128-1
 */
class XORShift128 {
private:
    unsigned int x, y, z, w;  // Состояния генератора
    
public:
    /**
     * @brief Конструктор
     * @param seed Начальное значение (по умолчанию 123456789)
     */
    explicit XORShift128(unsigned int seed = 123456789);
    
    /**
     * @brief Генерация 32-битного числа
     * @return Псевдослучайное число в диапазоне [0, UINT32_MAX]
     */
    unsigned int next();
    
    /**
     * @brief Генерация числа с плавающей точкой
     * @return Псевдослучайное число в диапазоне [0, 1]
     */
    double nextDouble();
    
    /**
     * @brief Генерация целого числа в заданном диапазоне
     * @param min Минимальное значение
     * @param max Максимальное значение
     * @return Псевдослучайное число в диапазоне [min, max]
     */
    int nextInt(int min, int max);
};

/**
 * @class MultiplicativeLCG
 * @brief Мультипликативный линейный конгруэнтный генератор
 * 
 * Модификация классического LCG: используется только умножение,
 * отсутствие сложения ускоряет генерацию
 */
class MultiplicativeLCG {
private:
    unsigned long long state;  // Текущее состояние генератора
    static constexpr unsigned long long A = 6364136223846793005ULL;  // Множитель
    
public:
    /**
     * @brief Конструктор
     * @param seed Начальное значение (по умолчанию 123456789)
     */
    explicit MultiplicativeLCG(unsigned long long seed = 123456789);
    
    /**
     * @brief Генерация 64-битного числа
     * @return Псевдослучайное число в диапазоне [0, UINT64_MAX]
     */
    unsigned long long next();
    
    /**
     * @brief Генерация числа с плавающей точкой
     * @return Псевдослучайное число в диапазоне [0, 1]
     */
    double nextDouble();
    
    /**
     * @brief Генерация целого числа в заданном диапазоне
     * @param min Минимальное значение
     * @param max Максимальное значение
     * @return Псевдослучайное число в диапазоне [min, max]
     */
    int nextInt(int min, int max);
};

/**
 * @class LaggedFibonacci
 * @brief Генератор Фибоначчи с запаздыванием
 * 
 * Модификация: улучшенная инициализация через LCG,
 * выбраны оптимальные числа (55, 24)
 */
class LaggedFibonacci {
private:
    std::vector<unsigned int> buffer;  // Буфер для хранения предыдущих значений
    int lag1, lag2;  // Параметры запаздывания
    int index;  // Текущий индекс в буфере
    
    /**
     * @brief Инициализация буфера
     * @param seed Начальное значение
     */
    void initialize(unsigned int seed);
    
public:
    /**
     * @brief Конструктор
     * @param seed Начальное значение (по умолчанию 123456789)
     * @param l1 Первый лаг (по умолчанию 55)
     * @param l2 Второй лаг (по умолчанию 24)
     */
    explicit LaggedFibonacci(unsigned int seed = 123456789, int l1 = 55, int l2 = 24);
    
    /**
     * @brief Генерация 32-битного числа
     * @return Псевдослучайное число в диапазоне [0, UINT32_MAX]
     */
    unsigned int next();
    
    /**
     * @brief Генерация числа с плавающей точкой
     * @return Псевдослучайное число в диапазоне [0, 1]
     */
    double nextDouble();
    
    /**
     * @brief Генерация целого числа в заданном диапазоне
     * @param min Минимальное значение
     * @param max Максимальное значение
     * @return Псевдослучайное число в диапазоне [min, max]
     */
    int nextInt(int min, int max);
};

/**
 * @class MersenneTwister
 * @brief Эталонный генератор Mersenne Twister (MT19937-64)
 * 
 * Используется для сравнения с модифицированными генераторами.
 * Период: 2^19937 - 1
 */
class MersenneTwister {
private:
    unsigned long long state[312];
    int index;  // Текущий индекс в состоянии
    
    /**
     * @brief Генерация нового блока состояний
     */
    void twist();
    
public:
    /**
     * @brief Конструктор
     * @param seed Начальное значение (по умолчанию 123456789)
     */
    explicit MersenneTwister(unsigned int seed = 123456789);
    
    /**
     * @brief Генерация 64-битного числа
     * @return Псевдослучайное число в диапазоне [0, UINT64_MAX]
     */
    unsigned long long next();
    
    /**
     * @brief Генерация числа с плавающей точкой
     * @return Псевдослучайное число в диапазоне [0, 1]
     */
    double nextDouble();
    
    /**
     * @brief Генерация целого числа в заданном диапазоне
     * @param min Минимальное значение
     * @param max Максимальное значение
     * @return Псевдослучайное число в диапазоне [min, max]
     */
    int nextInt(int min, int max);
};

#endif