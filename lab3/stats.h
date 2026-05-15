#ifndef STATS_H
#define STATS_H

#include <cstdint>
#include <vector>
#include <string>

/**
 * @brief Среднее, выборочное стандартное отклонение и коэффициент вариации (%).
 */
struct SampleStats
{
    double mean;
    double stddev;
    double cvPercent; /**< CV = stddev/mean*100, если mean != 0, иначе 0 */
};

/**
 * @brief Результат критерия Пирсона (хи-квадрат) на равномерность по корзинам.
 */
struct Chi2Result
{
    int bins;
    double chi2Statistic;
    double criticalValue05; /**< Квантиль chi^2_{df, 0.95} для df = bins-1 */
    bool passedUniform05;   /**< true если статистика <= критическое значение */
};

/**
 * @brief Считает среднее, s (несмещенное) и CV по выборке целых.
 */
SampleStats computeSampleStats(const std::vector<std::uint32_t> &data);

/**
 * @brief Хи-квадрат на равномерность: делим [rangeMin, rangeMax] на bins интервалов.
 *
 * @param data Выборка.
 * @param rangeMin Ожидаемый минимум (как в задании).
 * @param rangeMax Ожидаемый максимум.
 * @param bins Число интервалов (корзин).
 */
Chi2Result chiSquareUniform(const std::vector<std::uint32_t> &data, int rangeMin, int rangeMax,
                            int bins);

/**
 * @brief Критическое значение chi^2 для alpha=0.05 (верхний хвост): P(Chi^2 > cv) = 0.05.
 * То есть табличное значение chi^2_{df, 0.95} в обозначениях учебников.
 */
double chiSquareCritical05(int df);

#endif
