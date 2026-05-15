#ifndef GENERATORS_H
#define GENERATORS_H

#include <cstdint>
#include <vector>
#include <string>

/**
 * @brief Идентификаторы трех реализованных ГПСЧ для лабораторной.
 */
enum GeneratorId
{
    GEN_LCG_MODIFIED = 0, /**< Модифицированный линейный конгруэнтный */
    GEN_QUADRATIC = 1,    /**< Квадратичный конгруэнтный */
    GEN_MWC = 2           /**< Multiply-with-carry (свой вариант) */
};

/**
 * @brief Человекочитаемое имя генератора для CSV и консоли.
 * @param id Идентификатор генератора.
 * @return Строка с названием.
 */
std::string generatorName(GeneratorId id);

/**
 * @brief Заполняет вектор псевдослучайными целыми в диапазоне [rangeMin, rangeMax].
 *
 * Для каждой выборки используется свой seed, чтобы выборки отличались.
 *
 * @param id Какой генератор использовать.
 * @param sampleId Номер выборки (0..19).
 * @param n Размер выборки (>= 1000 по заданию).
 * @param rangeMin Нижняя граница значений (включительно).
 * @param rangeMax Верхняя граница значений (включительно); (rangeMax - rangeMin + 1) >= 5000.
 * @param out Вектор, в который пишутся числа; очищается и заполняется заново.
 */
void generateSample(GeneratorId id, int sampleId, int n, int rangeMin, int rangeMax,
                    std::vector<std::uint32_t> &out);

/**
 * @brief Генерирует длинный поток uint32 для битовых тестов (NIST-подобные).
 *
 * @param id Генератор.
 * @param seed Базовое зерно.
 * @param count Сколько чисел сгенерировать.
 * @param out Вектор результатов.
 */
void generateLongStream(GeneratorId id, std::uint64_t seed, int count,
                        std::vector<std::uint32_t> &out);

#endif
