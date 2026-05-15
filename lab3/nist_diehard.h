#ifndef NIST_DIEHARD_H
#define NIST_DIEHARD_H

#include <cstdint>
#include <string>
#include <vector>

/**
 * @brief Результат одного статистического теста (по мотивам NIST STS / Diehard).
 *
 * p_value — приближенная вероятность; по правилу NIST часто считают «пройден» при p >= 0.01.
 */
struct NistTestResult
{
    std::string testName;
    double pValue;
    bool passed; /**< true если pValue >= 0.01 (как в NIST STS) */
};

/**
 * @brief Преобразует поток uint32 в битовую последовательность (младший бит первым внутри слова).
 */
void bitsFromUint32Stream(const std::vector<std::uint32_t> &words, std::vector<int> &bits);

/**
 * @brief Запускает 5 тестов из набора NIST STS (упрощенные реализации открытых формул).
 *
 * Тесты: Frequency, Block Frequency (M=128), Runs, Cumulative Sums (forward), Serial (2-bit).
 *
 * @param bits Битовая последовательность (0/1).
 * @param out Сюда добавляются результаты (очищается в начале).
 */
void runNistStsSuite(const std::vector<int> &bits, std::vector<NistTestResult> &out);

/**
 * @brief Запускает NIST-набор для генератора: строит длинный поток слов, биты, тесты.
 *
 * @param generatorId Строковый идентификатор для отчета (имя генератора).
 * @param words Поток 32-битных слов (сырой, не обязательно в диапазоне выборки).
 * @param out Результаты тестов.
 */
void runNistForGenerator(const std::string &generatorId, const std::vector<std::uint32_t> &words,
                         std::vector<NistTestResult> &out);

#endif
