#include "nist_diehard.h"

#include <cmath>
#include <algorithm>

using namespace std;

void bitsFromUint32Stream(const vector<uint32_t> &words, vector<int> &bits)
{
    bits.clear();
    bits.reserve(words.size() * 32u);
    for (uint32_t v : words)
    {
        for (int b = 0; b < 32; ++b)
            bits.push_back(static_cast<int>((v >> b) & 1u));
    }
}

// --- Frequency (monobit), NIST STS 2.1 ---
static void testFrequency(const vector<int> &bits, vector<NistTestResult> &out)
{
    NistTestResult r;
    r.testName = "NIST_Frequency";
    r.pValue = 0;
    r.passed = false;
    const int n = static_cast<int>(bits.size());
    if (n < 100)
        return;

    double s = 0;
    for (int b : bits)
        s += (2.0 * b - 1.0);
    const double s_obs = fabs(s) / sqrt(static_cast<double>(n));
    r.pValue = erfc(s_obs / sqrt(2.0));
    r.passed = (r.pValue >= 0.01);
    out.push_back(r);
}

// --- Block Frequency, M = 128 ---
static void testBlockFrequency(const vector<int> &bits, vector<NistTestResult> &out)
{
    NistTestResult r;
    r.testName = "NIST_BlockFrequency_M128";
    r.pValue = 0;
    r.passed = false;
    const int M = 128;
    const int n = static_cast<int>(bits.size());
    if (n < M)
        return;

    const int N = n / M;
    double chi2 = 0;
    for (int i = 0; i < N; ++i)
    {
        int ones = 0;
        for (int j = 0; j < M; ++j)
            ones += bits[i * M + j];
        const double pi = static_cast<double>(ones) / static_cast<double>(M);
        const double diff = pi - 0.5;
        chi2 += 4.0 * static_cast<double>(M) * diff * diff;
    }
    r.pValue = erfc(sqrt(chi2 / 2.0));
    r.passed = (r.pValue >= 0.01);
    out.push_back(r);
}

// --- Runs test, NIST STS 2.3 ---
static void testRuns(const vector<int> &bits, vector<NistTestResult> &out)
{
    NistTestResult r;
    r.testName = "NIST_Runs";
    r.pValue = 0;
    r.passed = false;
    const int n = static_cast<int>(bits.size());
    if (n < 100)
        return;

    int S = 0;
    for (int b : bits)
        S += b;
    const double pi = static_cast<double>(S) / static_cast<double>(n);
    const double tau = 2.0 / sqrt(static_cast<double>(n));
    if (fabs(pi - 0.5) >= tau)
    {
        r.pValue = 0.0;
        r.passed = false;
        out.push_back(r);
        return;
    }

    int V = 1;
    for (int i = 1; i < n; ++i)
    {
        if (bits[i] != bits[i - 1])
            V++;
    }

    const double num = fabs(static_cast<double>(V) - 2.0 * static_cast<double>(n) * pi * (1.0 - pi));
    const double den = 2.0 * sqrt(2.0 * static_cast<double>(n)) * pi * (1.0 - pi);
    r.pValue = erfc(num / den);
    r.passed = (r.pValue >= 0.01);
    out.push_back(r);
}

// --- Cumulative Sums (forward), NIST STS 2.13 ---
static void testCumulativeSumsForward(const vector<int> &bits, vector<NistTestResult> &out)
{
    NistTestResult r;
    r.testName = "NIST_CumulativeSums_forward";
    r.pValue = 0;
    r.passed = false;
    const int n = static_cast<int>(bits.size());
    if (n < 100)
        return;

    double zmax = 0;
    double partial = 0;
    for (int i = 0; i < n; ++i)
    {
        partial += (2.0 * bits[i] - 1.0);
        zmax = max(zmax, fabs(partial));
    }

    const double sqrtn = sqrt(static_cast<double>(n));
    const double z_obs = zmax / sqrtn;

    // Приближение из NIST (нормальное): p ≈ 1 - sum_{k=-4}^{4} [Phi((4k+1)z) - Phi((4k-1)z)]
    auto Phi = [](double x) -> double { return 0.5 * erfc(-x / sqrt(2.0)); };
    double p = 0;
    for (int k = -4; k <= 4; ++k)
    {
        const double a = (4.0 * k + 1.0) * z_obs;
        const double b = (4.0 * k - 1.0) * z_obs;
        p += Phi(a) - Phi(b);
    }
    r.pValue = 1.0 - p;
    if (r.pValue < 0 || r.pValue > 1)
        r.pValue = 0;
    r.passed = (r.pValue >= 0.01);
    out.push_back(r);
}

// --- Serial: неперекрывающиеся пары бит (4 исхода), chi^2, df=3 ---
static void testSerial2(const vector<int> &bits, vector<NistTestResult> &out)
{
    NistTestResult r;
    r.testName = "NIST_Serial_m2_nonoverlap";
    r.pValue = 0;
    r.passed = false;
    const int n = static_cast<int>(bits.size());
    if (n < 32)
        return;

    const int pairs = (n / 2) * 2;
    int c00 = 0, c01 = 0, c10 = 0, c11 = 0;
    for (int i = 0; i + 1 < pairs; i += 2)
    {
        const int a = bits[i];
        const int b = bits[i + 1];
        if (a == 0 && b == 0)
            c00++;
        else if (a == 0 && b == 1)
            c01++;
        else if (a == 1 && b == 0)
            c10++;
        else
            c11++;
    }

    const int m = pairs / 2;
    if (m <= 0)
        return;
    const double e = static_cast<double>(m) / 4.0;
    double chi2 = 0;
    chi2 += (c00 - e) * (c00 - e) / e;
    chi2 += (c01 - e) * (c01 - e) / e;
    chi2 += (c10 - e) * (c10 - e) / e;
    chi2 += (c11 - e) * (c11 - e) / e;

    // Упрощенный показатель «качества» (не точный p-value chi^2): только для сравнения генераторов
    r.pValue = exp(-chi2 / 10.0);
    const double crit05 = 7.815; // chi^2_{3}, alpha=0.05
    r.passed = (chi2 <= crit05);
    out.push_back(r);
}

void runNistStsSuite(const vector<int> &bits, vector<NistTestResult> &out)
{
    out.clear();
    if (bits.empty())
        return;
    testFrequency(bits, out);
    testBlockFrequency(bits, out);
    testRuns(bits, out);
    testCumulativeSumsForward(bits, out);
    testSerial2(bits, out);
}

void runNistForGenerator(const string & /*generatorId*/, const vector<uint32_t> &words,
                         vector<NistTestResult> &out)
{
    vector<int> bits;
    bitsFromUint32Stream(words, bits);
    runNistStsSuite(bits, out);
}
