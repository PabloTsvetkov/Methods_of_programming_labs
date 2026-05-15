#include <chrono>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <vector>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#include <sys/types.h>
#endif


#include "generators.h"
#include "nist_diehard.h"
#include "stats.h"

using namespace std;

namespace
{

const int kNumSamples = 20;
const int kSampleSize = 1000;
const int kRangeMin = 0;
const int kRangeMax = 5999; // размах 6000 >= 5000
const int kChi2Bins = 10;
const int kNistWordCount = 65536; // 2^16 слов -> ~2 млн бит для тестов

void ensureOutDir(const string &dir)
{
#ifdef _WIN32
    _mkdir(dir.c_str());
#else
    mkdir(dir.c_str(), 0755);
#endif
}

double benchGenerator(GeneratorId id, int n)
{
    vector<uint32_t> tmp;
    tmp.reserve(static_cast<size_t>(n));
    auto t0 = chrono::high_resolution_clock::now();
    generateLongStream(id, 123456789ULL, n, tmp);
    auto t1 = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> ms = t1 - t0;
    return ms.count();
}

double benchStdMt19937(int n)
{
    mt19937 gen(123456789u);
    uniform_int_distribution<uint32_t> dist(0u, 4294967295u);
    auto t0 = chrono::high_resolution_clock::now();
    volatile uint32_t sink = 0;
    for (int i = 0; i < n; ++i)
        sink ^= dist(gen);
    auto t1 = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> ms = t1 - t0;
    (void)sink;
    return ms.count();
}

} // namespace

/**
 * @brief Точка входа ЛР3: выборки, статистика, chi^2, NIST-подобные тесты, замеры времени.
 */
int main()
{
    const string outDir = "out";
    ensureOutDir(outDir);

    ofstream fStats(outDir + "/sample_stats.csv");
    ofstream fChi(outDir + "/chi2_results.csv");
    ofstream fNist(outDir + "/nist_diehard_results.csv");
    ofstream fPerf(outDir + "/performance.csv");

    if (!fStats || !fChi || !fNist || !fPerf)
    {
        cerr << "Cannot open output CSV files in folder '" << outDir << "'\n";
        return 1;
    }

    fStats << "generator_id,sample_id,n,range_min,range_max,mean,stddev,cv\n";
    fChi << "generator_id,sample_id,bins,chi2,critical_value_05,passed\n";
    fNist << "generator_id,test_name,p_value,passed,notes\n";
    fPerf << "generator_id,n,time_ms\n";

    vector<uint32_t> sample;

    for (int gid = 0; gid <= 2; ++gid)
    {
        const GeneratorId gen = static_cast<GeneratorId>(gid);
        const string gname = generatorName(gen);

        for (int s = 0; s < kNumSamples; ++s)
        {
            generateSample(gen, s, kSampleSize, kRangeMin, kRangeMax, sample);
            SampleStats st = computeSampleStats(sample);
            Chi2Result chi = chiSquareUniform(sample, kRangeMin, kRangeMax, kChi2Bins);

            fStats << gname << "," << s << "," << kSampleSize << "," << kRangeMin << "," << kRangeMax
                   << "," << st.mean << "," << st.stddev << "," << st.cvPercent << "\n";

            fChi << gname << "," << s << "," << chi.bins << "," << chi.chi2Statistic << ","
                 << chi.criticalValue05 << "," << (chi.passedUniform05 ? 1 : 0) << "\n";
        }

        vector<uint32_t> longStream;
        generateLongStream(gen, 42424242ULL + static_cast<uint64_t>(gid) * 1000003ULL, kNistWordCount,
                           longStream);
        vector<NistTestResult> nistRes;
        runNistForGenerator(gname, longStream, nistRes);
        for (const auto &tr : nistRes)
        {
            fNist << gname << "," << tr.testName << "," << tr.pValue << "," << (tr.passed ? 1 : 0)
                  << ","
                  << "NIST_STS_style\n";
        }
    }

    const vector<long long> sizes = {1000,     2000,     4000,     8000,     16000,    32000,
                                      64000,    128000,   256000,   512000,   1000000};

    for (long long n : sizes)
    {
        const int ni = static_cast<int>(n);
        for (int gid = 0; gid <= 2; ++gid)
        {
            const GeneratorId gen = static_cast<GeneratorId>(gid);
            const string gname = generatorName(gen);
            const double ms = benchGenerator(gen, ni);
            fPerf << gname << "," << ni << "," << ms << "\n";
        }
        const double msStd = benchStdMt19937(ni);
        fPerf << "std_mt19937," << ni << "," << msStd << "\n";
    }

    cout << "Done. CSV files written to '" << outDir << "/'\n";
    cout << "Generators: LCG_modified_XOR, Quadratic_congruential, MWC_custom + std_mt19937 in performance.csv\n";

    return 0;
}
