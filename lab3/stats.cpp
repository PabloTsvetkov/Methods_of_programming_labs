#include "stats.h"

#include <cmath>
#include <vector>

using namespace std;

SampleStats computeSampleStats(const vector<uint32_t> &data)
{
    SampleStats s;
    s.mean = 0;
    s.stddev = 0;
    s.cvPercent = 0;
    if (data.empty())
        return s;

    double sum = 0;
    for (uint32_t v : data)
        sum += static_cast<double>(v);
    s.mean = sum / static_cast<double>(data.size());

    if (data.size() == 1)
        return s;

    double sq = 0;
    for (uint32_t v : data)
    {
        double d = static_cast<double>(v) - s.mean;
        sq += d * d;
    }
    s.stddev = sqrt(sq / static_cast<double>(data.size() - 1));

    if (fabs(s.mean) > 1e-12)
        s.cvPercent = (s.stddev / s.mean) * 100.0;
    return s;
}

// Критическое значение chi^2: P(Chi^2_df > cv) = 0.05; индекс = df (0..60)
static const double g_chi2_crit05[61] = {
    0.0,    3.841,  5.991,  7.815,  9.488,  11.070, 12.592, 14.067, 15.507, 16.919, 18.307,
    19.675, 21.026, 22.362, 23.685, 24.996, 26.296, 27.587, 28.869, 30.144, 31.410,
    32.671, 33.924, 35.172, 36.415, 37.652, 38.885, 40.113, 41.337, 42.557, 43.773,
    44.985, 46.194, 47.400, 48.602, 49.802, 50.998, 52.192, 53.384, 54.572, 55.758,
    56.942, 58.124, 59.304, 60.481, 61.656, 62.830, 64.001, 65.171, 66.339, 67.505,
    68.669, 69.832, 70.993, 72.153, 73.311, 74.468, 75.624, 76.778, 77.931, 79.082};

double chiSquareCritical05(int df)
{
    if (df <= 0)
        return 0;
    if (df <= 60)
        return g_chi2_crit05[df];
    const double z = 1.6448536269514722;
    return static_cast<double>(df) + z * sqrt(2.0 * static_cast<double>(df));
}

Chi2Result chiSquareUniform(const vector<uint32_t> &data, int rangeMin, int rangeMax, int bins)
{
    Chi2Result r;
    r.bins = bins;
    r.chi2Statistic = 0;
    r.criticalValue05 = 0;
    r.passedUniform05 = false;

    if (data.empty() || bins < 2 || rangeMax < rangeMin)
        return r;

    const int span = rangeMax - rangeMin + 1;
    vector<int> observed(static_cast<size_t>(bins), 0);
    const double expectedPerBin = static_cast<double>(data.size()) / static_cast<double>(bins);

    for (uint32_t v : data)
    {
        int x = static_cast<int>(v);
        if (x < rangeMin)
            x = rangeMin;
        if (x > rangeMax)
            x = rangeMax;
        int idx = static_cast<int>((static_cast<long long>(x - rangeMin) * bins) / span);
        if (idx < 0)
            idx = 0;
        if (idx >= bins)
            idx = bins - 1;
        observed[static_cast<size_t>(idx)]++;
    }

    double chi2 = 0;
    for (int i = 0; i < bins; ++i)
    {
        double diff = static_cast<double>(observed[static_cast<size_t>(i)]) - expectedPerBin;
        chi2 += (diff * diff) / expectedPerBin;
    }

    r.chi2Statistic = chi2;
    const int df = bins - 1;
    r.criticalValue05 = chiSquareCritical05(df);
    r.passedUniform05 = (chi2 <= r.criticalValue05);
    return r;
}
